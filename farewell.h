#pragma once
#include "tea.h"
#include "wardrobe.h"

// Both characters lift a hand as the window comes level. The son's free hand comes to his heart.
float greetAt(float t){return S(30.21f,31.121f,t)*(1.f-S(38.23f,40.65f,t));}
float littleNod(float t){return bellcurve((t-32.93f)*3.1f);}
float handToHeart(float t){return S(31.25f,32.464f,t)-S(34.52f,36.483f,t);}
V seatAt(float t){
 float bend=.033f*greetAt(t)+.018f+.008f*sinf(1.238f*t);
 return V(1.181f+bend,2.114f,carZ+hero+.071f+.007f*sinf(.955f*t));
}
float nodAt(float t){return .171f*littleNod(t)+.068f*bellcurve((t-35.91f)*1.4f);}
Basis bodyAt(float t){return Basis(rot(X,-.042f+.42f*S(31.6f,37.84f,t)));}
V headAt(float t){
 return seatAt(t)+bodyAt(t)(.009f,.425f-nodAt(t)*.103f+.005*sinf(t*1.631),.091f+.031f*greetAt(t)+.017f*littleNod(t));
}
Basis lookAt(float t){
 float look=.772f*atan2f(carZ+hero-1.622f,1.372f)-.056f+.043f*littleNod(t);
 return Basis(rot(X,look),-.166f-nodAt(t)*.694f+.021f*sinf(t*.814f)+.108f*S(35.4f,39.f,t),.034f*sinf(t*1.924)-.041f*littleNod(t));
}
float reply(float t){
 float u=t-31.f;
 float w=.79f*bellcurve((u-.27f)*3.11f)-.95f*bellcurve((u-.913f)*3.19f)
       +.706f*bellcurve((u-1.59f)*3.072f)-.43f*bellcurve((u-2.054f)*3.7f)
       +.419f*bellcurve((u-3.147f)*2.516f)-.615f*bellcurve((u-3.882f)*2.81f)
       +.511f*bellcurve((u-5.22f)*2.6f)-.568f*bellcurve((u-6.14f)*2.28f)
       +.364f*bellcurve((u-7.06f)*2.12f)-.19f*bellcurve((u-8.344f)*1.912f);
 return w;
}
void woman(){
 float t=sec;float cue=acting(playhead);
 // Her feet stay planted. The last wave outlives the sight of his face.
 float wt=0,gait=0,ph=0,leaving=0;
 auto beat=[&](float at,float spread){return bellcurve((cue-at)/spread);};
 float reached=S(24.66f,26.569f,cue),offer=S(4.101f,5.741f,cue);
 float pause=beat(24.726,.302);
 float grip=S(26.813f,27.891f,cue);
 float gather=S(26.97f,27.78f,cue)-S(27.98f,29.4f,cue);
 float give=S(27.99f,29.33f,cue)-.44f*S(32.4f,34.93f,cue);
 float turn=S(33.75,39.88,t),relax=S(43.365,48.61,t);
 float up=sat(offer*(1.f-.06f*beat(7.61,.559)-.101f*S(11.4,15.03,cue)-.097f*S(19.75,23.9,cue)+.039f*pause)*(1.f-reached));
 float wave=reply(t)+.196f*bellcurve((cue-12.85f)*3.369f)-.337f*bellcurve((cue-13.49f)*3.56f)+.21f*bellcurve((cue-14.11f)*2.64f);
 wave+=(.028f*sinf(cue*18.49f)+.020f*cosf(cue*26.76f)+.053f*sinf(cue*6.17f))*up;
 float closeup=S(25.99f,27.39f,cue);
 float bowed=.062f*S(23.91f,25.58f,cue)+.272f*S(26.064f,26.998f,cue)-.112f*S(27.02f,27.49f,cue)+.77f*S(27.675f,29.24f,cue)-.916f*S(31.17f,34.284f,cue);
 float breath=(.67f*sinf(1.57*t+.219f*sinf(1.93*t))+.228f*sinf(2.23*t))*(1-.814f*closeup)+1.66f*gather-1.094f*give+.29f*beat(27.86,.101);
 float tilt=.897f+.392f*turn-.189f*(1.f-S(31.31f,35.67f,t))+.082f*relax-.767f*(1.f-S(26.9f,31.027f,t));
 Basis B(rot(-X,tilt));
 V D=B.F,H=B.H;
 float lean=.022+.015f*up+.039f*bowed+.014f*beat(12.97,.54);
 float shift=.012f*sinf(.713f*t)+.017f*up-.013f*bowed+.007f*wave;
 V p(2.584f,pl+.0015f,1.584f);
 womanAt=p;
 auto q=[&](float x,float y,float z){return p+B(x+shift,y+.005*breath,z+lean);};
 state=4325;
 for(int s:{-1,1}){
   float lift=wt*max(0.f,-s*sinf(ph));
   V foot=p+B(.076f*s,0,-.079f*s+wt*.243f*gait*s);
   shoeAt[(s+1)/2]=foot+D*.034f;
   flats(foot,B,lift);
   rod(foot+Y*.049,mix(p+H*(s*.081f)+Y*.374,foot,.31f),.032,sienna*.64,10,.047);
 }
 saree(p,B,wt,gait,shift,breath,lean);
 V base=q(-.006,1.338,.016),neck=q(-.009,1.452-.024f*bowed,.024+.041f*bowed);
 V face=neck+Y*(.039f-.016f*bowed)+D*(.025f+.014f*bowed+.008f*up);
 // The passing window leads the movement of the eyes. The head follows with a small delay.
 float zLook=windowAt(min(18.9f,playhead)-.146f)-1.637f;
 float aim=.929f*atan2f(zLook,1.259f)+.069f+.021f*sinf(t*.913f);
 aim=mix(aim,1.533f+.022f*sinf(t*.859f),S(15.9f,19.8f,cue));
 aim-=.092f*beat(26.41,.653)+.116f*beat(28.65,1.04);
 float pitch=.172f-.106f*turn-.052f*relax-.393f*bowed+.011f*sinf(1.619*t)+.028f*beat(12.465,.553)-.077f*beat(7.463,.297);
 pitch+=.055f*S(32.04f,34.412f,cue)+.018f*pause-.036f*beat(25.756,.371)+.021f*beat(27.23,.294);
 Basis faceB(rot(-X,aim),pitch,-.039f*up+.018*sinf(t*.72)-.069f*closeup-.041f*beat(12.61,.43)+.043f*beat(27.491,.366));
 // Anatomically sculpted neck with subtle sternomastoid ridges and suprasternal hollow.
 patch(36,20,[&](float u,float f){
  float a=tau*u,co=cosf(a),si=sinf(a);
  V ax=unit(mix(H,faceB.H,f)),dir=unit(cross(Y,ax));
  float tendon=.0026f*bellcurve((abs(si)-(.44f+.48f*f))/.16f)*max(co,0.f);
  float hollow=-.0032f*bellcurve(f/.22f)*bellcurve(si/.25f)*max(co,0.f);
  float rx=.051f+.014f*sq(1-f)+tendon;
  float rz=.054f+.018f*sq(1-f)+tendon*.4f+hollow;
  return mix(base,neck+Y*.036f,f)+ax*(si*rx)+dir*(co*rz);
 },[&](float,float f){return sienna*(.78f+.14f*f);},true);
 trackFace[0]=face+faceB.F*.072f;
 portrait(face,faceB,false,1.004f,bowed);
 headscarf(face,faceB,base,B,bowed,up);
 float gatherShawl=S(24.39f,26.06f,cue)-.19f*S(27.19f,29.5f,cue);
 blanket(p,B,shift,lean,breath,gatherShawl,up);
 for(int s:{-1,1}){
  bool pole=s>0;
  V shoulder=q(.166f*s-.003f*give,1.312f+.023f*up*(s<0)-.014*closeup+.004f*breath+.006*gather-.023f*give+.006f*wave*(s<0),.004+.026*closeup+.015f*give);
  V wrist;
  if(pole){
   wrist=q(.081f-.052f*gatherShawl,1.079f+.12f*gatherShawl,.246f-.027f*gatherShawl);
  }else{
   float crossfade=S(.021,.913,up);
   V low=q(-.119f,.986f-.009f*bowed,.137f-wt*gait*.053f);

   V high=q(-.033f+.033f*wave-.193f*S(9.78f,11.932f,cue)-.136f*S(15.45f,18.71f,cue),1.446f+.027f*sinf(2.82f*t)*bellcurve((t-32.7f)*.403f)+.014f*wave,.379f+.009f*cosf(t*1.581)+.043f*S(33.9f,38.6f,t));
   wrist=mix(low,high,crossfade)+D*(.138f*sinf(crossfade*pi))-H*((.057f+.085f*relax)*sinf(crossfade*pi));
   float u=closeup;
   V rest=q(-.111f+.032f*grip,.98f+.076f*grip,.191f);
   V halfway=q(-.163,1.093,.342);
   if(u>.00001f)wrist=bez(wrist,halfway,rest,u);
  }
  V poleVec=H*(s*.649f)-D*(.281f+.64f*(s>0))-Y*(.792f+.73f*up);
  poleVec+=H*(closeup*s*.209f)+D*(.426f*closeup+.061f*gather);
  if(!pole)poleVec+=H*(-.495f-.385f*up)+D*(.268f+.136f*up);

  if(pole)poleVec=H*.85f+D*.63f-Y*.84f;
  V elbow=elbowIK(shoulder,wrist,poleVec,.277,.246);
  if(!pole){
   V guide=q(-.212f+.019f*grip,.999f-.023f*give,.077f);
   elbow=mix(elbow,guide,.396f*closeup);

  }
  trackHands[(s+1)/2]=wrist+unit(wrist-elbow)*.033f;
  arm(shoulder,elbow,wrist,H,M(W,SARI,-3),sienna*.943,false);
  if(!pole)silktrail(elbow,wrist,shoulder,B,up);
  if(pole)hand(wrist,-.81f*H+Y*.581f-D*.075f,Y+D*.41f,.582f+.214f*grip,.19,sienna,.948,false);
  else{
   float k=S(.038,.883,up),tremor=.259f*wave-.093f*S(37.04,40.84,t)+.013f*sinf(14.196f*t)*up+.088f*pause-.036f*beat(25.382,.449);
   V along=unit(H*((1-k)*.871f+tremor+.252f*k-.259f*k*S(10.f,11.98f,cue))+Y*(-.24f+1.25f*k)+D*(.426f*sinf(pi*k)+.175f*k+.123f*(1-k)));
   along=unit(mix(along,H+D*.257+Y*.091,closeup)+D*(.661f*sinf(pi*closeup)));
   along=unit(mix(along,-Y+.131f*D+H*.159f,leaving));
   V side=unit(mix(unit(Y*(1.f-k)+H*(-k)+D*.671f),Y,closeup));
   side=unit(mix(side,D,leaving));
   hand(wrist,along,side,.343f-.237f*k+.246f*closeup+.293f*grip+.115f*S(21.541f,25.5f,cue)*(1-closeup),.11f+.63f*k+.074f*closeup,sienna*.919,.909f);
  }
 }
}
#include "passenger.h"
