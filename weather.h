#pragma once
#include "trains.h"
V teaGlass(5.702,1.941,11.669),steamPot(5.957,2.012,11.337);
#include "twilight.h"
// Drifting breath and kettle steam share the station's crosswind.
void vapor(V p,float radius,float strength,bool kettle=false){
 V uv=cam.project(p);
 if(uv.z<.25f||uv.z>45||uv.x<-width*.3||uv.x>width*1.3)return;
 float size=radius*cam.px/uv.z;
 scatter(uv.x,uv.y,(kettle?V(.89,.756,.581):V(.491,.618,.746))*strength,size,uv.z);
}
void atmosphereFX(){
 fogVolumes();
 float t=playhead;
 for(int j=0;j<77;j++){
   float a=fract((t*.53f)+j/77.f);
   float ph=2.7f*t-5.81f*a;
   V p=steamPot+V(-.176f*a-.214f*a*a+.06f*a*sinf(ph),1.408f*a,.13f*a+.097f*a*cosf(1.87*ph));
   vapor(p,.041f+.184f*a,.057f*(1-a)*(.74f+.44f*cosf(ph))*stallLight(),true);
   vapor(p+X*(.128f*a)*cosf(2.415*ph),.034f+.138f*a,.031f*(1-a)*stallLight(),true);
 }
 if(shotid==13||shotid==10||shotid==6){
  for(float start:{8.18f,13.63f,16.89f,24.8f,27.55f}){
   for(int j=0;j<34;j++){
     float age=t-start-j*.0154f;
     if(age<0||age>1.38f)continue;
     V forward=unit(V(-1,0,carZ+hero-1.61f));
     V p=trackFace[0]-Y*.042+forward*(.028f+.315f*(1-expf(-age*3.43f)))+Y*(.007f+.149f*age);
     p+=V(.082f*sinf(6*t-j*.2f),.019f*cosf(t*10-j*.16f),.039f*sinf(7*t))*(age+.128f);
     vapor(p,.016f+.089f*age,.011f*S(.003,.14,age)*S(1.26,.17,age)*(.79f+.186f*cosf(j*.26f)));
   }
  }
 }
}
