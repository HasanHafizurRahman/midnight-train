#pragma once
#include "tea.h"
#include "wardrobe.h"

// Both characters lift a hand as the window comes level. The son's free hand comes to his heart.
float greetAt(float t){return S(30.21f,31.121f,t)*(1.f-S(38.23f,40.65f,t));}
float littleNod(float t){return bellcurve((t-32.93f)*3.1f);}
float handToHeart(float t){return S(31.25f,32.464f,t)-S(34.52f,36.483f,t);}
V seatAt(float t){
 MotionSample ms=motionAt(playhead);
 float bend=.033f*greetAt(t)+.018f+.008f*sinf(1.238f*t);
 return V(1.181f+bend+ms.railVibX,2.114f+ms.railVibY,carZ+hero+.071f+.007f*sinf(.955f*t));
}
float nodAt(float t){return .171f*littleNod(t)+.068f*bellcurve((t-35.91f)*1.4f);}
Basis bodyAt(float t){
 // Natural torso twist leaning slightly toward her as the window aligns, then settling.
 float twist=-.075f+.10f*greetAt(t)+.40f*S(31.8f,38.0f,t);
 return Basis(rot(X,twist));
}
V headAt(float t){
 MotionSample ms=motionAt(playhead);
 // Subtle vestibulo-ocular damping keeps head slightly steadier than the jolting carriage floor.
 return seatAt(t)+bodyAt(t)(.009f-ms.railVibX*.35f,.425f-nodAt(t)*.103f+.005f*sinf(t*1.631f)-ms.railVibY*.42f,.091f+.031f*greetAt(t)+.017f*littleNod(t));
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
 MotionSample ms=motionAt(playhead);
 float wave=ms.armPend;
 float closeup=S(25.99f,27.39f,cue);
 float bowed=.062f*S(23.91f,25.58f,cue)+.272f*S(26.064f,26.998f,cue)-.112f*S(27.02f,27.49f,cue)+.77f*S(27.675f,29.24f,cue)-.916f*S(31.17f,34.284f,cue);
 float breath=(.67f*sinf(1.57*t+.219f*sinf(1.93*t))+.228f*sinf(2.23*t))*(1-.814f*closeup)+1.66f*gather-1.094f*give+.29f*beat(27.86,.101);
 // Subtle contrapposto weight shift & ribcage counter-twist (feet stay grounded on platform).
 float tilt=.897f+.392f*turn-.189f*(1.f-S(31.31f,35.67f,t))+.082f*relax-.767f*(1.f-S(26.9f,31.027f,t))-.085f*up;
 Basis B(rot(-X,tilt));
 V D=B.F,H=B.H,U=B.U;
 float heavySettle=.014f*S(23.2f,29.4f,cue);
 float lean=.022f+.018f*up+.042f*bowed+.014f*beat(12.97,.54)+.012f*gather-.010f*give;
 float shift=.018f*sinf(.68f*t)+.024f*up-.016f*bowed+.008f*wave;
 V p(2.584f,pl+.0015f,1.584f);
 womanAt=p;
 auto q=[&](float x,float y,float z){return p+B(x+shift,y+.005f*breath-heavySettle*S(.35f,1.1f,y),z+lean);};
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
 // Anatomically sculpted neck with sternomastoid ridges, suprasternal hollow & subtle swallow wave.
 float swallow=S(27.85f,28.15f,cue)*(1.f-S(28.65f,29.05f,cue));
 float swallowY=.78f-.56f*S(27.90f,28.82f,cue);
 womanSwallow=swallow;
 patch(36,24,[&](float u,float f){
  float a=tau*u,co=cosf(a),si=sinf(a);
  V ax=unit(mix(H,faceB.H,f)),dir=unit(cross(Y,ax));
  float tendon=.0026f*bellcurve((abs(si)-(.44f+.48f*f))/.16f)*max(co,0.f);
  float hollow=-.0032f*bellcurve(f/.22f)*bellcurve(si/.25f)*max(co,0.f);
  float larynx=.0031f*swallow*bellcurve((f-swallowY)/.14f)*bellcurve(si/.30f)*max(co,0.f);
  float rx=.051f+.014f*sq(1-f)+tendon;
  float rz=.054f+.018f*sq(1-f)+tendon*.4f+hollow+larynx;
  return mix(base,neck+Y*.036f,f)+ax*(si*rx)+dir*(co*rz);
 },[&](float,float f){return sienna*(.78f+.14f*f);},true);
 trackFace[0]=face+faceB.F*.072f;
 portrait(face,faceB,false,1.004f,bowed);
 headscarf(face,faceB,base,B,bowed,up);
 float gatherShawl=S(24.39f,26.06f,cue)-.19f*S(27.19f,29.5f,cue);
 // Compute right-hand shawl grip target first so radiating pinch folds lock directly onto her fingertips.
 V gripWrist=q(.081f-.052f*gatherShawl,1.079f+.12f*gatherShawl,.246f-.027f*gatherShawl);
 blanket(p,B,shift,lean,breath,gatherShawl,up,gripWrist);
 // Cold-night trapezius hunch on inhale/gather, relaxing downward on exhale.
 float hunch=.019f*gather-.015f*give;
 float raiseU=S(4.12f,5.75f,cue);
 float lowerU=S(24.05f,27.65f,cue);
 float wPose=raiseU*(1.f-lowerU);
 for(int s:{-1,1}){
  bool pole=s>0;
  float clavLift=s<0?.026f*up:0.f;
  V shoulder=q(.158f*s-.003f*give,1.310f+clavLift-.012f*closeup+.004f*breath+hunch+(s<0?.007f*ms.armLift:0.f),.004f+.024f*closeup+.015f*give+.008f*gather);
  V wrist;
  if(pole){
   wrist=gripWrist;
  }else{
   // Single-arc raise (Shot 15 -> Shot 6), pendulum-led wave (Shots 6/13/9), single-arc lower (Shot 10 -> rest).
   V low=q(-.132f,1.015f-.008f*bowed,.195f);
   float driftOut=-.068f*S(9.6f,12.2f,cue)-.040f*S(15.2f,19.0f,cue);
   float fatigueDrop=-.052f*S(15.5f,23.8f,cue);
   float pendX=.075f*ms.armPend;
   float pendY=-.015f*ms.armPend*ms.armPend+.014f*ms.armLift;
   float pendZ=.012f*ms.armLift-.006f*ms.armPend;
   V high=q(-.135f+driftOut+pendX,
            1.438f+fatigueDrop+pendY+.008f*sinf(t*1.12f),
            .335f+.008f*cosf(t*1.45f)+.022f*S(12.0f,18.0f,cue)+pendZ);
   V raiseMid=q(-.225f,1.210f,.355f);
   wrist=bez(low,raiseMid,high,raiseU);
   V rest=q(-.128f+.020f*grip,1.002f+.036f*grip,.232f);
   V lowerMid=q(-.238f,1.255f,.365f);
   if(lowerU>.00001f)wrist=bez(wrist,lowerMid,rest,lowerU);
  }
  // Smooth poleVec inside elbowIK preserves exact 0.277m / 0.246m bone lengths across all 42s.
  V poleVec;
  if(pole){
   poleVec=H*.56f+D*.46f-Y*.96f;
  }else{
   V poleLow=H*(-.58f)-D*.22f-Y*1.05f;
   V poleWave=H*(-.44f+.14f*ms.armPend)+D*(.56f+.06f*ms.armLift)-Y*1.10f;
   V poleRest=H*(-.62f)-D*.12f-Y*1.10f;
   poleVec=mix(mix(poleLow,poleWave,wPose),poleRest,lowerU);
  }
  V elbow=elbowIK(shoulder,wrist,poleVec,.277f,.246f);
  V fa=unit(wrist-elbow);
  trackHands[(s+1)/2]=wrist+fa*.033f;
  arm(shoulder,elbow,wrist,H,M(W,SARI,-3),sienna*.943,false);
  if(!pole)silktrail(elbow,wrist,shoulder,B,up);
  if(pole)hand(wrist,-.81f*H+Y*.581f-D*.075f,Y+D*.41f,.62f+.24f*grip,.16f,sienna,.948f,true,false,0.f);
  else{
   // True anatomical LEFT hand (left=true, det(side,up,normal) = -1): thumb points medially (+H) toward her face
   // when palm faces forward (+D) toward the train window, and rotates smoothly inward (+H -> -D) at rest.
   float openOut=S(11.5f,19.5f,cue);
   V wavePalm=unit(D*.96f+H*mix(.24f,.04f,openOut)+U*.10f);
   V restPalm=unit(H*.62f-D*.77f-U*.14f);
   V palmRef=unit(mix(restPalm,wavePalm,wPose));
   V n0=palmRef-fa*dot(palmRef,fa);
   if(len(n0)<.01f)n0=D-fa*dot(D,fa);
   n0=unit(n0);
   V s0=unit(cross(n0,fa));
   // Forearm pronation/supination roll around forearm axis fa.
   float roll=clamp(ms.armPro,-.35f,.35f)*wPose;
   V nR=unit(n0*cosf(roll)+s0*sinf(roll));
   V sR=unit(cross(nR,fa));
   // Lagged wrist ulnar/radial deviation & flexion/extension strictly within anatomical limits.
   // Negative dev at rest lets gravity softly drape the hand downward toward her shawl instead of poking forward.
   float restDrop=-.24f*lowerU-.10f*(1.f-raiseU);
   float dev=clamp(ms.wristUln,-.38f,.38f)*wPose+restDrop;
   float flex=clamp(ms.wristFlx,-.30f,.42f)+.06f*lowerU;
   V along1=unit(fa*cosf(dev)+sR*sinf(dev));
   V s1=unit(sR*cosf(dev)-fa*sinf(dev));
   V along=unit(along1*cosf(flex)-nR*sinf(flex));
   V n1=unit(nR*cosf(flex)+along1*sinf(flex));
   V side=unit(cross(n1,along));
   // Relaxed organic curl & gentle index->pinky cascade (no pinky hook, no stiff stop-sign).
   float tired=S(15.0f,23.0f,cue);
   float curl=.31f-.15f*wPose+.05f*tired*wPose+.12f*lowerU+.06f*grip;
   float spread=.17f+.23f*wPose*(1.f-.30f*tired)+.03f*lowerU;
   float fw=ms.fingerWave,fl=ms.fingerLag;
   float f0=-.03f*wPose+.035f*fw;
   float f1=-.01f*wPose+.045f*mix(fw,fl,.35f);
   float f2=+.015f*wPose+.055f*mix(fw,fl,.70f);
   float f3=+.035f*wPose+.065f*fl;
   hand(wrist,along,side,curl,spread,sienna*.919f,.909f,false,true,0.f,fa,f0,f1,f2,f3,ms.thumbOpp*.75f);
  }
 }
}
#include "passenger.h"
