#pragma once
// Deterministic 60 Hz pre-baked spring-damper motion, train slipstream gusts & rail-joint vibration.
// Baked once inside direct() from t=0..42s so random-access frames & parallel shots stay 100% reproducible.
struct MotionSample{
 float gust=0;         // aerodynamic slipstream from passing coaches & tail wake
 float palluX=0,palluZ=0;
 float trailX=0,trailZ=0;
 float shawlX=0,shawlZ=0;
 float hemLag=0;
 float railVibY=0,railVibX=0;
 // Pre-baked 60 Hz spring-damped woman's left-arm & wrist wave state (indexed by playhead 0..42s).
 float armPend=0;      // leading forearm/elbow pendulum swing (-1..+1)
 float armLift=0;      // organic breath/phrasing vertical sway on forearm
 float armPro=0;       // forearm pronation/supination roll (rad)
 float wristUln=0;     // lagged wrist radial/ulnar deviation (~80ms behind forearm, rad)
 float wristFlx=0;     // lagged wrist flexion/extension (rad)
 float waveEnv=0;      // expressive wave activity envelope (0..1)
 float fingerWave=0;   // secondary spring trailing wrist for staggered finger curl
 float fingerLag=0;    // distal/pinky trailing cascade spring
 float thumbOpp=0;     // gentle thumb opposition/relaxation offset
};
constexpr int MOTION_HZ=60;
constexpr int MOTION_N=42*MOTION_HZ+4;
MotionSample motionBuf[MOTION_N];
bool motionReady=false;
void bakeMotion(){
 const float dt=1.f/float(MOTION_HZ);
 // Spring-damper states (pos, vel) for silk pallu, arm silktrail, heavier wool shawl, saree hem & carriage body.
 float px=0,pvx=0,pz=0,pvz=0;
 float tx=0,tvx=0,tz=0,tvz=0;
 float sx=0,svx=0,sz=0,svz=0;
 float hx=0,hvx=0;
 float ry=0,rvy=0,rx=0,rvx=0;
 // Two-stage biomechanical arm -> wrist -> finger wave spring states.
 float ap=0,apv=0,al=0,alv=0,pr=0,prv=0;
 float wu=0,wuv=0,wf=0,wfv=0;
 float fw=0,fwv=0,fl=0,flv=0;
 float to=0,tov=0;
 auto bell=[](float v){return expf(-v*v);};
 // C1-smooth asymmetric lobe: brisk organic rise, lingering rounded apex, softer settle.
 auto asym=[](float c,float at,float rise,float fall){
  float d=c-at,w=d<0.f?rise:fall;
  return expf(-sq(d/max(w,1e-4f)));
 };
 float lastZ=windowAt(0);
 for(int k=0;k<MOTION_N;k++){
  float t=k*dt;
  float cue=acting(t);
  float wz=windowAt(t);
  float spd=clamp((wz-lastZ)/dt,0.f,24.f);
  lastZ=wz;
  float cz=wz-hero;
  float tzTail=cz-engineLen-coaches*coachLen;
  // Aerodynamic slipstream: pulses gently at each 18.37m coach gap & surges as tail coach clears (19-25.5s).
  float along=1.584f-cz;
  float passing=(along>-engineLen&&1.584f>tzTail)?1.f:0.f;
  float coachPos=fmodf(max(0.f,along-engineLen),coachLen);
  float gapPulse=bell(min(coachPos,coachLen-coachPos)/1.4f)*passing;
  float tailWake=expf(-sq((t-22.3f)/1.85f))*1.35f;
  float baseWind=.18f+.10f*sinf(t*.87f)+.06f*sinf(t*2.13f+.7f)+.04f*cosf(t*3.71f);
  float gust=baseWind+passing*(.32f+.018f*spd+.34f*gapPulse)+tailWake;
  // Subtle arm/body motion impulses (matching farewell.h cue curve) driving silk & wool inertia.
  float upCue=S(4.1f,5.7f,cue)*(1.f-S(24.7f,26.6f,cue));
  float upVel=sinf(cue*1.8f)*upCue*.035f;
  float gatherImp=bell((cue-27.3f)/.55f)*-.045f;
  // Force targets: wind pushes cloth slightly backward (-Z) and laterally away from track (+X).
  float targetPX=.022f*gust+.008f*sinf(t*1.9f)+upVel*.4f;
  float targetPZ=-.042f*gust-.012f*sinf(t*1.5f+.6f);
  float targetTX=.016f*gust+upVel*1.1f;
  float targetTZ=-.032f*gust-.014f*cosf(t*2.2f);
  float targetSX=.010f*gust+gatherImp*.35f;
  float targetSZ=-.020f*gust+gatherImp*.55f;
  float targetH=.018f*gust;
  auto step=[&](float&x,float&v,float tgt,float omega,float zeta){
   float acc=omega*omega*(tgt-x)-2.f*zeta*omega*v;
   v+=acc*dt;x+=v*dt;
  };
  // 2x sub-stepped integration keeps stiff wrist/finger springs unconditionally smooth & deterministic.
  auto step2=[&](float&x,float&v,float tgt,float omega,float zeta){
   float h=dt*.5f;
   for(int s=0;s<2;s++){
    float acc=omega*omega*(tgt-x)-2.f*zeta*omega*v;
    v+=acc*h;x+=v*h;
   }
  };
  // Silk is lighter/livelier (higher omega, lower damping); wool shawl is heavier/slower.
  step(px,pvx,targetPX,5.2f,.42f);
  step(pz,pvz,targetPZ,4.8f,.40f);
  step(tx,tvx,targetTX,6.4f,.46f);
  step(tz,tvz,targetTZ,5.8f,.44f);
  step(sx,svx,targetSX,3.4f,.62f);
  step(sz,svz,targetSZ,3.2f,.60f);
  step(hx,hvx,targetH,3.9f,.55f);
  // Rail-joint carriage vibration: classic Bangladesh Railway double-thump every ~12.8m.
  float railPhase=fmodf(max(0.f,wz+38.f),12.8f);
  float thump=(bell((railPhase-.35f)/.22f)+.85f*bell((railPhase-2.15f)/.22f));
  float railDrive=clamp(spd/9.f,0.f,1.2f)*(.0065f*thump+.0018f*sinf(t*17.3f));
  float latDrive=clamp(spd/9.f,0.f,1.2f)*.0048f*(sinf(t*3.1f)+.45f*sinf(t*7.7f+.8f));
  step(ry,rvy,railDrive,14.f,.58f);
  step(rx,rvx,latDrive,4.5f,.52f);
  // Organic asymmetric left-arm wave phrasing across Shot 6 (cue 5..11), Shot 13 (11..17), Shot 9 (17..24.8).
  float wEnv=S(4.65f,5.75f,cue)*(1.f-S(22.8f,25.25f,cue));
  float tired=S(12.0f,23.0f,cue);
  float lowerEnv=S(23.8f,27.4f,cue);
  float w=
   // Shot 6: warm affectionate opening swings (faster lift, lingering tender apex, gentle return).
   +.88f*asym(cue, 5.38f,.28f,.40f)
   -.95f*asym(cue, 6.14f,.30f,.44f)
   +.82f*asym(cue, 6.98f,.32f,.48f)
   -.72f*asym(cue, 7.82f,.32f,.46f)
   +.64f*asym(cue, 8.76f,.38f,.52f)
   -.74f*asym(cue, 9.64f,.36f,.50f)
   +.68f*asym(cue,10.52f,.38f,.54f)
   // Shot 13: slightly slower parting waves with gentle hesitation as the coach accelerates away.
   -.66f*asym(cue,11.46f,.40f,.58f)
   +.60f*asym(cue,12.48f,.44f,.62f)
   -.56f*asym(cue,13.48f,.44f,.64f)
   +.52f*asym(cue,14.56f,.48f,.70f)
   -.46f*asym(cue,15.66f,.48f,.72f)
   +.42f*asym(cue,16.80f,.54f,.76f)
   // Shot 9: wistful, tired, slowing farewell before a quiet hesitation and lowering release.
   -.38f*asym(cue,18.08f,.58f,.84f)
   +.36f*asym(cue,19.48f,.64f,.94f)
   -.32f*asym(cue,20.96f,.66f,.96f)
   +.28f*asym(cue,22.46f,.70f,1.05f)
   -.16f*asym(cue,23.85f,.65f,.92f);
  // Delicate low-amplitude emotional tremor as her arm tires (never a mechanical buzz).
  float tremor=(.022f*sinf(t*4.9f+.4f)+.014f*cosf(t*7.3f))*tired*wEnv;
  float tgtWave=w*wEnv+tremor;
  float tgtLift=(.16f*sinf(cue*2.1f)+.25f*asym(cue,24.6f,.35f,.55f)+.20f*fabsf(w))*wEnv;
  float tgtPro=(.16f*w+.06f*tired)*wEnv-.05f*S(24.0f,26.5f,cue);
  // Stage 1: Forearm / elbow leads each wave stroke.
  step2(ap,apv,tgtWave,9.2f,.72f);
  step2(al,alv,tgtLift,6.6f,.78f);
  step2(pr,prv,tgtPro,7.0f,.80f);
  // Stage 2: Wrist trails ~67-83ms behind forearm via damped 2nd-order tendon/ligament elasticity.
  float tgtUln=.29f*ap+.028f*sinf(t*3.7f)*tired*wEnv;
  float tgtFlx=(.23f-.08f*tired)*wEnv+.055f*clamp(apv,-2.8f,2.8f)+.07f*asym(cue,25.0f,.55f,.85f)+.04f*lowerEnv;
  step2(wu,wuv,tgtUln,14.5f,.62f);
  step2(wf,wfv,tgtFlx,13.0f,.68f);
  // Stage 3: Staggered finger wave cascade & gentle thumb opposition trail behind the wrist.
  step2(fw,fwv,wu*1.1f+.04f*sinf(t*1.9f)*wEnv,12.0f,.66f);
  step2(fl,flv,fw,11.0f,.70f);
  float tgtThumb=-.14f*wEnv*(1.f-.45f*tired)+.14f*lowerEnv+.06f*(1.f-wEnv)*(1.f-lowerEnv);
  step2(to,tov,tgtThumb,5.5f,.86f);
  motionBuf[k]={gust,px,pz,tx,tz,sx,sz,hx,ry,rx,ap,al,pr,wu,wf,wEnv,fw,fl,to};
 }
 motionReady=true;
}
inline MotionSample motionAt(float t){
 if(!motionReady)bakeMotion();
 float f=clamp(t*float(MOTION_HZ),0.f,float(MOTION_N-2));
 int i=int(f);float u=f-i;
 const MotionSample&a=motionBuf[i],&b=motionBuf[i+1];
 return {
  mix(a.gust,b.gust,u),
  mix(a.palluX,b.palluX,u),mix(a.palluZ,b.palluZ,u),
  mix(a.trailX,b.trailX,u),mix(a.trailZ,b.trailZ,u),
  mix(a.shawlX,b.shawlX,u),mix(a.shawlZ,b.shawlZ,u),
  mix(a.hemLag,b.hemLag,u),
  mix(a.railVibY,b.railVibY,u),mix(a.railVibX,b.railVibX,u),
  mix(a.armPend,b.armPend,u),mix(a.armLift,b.armLift,u),
  mix(a.armPro,b.armPro,u),mix(a.wristUln,b.wristUln,u),
  mix(a.wristFlx,b.wristFlx,u),mix(a.waveEnv,b.waveEnv,u),
  mix(a.fingerWave,b.fingerWave,u),mix(a.fingerLag,b.fingerLag,u),
  mix(a.thumbOpp,b.thumbOpp,u)
 };
}
