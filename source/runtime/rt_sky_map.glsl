// World-space sky map (rt_hybrid_sky.comp writes it, rt_native_bounce.comp reads it for rays that leave the
// scene). An octahedral map of the whole sphere, RT_SKY_SIDE texels a side, then a coarse one of RT_SKY_COARSE a
// side, then one texel for the whole sky, then one texel whose x is the frame number of the last capture. Each
// texel is the radiance in rgb and, in w, the frame number of its last write (0: never written).
// The game's "environment" texture cannot stand in for this: it is a reflection probe of the camera's
// surroundings (ground, characters, creatures) in view space, not the light that arrives from far away.
#define RT_SKY_SIDE 128u
#define RT_SKY_COARSE 8u
#define RT_SKY_COARSE_BASE (RT_SKY_SIDE*RT_SKY_SIDE)
#define RT_SKY_WHOLE (RT_SKY_COARSE_BASE+RT_SKY_COARSE*RT_SKY_COARSE)
#define RT_SKY_CLOCK (RT_SKY_WHOLE+1u)
#define RT_SKY_TEXELS (RT_SKY_CLOCK+1u)
// A texel not written for RT_SKY_FRESH frames starts to give way to the coarser level and has gone after
// RT_SKY_FRESH+RT_SKY_FADE: the sky's light changes with the time of day, and a direction not seen since then
// takes the mean of what is seen now.
#define RT_SKY_FRESH 300.0
#define RT_SKY_FADE 600.0
vec2 rtSkyOctahedral(vec3 d) {
    d/=abs(d.x)+abs(d.y)+abs(d.z);
    vec2 uv=d.y>=0?d.xz:(1-abs(d.zx))*vec2(d.x>=0?1:-1,d.z>=0?1:-1);
    return uv*0.5+0.5;
}
