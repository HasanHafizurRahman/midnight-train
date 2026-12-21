// Kulaura Junction / December. iChannel0 contains linear radiance and signed optical defocus.
// @variant QUALITY=1
#define QUALITY 1
#define DEBUG_MODE 0

// Library code below is bundled from shader-skills (MIT): https://github.com/gokayfem/shader-skills
// ---- shader-skills library: hash ----
// PCG-style 1D integer hash.
uint pcgHash(uint v) {
    uint state = v * 747796405u + 2891336453u;
    uint word = ((state >> ((state >> 28u) + 4u)) ^ state) * 277803737u;
    return (word >> 22u) ^ word;
}
// 3D integer hash, three decorrelated outputs.
uvec3 pcg3d(uvec3 v) {
    v = v * 1664525u + 1013904223u;
    v.x += v.y * v.z;
    v.y += v.z * v.x;
    v.z += v.x * v.y;
    v ^= v >> 16u;
    v.x += v.y * v.z;
    v.y += v.z * v.x;
    v.z += v.x * v.y;
    return v;
}
// Map a uint to [0,1) using the top 24 bits, so the result can never round up to 1.0.
float uintToUnit(uint h) { return float(h >> 8u) * (1.0 / 16777216.0); }
vec2 uintToUnit(uvec2 h) { return vec2(h >> 8u) * (1.0 / 16777216.0); }
vec3 uintToUnit(uvec3 h) { return vec3(h >> 8u) * (1.0 / 16777216.0); }
vec4 uintToUnit(uvec4 h) { return vec4(h >> 8u) * (1.0 / 16777216.0); }
// Random float in [0,1) for an integer-valued 3D input.
float hash13(vec3 p) {
    uvec3 q = uvec3(ivec3(floor(p)));
    return uintToUnit(pcgHash(q.x + pcgHash(q.y + pcgHash(q.z))));
}
// Random vec2 in [0,1)^2 for an integer-valued 2D input.
vec2 hash22(vec2 p) {
    ivec2 q = ivec2(floor(p));
    return uintToUnit(pcg3d(uvec3(q.x, q.y, 0x2545u))).xy;
}

// ---- shader-skills library: color ----
// Exact sRGB encode (OETF): linear -> display [0,1]. Apply exactly once, after tonemapping. pow(c, 1/2.2) is visibly wrong near black (0.001 encodes to 0.013 here vs 0.043 with 2.2).
vec3 linearToSrgb(vec3 c) {
    c = max(c, 0.0);
    return mix(c * 12.92, 1.055 * pow(c, vec3(1.0 / 2.4)) - 0.055, step(0.0031308, c));
}

// ---- shader-skills library: tonemap ----
// AgX: log encoding plus a sigmoid inside an inset/outset gamut. Mid-grey 0.18 maps to about 0.5 display. Minimal implementation after Troy Sobotka's AgX and Benjamin Wrensch's polynomial fit (both MIT).
vec3 tonemapAgX(vec3 c) {
    const mat3 inset = mat3(0.842479062253094, 0.0423282422610123, 0.0423756549057051,
                            0.0784335999999992, 0.878468636469772, 0.0784336,
                            0.0792237451477643, 0.0791661274605434, 0.879142973793104);
    const mat3 outset = mat3(1.19687900512017, -0.0528968517574562, -0.0529716355144438,
                             -0.0980208811401368, 1.15190312990417, -0.0980434501171241,
                             -0.0990297440797205, -0.0989611768448433, 1.15107367264116);
    const float minEv = -12.47393, maxEv = 4.026069;
    c = inset * max(c, 0.0);
    c = clamp((log2(max(c, 1e-10)) - minEv) / (maxEv - minEv), 0.0, 1.0);
    vec3 x2 = c * c, x4 = x2 * x2;
    c = 15.5 * x4 * x2 - 40.14 * x4 * c + 31.96 * x4 - 6.868 * x2 * c + 0.4298 * x2 + 0.1191 * c - 0.00232;
    c = outset * c;
    return pow(max(c, 0.0), vec3(2.2));
}
// AgX with the "punchy" look (more contrast and saturation) for stylized art.
vec3 tonemapAgXPunchy(vec3 c) {
    const mat3 inset = mat3(0.842479062253094, 0.0423282422610123, 0.0423756549057051,
                            0.0784335999999992, 0.878468636469772, 0.0784336,
                            0.0792237451477643, 0.0791661274605434, 0.879142973793104);
    const mat3 outset = mat3(1.19687900512017, -0.0528968517574562, -0.0529716355144438,
                             -0.0980208811401368, 1.15190312990417, -0.0980434501171241,
                             -0.0990297440797205, -0.0989611768448433, 1.15107367264116);
    const float minEv = -12.47393, maxEv = 4.026069;
    c = inset * max(c, 0.0);
    c = clamp((log2(max(c, 1e-10)) - minEv) / (maxEv - minEv), 0.0, 1.0);
    vec3 x2 = c * c, x4 = x2 * x2;
    c = 15.5 * x4 * x2 - 40.14 * x4 * c + 31.96 * x4 - 6.868 * x2 * c + 0.4298 * x2 + 0.1191 * c - 0.00232;
    c = pow(max(c, 0.0), vec3(1.35));
    float luma = dot(c, vec3(0.2126, 0.7152, 0.0722));
    c = luma + 1.4 * (c - luma);
    c = outset * c;
    return pow(max(c, 0.0), vec3(2.2));
}

// ---- shader-skills library: post ----
// Natural (cos^4) vignette for a pinhole camera: uv is the screen point, focal the camera focal length. Wider lenses vignette more. Multiply HDR color before tonemapping.
float vignette(vec2 uv, float focal) {
    float f2 = focal * focal;
    float k = f2 / (f2 + dot(uv, uv));
    return k * k;
}
// Signal-dependent film grain: noise grows with sqrt(intensity), as photon noise does. n should be zero-mean noise (e.g. hash13(vec3(fragCoord, iFrame)) * 2 - 1). Apply in linear HDR before tonemapping.
vec3 filmGrain(vec3 col, float amount, float n) {
    return col + amount * sqrt(max(col, 0.0)) * n;
}
// Triangular-PDF dither of +-1 LSB for 8-bit output. Add AFTER linearToSrgb, right before writing fragColor.
vec3 ditherTPDF(vec2 fragCoord, int frame) {
    vec2 r = hash22(vec2(floor(fragCoord) + 7919.0 * float(frame % 1024)));
    return vec3((r.x + r.y - 1.0) / 255.0);
}

// ---- shader ----
const float irisRadius=8.48;
const float lampMist=0.137;
const float cameraSpeed=1.18;
vec4 at(vec2 uv,float lod){return textureLod(iChannel0,uv,lod);}
vec3 resolveLens(vec2 uv,vec4 surface,float radius){
 if(radius<0.49) return surface.rgb;
 vec2 stepUV=vec2(1.0,1.035)/iResolution.xy;
 #if QUALITY==2
 const int taps=27;
 #else
 const int taps=16;
 #endif
 vec3 col=surface.rgb*0.75;
 float norm=0.75;
 float mip=max(log2(max(1.0,radius*0.388)),0.0);
 for(int j=0;j<taps;++j){
  float a=float(j)*2.39996323;
  float v=(float(j)+0.5)/float(taps);
  vec2 ofs=vec2(cos(a),sin(a))*sqrt(v);
  vec4 tap=at(uv+ofs*stepUV*radius,mip);
  float high=smoothstep(0.24,1.30,dot(tap.rgb,vec3(0.232,0.701,0.067)));
  float relative=1.0-smoothstep(0.01,0.28,abs(tap.a-surface.a));
  float weight=(0.906+0.197*v+high*(0.58+0.21*v))*mix(0.058,1.0,relative);
  col+=tap.rgb*weight;
  norm+=weight;
 }
 return mix(surface.rgb,col/norm,smoothstep(0.48,1.83,radius));
}
void mainImage(out vec4 fragColor,in vec2 fragCoord){
 vec2 uv=fragCoord/iResolution.xy;
 vec4 data=at(uv,0.0);
 float radius=min(15.0,abs(data.a)*irisRadius)*iResolution.y/1080.0;
 vec3 rgb=resolveLens(uv,data,radius);
 rgb=mix(rgb,at(uv,1.).rgb,0.21*(1.-smoothstep(0.42,1.33,radius)));
 float off=log2(iResolution.y/1080.0);
 vec3 wide=at(uv,5.33+off).rgb;
 vec3 nearGlow=at(uv,3.45+off).rgb;
 vec3 diffused=0.58*nearGlow+0.42*wide;
 rgb+=max(diffused-vec3(0.109),vec3(0.0))*lampMist*vec3(1.32,0.955,0.674);
 float luma=dot(rgb,vec3(0.25,0.67,0.08));
 float cold=1.0-smoothstep(0.008,0.168,luma);
 float warmth=smoothstep(0.017,0.32,rgb.r-rgb.b);
 vec3 dusk=vec3(0.701,0.984,1.127);
 rgb*=mix(vec3(1.029,1.0,0.987),dusk,cold*(1.0-warmth));
 rgb*=cameraSpeed*vignette(uv*2.0-1.0,3.29);
 rgb=filmGrain(rgb,0.00138,hash13(vec3(floor(fragCoord),float(iFrame)))*2.0-1.0);
 vec3 display=mix(tonemapAgX(rgb),tonemapAgXPunchy(rgb),0.435);
 display=linearToSrgb(max(display,vec3(0.0)));
 display=mix(vec3(dot(display,vec3(0.235,0.675,0.09))),display,0.966);
 display=display*vec3(1.104,1.104,1.08)-vec3(0.108,0.094,0.077);
 display+=vec3(0.015,0.026,0.038)*(1.0-smoothstep(0.055,0.22,luma));
 #if DEBUG_MODE==1
 display=vec3(radius/13.0,0.0,0.0);
 #endif
 fragColor=vec4(clamp(display+ditherTPDF(fragCoord,iFrame),0.0,1.0),1.0);
}
