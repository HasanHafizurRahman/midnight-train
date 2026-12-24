#pragma once
V sonOrigin,sonFront,sonRight,sonUp;
V womanOrigin,womanFront,womanRight,womanUp;
struct EyeState{
 float gazeX=0,gazeY=0,blink=0,down=0,smile=0,sorrow=0,side=1;
};
EyeState eyeState[4];
// Analytic optical spectacle lenses for transparent Fresnel reflection without shadow occlusion.
struct SpecLens{
 V c,rt,up,fwd;
 float rx=.02337f,ry=.01643f,curveR=.095f;
};
SpecLens specLens[2];
bool specLensReady=false;
// Subtle facial-acting channels shared with neck/skin shaders.
float womanSwallow=0.f,womanNostril=0.f,womanSorrow=0.f,womanMentalis=0.f;
float whiskers(float x,float y,float z){
 auto f=[](float r){return expf(-sq(r));};
 float edge=-66.f+44.f*powf(sat(x/66.f),2.35f);
 float cheek=S(edge+19.f,edge-14.f,y)*S(10.f,29.f,x);
 float neck=S(-61.f,-86.f,y)*S(-19.f,4.f,z);
 float jawDensity=S(-40.f,-72.f,y)*S(4.f,36.f,x)*S(-10.f,10.f,z);
 float temple=S(54.f,70.f,x)*S(18.f,-8.f,y)*S(-4.f,18.f,z);
 float patch=f(x/10.5f)*f((y+69.f)/6.2f);
 // Natural connected mustache tapering smoothly at the central philtrum instead of a hard gap.
 float lip=f((y+47.0f+5.2f*sq(x/22.f))/5.1f)*(.38f+.62f*S(0.f,4.5f,x))*S(28.5f,19.f,x);
 float line=f((x-24.8f)/4.6f)*f((y+58.5f)/9.5f);
 return sat(max({cheek*.86f,jawDensity*.92f,.89f*neck,temple*.94f,.80f*patch,lip*.96f,line*.58f})*S(-12.f,6.f,z));
}
