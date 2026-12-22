#pragma once
V sonOrigin,sonFront,sonRight,sonUp;
V womanOrigin,womanFront,womanRight,womanUp;
struct EyeState{
 float gazeX=0,gazeY=0,blink=0,down=0,smile=0,sorrow=0,side=1;
};
EyeState eyeState[4];
float whiskers(float x,float y,float z){
 auto f=[](float r){return expf(-sq(r));};
 float edge=-72.f+47.f*powf(sat(x/68.f),2.51f);
 float cheek=S(edge+15,edge-14,y)*S(12.f,31.f,x);
 float neck=S(-63.f,-85.f,y)*S(-18.f,3.f,z);
 float temple=S(55,70,x)*S(14,-6,y)*S(-2,18,z);
 float patch=f(x/9.f)*f((y+69.f)/5.f);
 float lip=f((y+47.3f+5.48f*sq(x/21.f))/4.79f)*S(.13f,2.44f,x)*S(28,19,x);
 float line=f((x-25.41f)/4.f)*f((y+58.f)/9.f);
 return sat(max({cheek*.87f,.893f*neck,temple,.69f*patch,lip*.97f,line*.48f})*S(-12,5,z));
}
