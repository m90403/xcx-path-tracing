// The original half-vector directional highlight is
// clamp((g+1)*pow(N.H,g)*(N.L)/(16*(H.L)),0,1). Sample H rather than
// the reflected direction; the PDF Jacobian is 1/(4*V.H).
vec3 rtSpecularSample(vec3 n,vec3 v,float g,bool halfVector,vec2 random) {
    vec3 axis=halfVector?n:reflect(-v,n);
    vec3 tangent=normalize(cross(abs(axis.z)<0.999?vec3(0,0,1):vec3(0,1,0),axis));
    float z=pow(random.x,1/(g+1)),radius=sqrt(max(0,1-z*z));
    float angle=6.283185307179586*random.y;
    vec3 sampled=normalize(axis*z+(tangent*cos(angle)+cross(axis,tangent)*sin(angle))*radius);
    return halfVector?reflect(-v,sampled):sampled;
}
float rtSpecularWeight(vec3 n,vec3 v,vec3 l,float g,bool halfVector) {
    float nl=max(dot(n,l),0);
    if (!halfVector) return nl*(g+2)/(g+1);
    if (nl<=0) return 0;
    vec3 sum=v+l;float length2=dot(sum,sum);if (!(length2>0)) return 0;
    vec3 h=sum*inversesqrt(length2);float vh=dot(v,h);
    if (!(vh>0)) return 0;
    float power=pow(max(dot(n,h),0),g);
    float pdf=(g+1)*power/(25.132741228718345*vh);
    if (!(pdf>0)) return 0;
    float nativeHighlight=clamp((g+1)*power*nl/(16*vh),0,1);
    return nativeHighlight/pdf;
}
