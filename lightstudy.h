#pragma once
// MIT gokayfem, shader-skills. See SHADER_LICENSE. V is the native renderer's three-vector.
namespace study {
V fresnelSchlick(float u, V f0) {
    float m = clamp(1.0f - u, 0.0f, 1.0f);
    float m2 = m * m;
    return f0 + (W - f0) * (m2 * m2 * m);
}
float distributionGGX(float NoH, float alpha) {
    float a2 = alpha * alpha;
    float d = NoH * NoH * (a2 - 1.0f) + 1.0f;
    return a2 / (pi * d * d);
}
float visibilitySmithGGX(float NoV, float NoL, float alpha) {
    float a2 = alpha * alpha;
    float gv = NoL * sqrt(NoV * NoV * (1.0f - a2) + a2);
    float gl = NoV * sqrt(NoL * NoL * (1.0f - a2) + a2);
    return 0.5f / max(gv + gl, 1e-6f);
}
V specularGGX(V n, V v, V l, float roughness, V f0) {
    V h = unit(v + l);
    float NoL = clamp(dot(n, l), 0.0f, 1.0f);
    float NoV = max(dot(n, v), 1e-4f);
    float NoH = clamp(dot(n, h), 0.0f, 1.0f);
    float VoH = clamp(dot(v, h), 0.0f, 1.0f);
    float alpha = max(roughness, 0.045f);
    alpha *= alpha;
    return pi * distributionGGX(NoH, alpha) * visibilitySmithGGX(NoV, NoL, alpha) * fresnelSchlick(VoH, f0) * NoL;
}
float wrapDiffuse(V n, V l, float w) {
    return max((dot(n, l) + w) / ((1.0f + w) * (1.0f + w)), 0.0f);
}
float translucency(V n, V v, V l, float distortion, float power, float thickness) {
    V h = unit(l + n * distortion);
    return pow(clamp(dot(v, -h), 0.0f, 1.0f), power) * (1.0f - thickness);
}
float phaseHG(float mu, float g) {
    float g2 = g * g;
    return (1.0f - g2) / (4.0f * pi * pow(max(1.0f + g2 - 2.0f * g * mu, 1e-6f), 1.5f));
}
float fresnelDielectric(float cosIncident, float etaIncident, float etaTransmitted) {
    float ci = clamp(abs(cosIncident),0.0f,1.0f);
    float ei = max(etaIncident,0.000001f), et = max(etaTransmitted,0.000001f);
    if (abs(ei-et)<0.0000001f) return 0.0f;
    float sinT2 = (ei*ei)/(et*et)*max(0.0f,1.0f-ci*ci);
    if (sinT2>=1.0f) return 1.0f;
    float ct = sqrt(max(0.0f,1.0f-sinT2));
    float rs = (ei*ci-et*ct)/max(ei*ci+et*ct,0.000001f);
    float rp = (et*ci-ei*ct)/max(et*ci+ei*ct,0.000001f);
    return clamp(0.5f*(rs*rs+rp*rp),0.0f,1.0f);
}
// Scalar extinction variant of volumeStep
inline void step(V &light,float &tr,float extinction,V source,float ds){
 float x=extinction*ds,stepT=expf(-x);
 float weight=x<.05f?1.f+x*(x*(1.f/6.f-x/24.f)-.5f):(1.f-stepT)/x;
 light+=source*(ds*weight*tr);
 tr*=stepT;
}
// Filtered circular wavefronts on the water film. World units are metres.
inline V rings(V p,float time,float px){
 V normal;
 int x0=int(floorf(p.x*2.63f)),z0=int(floorf(p.z*2.63f));
 float res=1.f-S(.004f,.046f,px);
 for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){
   int x=x0+i,z=z0+j;uint seed=hh(uint(x)+uint(z)*794329u);
   float a=fract(time*(.991f+.525f*rnm(seed+1))+rnm(seed+2));
   if(a>.84f)continue;
   float dx=p.x-(x+.148f+.704f*rnm(seed+4))/2.63f,dz=p.z-(z+.148f+.704f*rnm(seed+5))/2.63f;
   float r2=dx*dx+dz*dz;
   if(r2>.088f)continue;
   float r=sqrtf(r2+.0000001f),dr=r-.303f*a;
   if(abs(dr)>.092f)continue;
   float wave=cosf(dr*183.f)*expf(-sq(dr*26.f))*S(0.f,.104f,a)*S(.827f,.112f,a);
   normal+=V(dx,0,dz)*(.033f*wave*res/r);
 }
 return normal;
}
}
