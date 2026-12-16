// The native gloss map stores either a Phong or
// Blinn exponent. Convert lobe width to GGX slope, preserving the authored
// colour of normal-incidence reflectance (no fabricated metalness map).
float ptSlope(float exponent,bool halfVector) {
    return clamp(sqrt(2.0/(2.0+exponent*(halfVector?1.0:4.0))),0.035,1.0);
}
// The specular map scales the peak of the native highlight. Treating it
// directly as F0 turned even black lacquer into a mirror. Match the
// normal-incidence integral of the native lobe. Phong integrates to
// 2/(g+2) with the cosine. For Blinn the equivalent Phong exponent
// is roughly g/4, with a native (g+1)/16 highlight normalization.
float ptLobeEnergy(float g,bool halfVector) {
    if (!halfVector) return 2/(g+2);
    // The native shader saturates its normalized Blinn lobe BEFORE
    // multiplying by the specular map (see rt_native_bounce.comp).
    // A lobe with peak m > 1 has a flat core of area log(m) plus a
    // unit exponential tail. Integrating it as unclipped overestimated
    // the reflectance of very glossy materials by up to forty times.
    float m=max(1.0,(g+1)/16);
    return ((g+1)/(2*(g+8)))*((1+log(m))/m);
}
vec3 ptReflectance(vec3 peak,float g,bool halfVector) {
    return clamp(peak*ptLobeEnergy(g,halfVector),0,1);
}
// For a direct source, GGX has normal-incidence peak F0/(4*a*a).
// Preserve the width of the authored saturated core. Spreading the lobe
// before shading retains its integral and does not clip lit HDR pixels.
float ptLightSlope(float g,bool halfVector) {
    float a=ptSlope(g,halfVector);
    if (!halfVector) return a;
    float peak=min(1.0,(g+1)/16);
    return sqrt(max(a*a,ptLobeEnergy(g,true)/(4*peak)));
}
// The game supplies a separate boost for its stylized sun glints.
// A normalized GGX lobe already reflects the material's share of the
// sun. Respect masks below unity without amplifying its incident energy.
float ptSunSpecular(float gain) {
    return clamp(gain,0,1);
}
vec3 ptFresnel(vec3 f0,float vh) {
    float t=1-clamp(vh,0,1);
    return f0+(clamp(50*max(f0.r,max(f0.g,f0.b)),0,1)-f0)*(t*t*t*t*t);
}
float ptG1(float nv,float a) {
    return 2*nv/max(nv+sqrt(a*a+(1-a*a)*nv*nv),1e-6);
}
// Heitz visible-normal sampling in the local frame. D and G1(view)
// cancel against the directional PDF, leaving Fresnel * G1(light).
vec3 ptSampleGGX(vec3 n,vec3 v,float a,vec2 u) {
    vec3 x=normalize(cross(abs(n.z)<0.999?vec3(0,0,1):vec3(0,1,0),n)),y=cross(n,x);
    vec3 vh=normalize(vec3(a*dot(v,x),a*dot(v,y),max(1e-5,dot(v,n))));
    float l=dot(vh.xy,vh.xy);
    vec3 t1=l>0?vec3(-vh.y,vh.x,0)*inversesqrt(l):vec3(1,0,0);
    vec3 t2=cross(vh,t1);
    float r=sqrt(u.x),phi=2*RT_PI*u.y,b=r*cos(phi);
    float c=mix(sqrt(max(0,1-b*b)),r*sin(phi),0.5+0.5*vh.z);
    vec3 h=b*t1+c*t2+sqrt(max(0,1-b*b-c*c))*vh;
    return reflect(-v,normalize(a*h.x*x+a*h.y*y+max(0,h.z)*n));
}
vec3 ptBRDF(vec3 n,vec3 v,vec3 l,vec3 diffuse,vec3 f0,float a,float shine) {
    float nv=max(dot(n,v),0.0001),nl=clamp(dot(n,l),0,1);
    vec3 s=l+v;
    if (nl<=0 || dot(s,s)<1e-9) return vec3(0);
    vec3 h=normalize(s);
    float nh=clamp(dot(n,h),0,1),den=nh*nh*(a*a-1)+1;
    float D=a*a/(RT_PI*den*den);
    vec3 F=ptFresnel(f0,dot(h,v));
    // Native key RGB is diffuse irradiance divided by pi.
    return diffuse*nl+RT_PI*D*ptG1(nv,a)*ptG1(nl,a)*F*shine/(4*nv);
}
