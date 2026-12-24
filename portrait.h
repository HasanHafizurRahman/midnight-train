#pragma once
// Millimetre profiles. The neutral face is modulated by lid, cheek and mouth action.
void portrait(V h,Basis B,bool male,float scale,float sadness){
 V H=B.H,U=B.U,D=B.F;
 // Acting beats in screen seconds. Her eyes shift in saccades and her mouth softens before her eyes.
 float t0=acting(playhead);
 auto beat=[&](float at,float spread){return bellcurve((t0-at)/spread);};
 float holding=S(3.36f,5.48f,t0)*(1-S(11.97f,14.72f,t0));
 float tired=S(14.63f,18.33f,t0);
 float pressure=.55f*beat(4.03,.45)+.28f*beat(10.4,.91)+.73f*beat(16.92,1.43)
              +.47f*beat(22.6,1.27)+.87f*beat(25.73,.84)+.73f*beat(28.92,.517);
 // Duchenne split: eyes lift/crinkle slightly before the mouth and linger longer as the train departs.
 float smileMouth=male?S(3.83f,5.42f,t0)*(.465f+.274f*beat(6.55,.629)+.147f*beat(8.41,.58))*(1-S(8.45,10.95,t0)):
    S(3.55f,5.45f,t0)*(1-S(11.35f,13.95f,t0))*(.734f+.219f*beat(7.669,.67)+.173f*beat(12.25,.88)-.094f*beat(9.97,.37));
 float smileEye=male?S(3.65f,5.25f,t0)*(.52f+.26f*beat(6.60,.68)+.15f*beat(8.45,.65))*(1-S(8.85,11.65,t0)):
    S(3.25f,5.10f,t0)*(1-S(12.45f,15.35f,t0))*(.78f+.20f*beat(7.70,.72)+.18f*beat(12.60,.95));
 float smile=smileMouth;
 float still=male?.39f*S(5.77,11.45,t0):sat(.056f+.54f*tired+.22f*sat(sadness)+.154f*pressure);
 // Asymmetric blink physics: brisk close (~65ms), brief hold, gentler slower open (~165ms).
 float blink=0;
 auto lid=[&](float t,float hold,float speed=1.f){
   float m=(t0-t)*speed;
   float closeE=S(-.065f,.0f,m);
   float openE=1.f-S(hold,hold+.165f,m);
   blink=max(blink,closeE*openE);
 };
 if(male){
   lid(2.37,.036f);lid(6.92,.045f,.94f);lid(9.84,.024f);
 }else{
   for(float a:{2.13f,4.03f,7.32f,10.29f,16.01f,19.12f,20.27f,23.23f,25.48f,26.211f,33.173f})lid(a,.024f);
   lid(12.37,.058f,.94f);lid(25.187,.036f,.96f);
   lid(28.53,.285f,.739f);lid(30.16,.125f,.778f);
 }
 V goal=male?V(2.591f,2.285f,1.625f):V(1.376f,2.531f,carZ+hero+.077f);
 V view=unit(goal-h);
 float eyesAcross=clamp(dot(view,H),-.405f,.405f);
 float eyesDown=clamp(-dot(view,U),-.288f,.288f);
 float release=S(15.f,21.f,t0);
 // Discrete fast saccadic jumps (~80ms transition) between fixation targets instead of linear glide.
 auto sac=[&](float ta,float tb,float val){return S(ta,ta+.075f,t0)*(1.f-S(tb,tb+.085f,t0))*val;};
 float micro=0.008f*sinf(t0*11.3f)+0.005f*sinf(t0*19.7f+1.1f);
 float gaze=eyesAcross+micro;
 float down=eyesDown;
 if(!male){
   // Son's face -> waving hand -> hand on heart -> face -> receding window -> tail lamp -> shawl -> horizon.
   float sacX=sac(6.15f,7.15f,-.055f)+sac(8.05f,8.95f,.045f)+sac(13.20f,14.35f,-.038f)+sac(21.10f,22.40f,.062f);
   float sacY=sac(6.15f,7.15f,.085f)+sac(8.05f,8.95f,.062f)+sac(13.35f,14.10f,.045f)+sac(25.52f,26.65f,.11f);
   gaze=mix(gaze+sacX,.051f+.081f*beat(25.44,.619)-.072f*beat(27.067,.706)+sac(25.40f,26.05f,.05f),release);
   down=mix(down+sacY,-.018f+.42f*S(25.55f,26.02f,t0)-.306f*S(26.76f,27.34f,t0)+.159f*beat(29.21,.824)-.214f*S(30.9f,31.74f,t0),release);
   down+=.055f*beat(7.14,.38f)+.032f*beat(13.66,.38f);
 }
 if(male){
   // Quick saccade down to her raised palm, crisp return to her eyes before the nod, brief glance at chest/rail.
   float sacHand=sac(6.35f,6.78f,1.f);
   float sacRail=sac(8.55f,8.95f,1.f);
   gaze+=-.095f*sacHand-.028f*sacRail;
   down+=.135f*sacHand+.075f*sacRail+.048f*beat(6.92,.24f);
 }
 float sorrow=male?.21f*beat(5.41,.48)+.288f*S(8.48,10.68,t0):.30f*tired+.38f*beat(24.82,.79)+.39f*beat(27.673,.811)-.092f*beat(30.03,1.53);
 // Nostril flare on deep cold inhale (27.3s), subtle chin mentalis dimple during restrained grief.
 float flare=male?.18f*beat(8.2f,.55f):sat(.85f*beat(27.28f,.44f)+.42f*beat(24.9f,.62f));
 float mentalis=male?0.f:sat(.65f*beat(25.55f,.75f)+.85f*beat(27.65f,.72f)+.45f*beat(28.85f,.60f));
 if(!male){
   womanNostril=flare;
   womanSorrow=sorrow;
   womanMentalis=mentalis;
   blink=max(blink,.397f*S(28.42f,28.89f,t0)*(1-S(30.66f,31.64f,t0)));
   down+=.163f*S(28.52f,29.19f,t0)*(1-S(30.68f,31.67f,t0));
 }
 // Orbicularis oculi lifts the lower lid with smileEye (lingers after mouth softens).
 float lowerLid=male?.82f*smileEye+.17f*still:.90f*smileEye+.54f*sorrow+.162f*pressure;
 float compress=male?.115f+.327f*beat(9.77,.421):pressure;
 if(!male){womanOrigin=h;womanFront=D;womanRight=H;womanUp=U;}
 M derm(male?0x985f42:0xad7054,FACE,male?-2:-1);
 M hair(0x170f10,LOCKS),lash(0x241514,LIDS),crease(0x643527,LIDS),um(0x7f4235,LIDS);
 const float skull[][5]={{-111,6,72,59,1.02},{-108,19,84,35,1.023},{-101,31,91,16,.997},{-94,39,95,-2,.968},{-83,49,93,-23,.917},{-76,53,92,-32,.872},{-63,58.6,97,-48,.877},{-46,63.4,96,-69,.895},{-31,67.6,92,-91,.915},{-16,71,91,-102,.829},{0,70.3,86,-106,.833},{15,70.7,95,-107,.854},{24,71,94,-107,.919},{45,74.45,89,-104,.948},{60,73,85,-99,.983},{82,63,70,-89,1},{100,46,50,-64,1},{112,27,30,-39,1},{118,.02,-7,-7,1}};
 // A longer jaw, a recessed orbit and a flatter occiput below the ear.
 const float young[][5]={
   {-111,7,75,66,1.03},{-108,20,87,43,.99},{-100,33,95,17,.95},
   {-90,44,98,2,.90},{-78,52,95,-13,.858},{-65,59,96.8,-39,.837},
   {-52,62.7,97.1,-63,.833},{-36,65.8,93.3,-88,.829},{-19,70.6,92.6,-102,.819},
   {0,70.1,90.8,-107,.843},{15,70.6,94.6,-108,.881},{29,71.5,94.1,-108,.89},
   {48,73,89,-105,.928},{65,71,82,-98,.97},{82,64,71,-89,1},
   {100,48,53,-67,1},{113,26,27,-40,1},{118,.02,-7,-7,1}};
 auto prof=[&](float y,int col){return male?profile(young,y,col):profile(skull,y,col);};
 auto loc=[&](float x,float y,float z){return h+B(x*(male?1.028f:1.f),y,z)*(.001f*scale);};
 auto get=[&](float a,float y,float extra){
   float s=sinf(a), c=cosf(a),l=abs(s);
   float breadth=prof(y,1),hi=prof(y,2),lo=prof(y,3);
   float x=(breadth+extra)*s;
   float z=.5f*(hi+lo)+(.5f*(hi-lo)+extra)*copysignf(powf(abs(c),prof(y,4)),c);
   float r=fabs(x);
   if(male)x*=1+.05f*bellcurve((y+76)/19)*S(24.f,46.f,r);
   if(c>0){
     float socket=bellcurve((r-31.f)/20.57f);
     float tip=bellcurve((y+30.f)/9.76f);
     float alae=bellcurve((r-11.65f)/6.8f)*bellcurve((y+32)/6.7f);
     float mouth=bellcurve((y+56)/17.1f)*bellcurve(x/25);
     float cheek=bellcurve((r-40)/22)*bellcurve((y+22-smile*4)/17);
     float line=bellcurve((r-19+.48f*(y+38))/3.91f)*bellcurve((y+47.f)/16.f);
     float philtrum=bellcurve((y+45)/5.67f);
     float chin=bellcurve((y+89)/11.2f)*bellcurve(r/19.f);
     z-=socket*(6.09f*bellcurve(y/11.f)+1.31f*bellcurve((y+11)/3.8f));
     z+=socket*(male?3.94f:2.26f)*bellcurve((y-14)/8.53f);
     z+=(4.748f+smile*3.26f)*cheek+.99f*bellcurve((y+24)/23)*bellcurve((r-46)/17);
     z+=mouth*(male?5.69f:5.08f)+chin*3.58f-line*(1.49f+smile*1.814f);
     z+=philtrum*(1.42f*bellcurve((r-3.5)/1.78f)-.76f*bellcurve(x/2.3f));
     z+=(male?1.07f:1.f)*(12.41f*bellcurve((y+14)/21.4f)+13.58f*tip)*bellcurve(x/(8.21f+tip*2.7f));
     z+=alae*7.32f+tip*2.16f*bellcurve(x/17.f);
     z-=bellcurve((y+75)/4.49f)*2.069f*bellcurve(x/13.1f);
     z+=.63f*sinf(.029f*x-.077f*y);
     if(male){
       float plane=bellcurve((r-34)/24)*bellcurve((y+25)/14);
       float bridge=bellcurve((y+8)/20)*bellcurve(x/9.8f);
       float browRidge=bellcurve((y-12.42f)/8.7f)*bellcurve((r-24)/24);
       z+=3.05f*bridge+1.57f*browRidge+1.24f*chin;
       z-=1.27f*socket*bellcurve(y/9.3f)+2.51f*cheek+1.41f*mouth;
       z+=1.91f*plane+1.73f*smile*cheek+.9f*alae;
       z-=3.27f*bellcurve((r-44)/16.6f)*bellcurve((y+49)/16.5f);
       z-=2.3f*smile*bellcurve((r-27.f)/4.2f)*bellcurve((y+49)/6.9f);
       z+=1.37f*socket*bellcurve((y+13)/4.67f)+.87f*sorrow*browRidge;
       z+=.62f*bellcurve((y+21)/16.f)*sin(.097f*x);
       z+=2.6f*bellcurve((y+73.f)/8)*bellcurve(x/16.f)*compress;
     }
     if(!male){
       // Refined mature jaw angle & subtle zygomatic -> sub-malar cheek plane (less puffy lower face).
       x*=1.f+.030f*bellcurve((y+78.f)/19)*S(24,52,r);
       float subMalar=bellcurve((r-43.f)/14.f)*bellcurve((y+44.f)/13.f);
       float browShelf=bellcurve((r-31.f)/20.f)*bellcurve((y-13.5f)/6.5f);
       // Deeper orbital eye socket so eyes sit convincingly recessed under the brow ridge.
       z-=2.35f*socket*bellcurve((y-1.5f)/9.5f);
       z+=2.15f*browShelf;
       z-=1.35f*subMalar;
       z+=bellcurve((r-32)/16.3f)*bellcurve((y+25.f-6.f*smileEye)/15.5f)*(1.45f+3.05f*smileEye);
       z-=smileMouth*bellcurve((r-28.f)/4.46f)*bellcurve((y+47.f)/6.31f)*1.138f;
       z+=1.95f*bellcurve((y+78)/7.38f)*bellcurve(r/16.51f)*(compress+mentalis*.55f);
       z+=1.38f*bellcurve((y-9.f)/4.14f)*bellcurve((r-17.f)/9.0f)*sorrow;
       z-=line*1.147f+.84f*socket*bellcurve((y+11.42f)/3.154f);
       z+=1.35f*socket*bellcurve((y+16.7f)/4.041f)+.95f*bellcurve((r-35.f)/13.f)*bellcurve((y+61.f)/14.f);
       // Sharper dorsal bridge plane, tip cartilage bevel, septum & subtle nostril flare on inhale.
       z+=1.45f*bellcurve((y+6.f)/13.f)*bellcurve(x/5.6f);
       z+=1.15f*bellcurve((r-11.2f)/3.4f)*bellcurve((y+34.5f)/3.8f)*(1.f+.55f*flare);
       z+=1.25f*bellcurve(x/2.2f)*bellcurve((y+36.5f)/3.1f);
       x+=copysignf(1.05f*flare*bellcurve((r-11.f)/4.5f)*bellcurve((y+33.f)/5.5f),x);
       z-=0.95f*bellcurve((r-23.5f)/3.4f)*bellcurve((y+57.5f)/3.6f);
       // Crisp chin definition with slight mentalis lift during restrained emotion.
       z+=1.15f*bellcurve((y+88.f)/8.5f)*bellcurve(r/14.f)*(1.f+.28f*mentalis);
       float under=S(52.f,73.f,y+8.f*S(36.f,64.f,r));
       float ears=S(49.f,72.f,r)*S(3.f,34.f,y);
       z-=(16.f*under+8.f*ears)*sat(c*1.47f);
       x*=(1.f-.108f*ears-.157f*under);
     }
   }
   return loc(x,y+extra*max(-.6f,y*.0086f),z);
 };
 auto at=[&](float x,float y,float lift=0.f){return get(asinf(clamp(x/prof(y,1),-.998f,.998f)),y,0)+D*(.001f*lift);};
 // Concentrate surface samples at mouth, nose and eyelids.
 int first=b->pt.size();
 strip(145,126,[&](float u,float v){float s=u*2-1;return get(pi*s*(.327f+.673f*s*s),-111.f+228.97f*v,0);},derm,true);
 for(int j=first;j<(int)b->pt.size();j++){
   auto &v=b->pt[j]; V k=(v.p-h)*(1000.f/scale);
   v.u=dot(k,H); v.v=dot(k,U);
 }
 for(int i:{-1,1}){
  float span=male?29.72f:30.964f;
  float glance=12.38f*gaze;
  float eyebrowInner=still*2.1f+smile*.38f+6.62f*sorrow+.874f*beat(7.77,.67);
  int eyeIdx=(male?2:0)+(i>0?1:0);
  eyeState[eyeIdx]={gaze,down,blink,down,smile,sorrow,float(i)};
  auto eye=[&](float u,float v){
    float rr=powf(max(.0001f,sinf(pi*u)),.805f);
    float aperture=(male?8.25f:9.72f)-1.413f*lowerLid-.569f*still-1.235f*max(0.f,down)-.511f*compress;
    float y=-1.91f+2.58f*u+i*.343f+rr*(-4.07f+1.13f*lowerLid+.16f*blink+v*aperture*(1-blink)-2.66f*down);
    // True domed eyeball curvature with a subtle corneal bulge centered on the gaze direction.
    float eu=(u-.449f-i*(gaze*.398f))*2.1f;
    float ev=(v-.515f+down*.85f)*1.75f;
    float dome=sqrtf(max(0.f,1.f-sq((u-.5f)*1.86f)-sq((v-.5f)*1.65f)));
    float cornea=.62f*bellcurve((eu*eu+ev*ev)/.18f);
    if(male){
      y+=.47f+.78f*rr-.59f*sq(1-u)+.24f*sin(u*tau);
      return at(i*(16.f+span*u),y,.28f+rr*2.45f+dome*1.55f+cornea*.65f);
    }
    return at(i*(15.57f+span*u),y,1.08f+2.05f*rr+dome*1.38f+cornea*.58f);
  };
  if(blink<.976f){
   // Per-pixel sclera, smooth limbal ring, radial iris fibers, pupil, caruncle & lid AO in skinlight.h.
   strip(44,22,eye,M(W,GAZE,-10-eyeIdx),false);
   if(blink<.55f&&down<.33f){
    if(male){
      V g=eye(.391f+i*glance/span,.69f-down*.54f)+D*.00048f;
      oval(g,{.00072f,.00060f,.00060f},M(V(.98,.78,.58),EMIT),8,5);
      V g2=eye(.56f+i*glance/span,.36f-down*.54f)+D*.00042f;
      oval(g2,{.00034f,.00028f,.00030f},M(V(.36,.52,.66),EMIT),6,4);
    }else{
      V gl=eye(.372f+i*glance/span,.678f-down*.542f)+D*.00062f;
      oval(gl,{.00095f,.00092f,.00072f},M(V(.92,.76,.62),EMIT),8,5);
      V gl2=eye(.545f+i*glance/span,.38f-down*.542f)+D*.00048f;
      oval(gl2,{.00042f,.00036f,.00036f},M(V(.38,.53,.66),EMIT),6,4);
    }
   }
  }
  for(int k:{0,1}){
   auto lidBand=[&](float u,float v){
    float w=sin(u*pi);return eye(u,k)+D*(w*(.00021f+.00089f*sinf(v*pi)-.00385f*v*v))+U*((k?1.f:-1.f)*v*w*(k?.0086f:.0053f)+.00021f);
   };
   patch(30,8,lidBand,[&](float u,float v){return M(mix(crease.col,derm.col,.28f+.68f*v),LIDS);});
   // Delicate lash-line root strip.
   strand(24,[&](float u){return lidBand(u,.025f)+D*.00095f;},k?.00046f:.00028f,k?(male?.00062f:.00082f):.00034f,k?lash:um,5);
   // Subtle soft upper-lid fold (supratarsal crease) tucked naturally instead of a heavy wire.
   if(k)strand(22,[&](float u){return lidBand(.045f+.90f*u,.59f)+D*.00095f;},.00029f,.00022f,crease*.92f,5);
  }
  // Individual curved tapered eyelashes fanning outward from upper and lower lid margins.
  {
   int nUpper=male?20:36,nLower=male?8:15;
   for(int j=0;j<nUpper;j++){
     float u=.065f+.90f*j/float(nUpper-1);
     float rnd1=rnm(j*97+eyeIdx*173+11),rnd2=rnm(j*149+eyeIdx*211+23);
     float env=S(.03f,.32f,u)*S(1.03f,.82f,u);
     float length=(male?.0033f:.0050f)*(.62f+.48f*u+.14f*rnd1)*env;
     float curl=(male?.24f:.48f)+.16f*rnd2;
     V root=eye(u+.008f*(rnd1-.5f),1.f)+D*.00072f;
     // Subtle natural clumping & outward sweep like real lashes.
     float clump=sinf(j*1.7f)*.12f;
     float fan=(u-.32f)*1.10f+clump+.14f*(rnd2-.5f);
     V outDir=unit(D*(.90f-.16f*u)+H*(i*fan*.46f)+U*(.18f-.38f*blink));
     V tipDir=unit(D*.34f+H*(i*fan*.52f)+U*(curl+.26f*u-.82f*blink));
     V mid=root+outDir*(length*.54f);
     V tip=mid+tipDir*(length*.54f);
     strand(4,[&](float t){return bez(root,mid,tip,t);},male?.00024f:.00035f,.00007f,M(0x160e0e,LIDS),4);
   }
   for(int j=0;j<nLower;j++){
     float u=.15f+.74f*j/float(nLower-1);
     float rnd1=rnm(j*131+eyeIdx*89+37);
     float length=(male?.0018f:.0024f)*(.65f+.40f*rnd1)*sinf(pi*clamp(u,0.f,1.f));
     V root=eye(u,0.f)+D*.00062f;
     float fan=(u-.42f)*.80f;
     V mid=root+unit(D*.86f+H*(i*fan*.34f)-U*.44f)*(length*.54f);
     V tip=mid+unit(D*.52f+H*(i*fan*.40f)-U*.72f)*(length*.50f);
     strand(3,[&](float t){return bez(root,mid,tip,t);},male?.00015f:.00019f,.00005f,M(0x1c1211,LIDS),4);
   }
  }
  if(!male){
    // A subtle wet lower waterline with a soft corner glint during emotional beats.
    auto water=[&](float u){return eye(.10f+.80f*u,.027f)+D*.00072f+U*.00004f;};
    strand(20,water,.00014f,.00018f,M(V(.44,.30,.20)*(.30f+.55f*sorrow),EMIT),4);
    if(blink<.38f && t0>20.5f) oval(water(.26f),V(.00048f,.00032f,.00038f),M(V(.52,.49,.48)*(.18f+sorrow*.7f),EMIT),6,4);
  }
  auto lineBrow=[&](float u,float v){
    float uc=clamp(u,0.f,1.f);
    // Subtle corrugator grief pull draws the inner 1/3 slightly inward and upward with faint asymmetry.
    float asymB=(i>0?1.08f:.93f);
    float innerPull=(male?0.f:1.65f*sorrow*sq(1-uc));
    float x=12.2f+uc*41.4f-innerPull;
    float thick=male?6.6f:(5.8f-.9f*uc);
    float y=15.74f+eyebrowInner*asymB*sq(1-uc)+5.44f*sin(3.186f*uc)-4.63f*uc+1.085f*i-.945f*smileEye+v*thick*powf(max(.001f,1.011f-uc),.62f);
    if(male)y+=-2.31f-.89f*i-2.28f*sq(1-uc)+1.38f*bellcurve((uc-.712f)/.24f)+.43f*sin(19*uc)+2.01f*v;
    return at(i*x,y,1.05f+.34f*cosf(v*pi));
  };
  // Soft feathered skin-blended brow shadow bed so there are never bald gaps or sharp inner edges.
  patch(30,8,lineBrow,[&](float u,float v){
    float fade=S(0.f,.26f,u)*S(1.01f,.70f,u)*sinf(pi*clamp(v,0.f,1.f));
    float mixHair=(male?.38f:.52f)*fade*(.85f+.15f*rnm(int(978*u+34*v)));
    return M(mix(derm.col,lash.col,mixHair),LIDS);
  });
  // Stratified silky brow hairs following natural South Asian brow flow (soft feathered inner head).
  int nBrow=male?72:136;
  for(int k=0;k<nBrow;k++){
    float baseU=.015f+.91f*(k+.5f)/float(nBrow);
    float a=clamp(baseU+(rnm(23829+k*155+eyeIdx*71)-.5f)*.052f,.005f,.945f);
    float b=.06f+.76f*rnm(k*43+378+eyeIdx*19);
    float du=male?(.055f+.050f*a):(.036f+.064f*S(.05f,.40f,a));
    float dv=male?(1.12f-.50f*a):mix(.74f,-.24f,S(.08f,.80f,a))*(.72f+.32f*rnm(k*29+13));
    float headTaper=S(0.f,.16f,a)*.45f+.55f;
    float bRad=(male?.00035f:.00039f)*headTaper*(1.f-.28f*S(.70f,1.f,a));
    M bCol(k%5==0?0x2d1b16:(k%3==0?0x211412:0x170e0e),LOCKS);
    strand(4,[&](float v){
      return lineBrow(a+v*du,b-.18f+v*dv+.12f*sinf(v*pi))+D*.00068f;
    },bRad,.00008f,bCol,4);
  }
  if(male){
   strand(23,[&](float v){return eye(.138f+.758f*v,.055f)+D*.00045f;},.00013f,.00016f,M(V(.342,.187,.119),EMIT),4);
  }
  // Nostril openings tucked inside softly sculpted alar wings.
  auto nostril=[&](float u,float v){return at(i*(7.55f+3.55f*cosf(tau*u)*v),-35.42f+1.42f*sinf(tau*u)*v+1.05f*cosf(tau*u)*v,1.10f);};
  strip(18,5,nostril,M(0x281111,LIDS),true);
  if(!male){
    // Subtle flush alar crease rim blended gently into the nostril wing.
    strand(12,[&](float u){float a=u*pi*1.08f-.04f;return at(i*(7.3f+4.25f*cosf(a)),-35.0f+2.05f*sinf(a)+.85f*cosf(a),.98f);},.00055f,.00042f,derm*.87f,5);
  }
  if(male){
    // Sculpted ear: recessed concha bowl, rolled helix rim, antihelix Y-ridge, tragus & soft lobule.
    auto ear=[&](float u,float v){
       float a=u*tau,co=cosf(a),si=sinf(a);
       float y=v*(co*30.5f+1.5f*si),z=v*(si*(16.8f+co*2.6f)-5.0f*co);
       float helix=4.9f*bellcurve((v-.86f)/.11f)*S(-.75f,.95f,co+si*.3f);
       float concha=-6.2f*bellcurve((v-.34f)/.21f)*bellcurve((si+.15f)/.62f)*bellcurve((co-.05f)/.68f);
       float antihelix=2.6f*bellcurve((v-.60f)/.12f)*S(.1f,.85f,-si+.35f);
       float tragus=2.8f*bellcurve((v-.40f)/.14f)*bellcurve((si-.72f)/.24f)*bellcurve((y+6.f)/8.f);
       float lobule=3.2f*bellcurve((y+22.f)/7.2f)*bellcurve((v-.72f)/.22f);
       float width=71.8f-1.8f*si*v+helix+concha+antihelix+tragus+lobule+v*1.5f-6.8f*S(.88f,1.f,v);
       return loc(i*width,y-8.f,z-2.5f);
    };
    patch(48,26,ear,[&](float u,float v){
      float a=u*tau,co=cosf(a),si=sinf(a);
      float cav=bellcurve((v-.34f)/.22f)*bellcurve((si+.15f)/.60f)*bellcurve((co-.05f)/.65f);
      float rim=bellcurve((v-.86f)/.12f);
      V c=mix(rgb(0x6e3528),rgb(0xc27756),S(.12f,.82f,v)*(.72f+.28f*rim));
      c=mix(c,rgb(0x451f18),cav*.78f);
      return M(c,FINGERS);
    },true);
   }
 }
 // Cupid's bow, asymmetric mouth corners, mentalis tremor & recessed oral cavity backing.
 float corner=(male?23.1f:22.47f)+3.29f*smileMouth-.914f*compress;
 float part=male?.97f*smileMouth+.67f*beat(8.31,.622):.42f*smileMouth+1.38f*beat(27.313,.512)+1.1f*beat(28.335,.435);
 float asymLip=male?.48f*smileMouth:.55f*smileMouth-.42f*sorrow;
 float catchLip=male?.54f*beat(9.87,.52):.72f*beat(27.72,.34)*sinf(37.8f*t0)+.52f*beat(25.33,.58)*sinf(24.83f*t0)+.34f*mentalis*sinf(29.1f*t0);
 auto lips=[&](float k,float t){
  float r=abs(k),m=1.f-k*k;
  float base=-57.3f-.996f*bellcurve(k/.251f)+(-.791f+9.988f*smileMouth-2.532f*still)*k*k+asymLip*k
     +catchLip*(1.f-k*k)+.297f*k+1.363f*compress*(1-k*k)+.41f*smileMouth-.911f*sorrow;
  float tubercle=(t>=0)?.45f*bellcurve(r/.18f)*sinf(pi*t):0.f;
  float pillow=(t<0)?.55f*bellcurve((r-.28f)/.26f)*sinf(pi*(-t)):0.f;
  float height=t>=0?4.83f+1.95f*bellcurve((r-.263f)/.164f):6.82f;
  float y=base+height*m*(1-.225f*compress-.073f*smile)*t+copysignf(.5f*part*m,t);
  if(male)return at(k*corner,y,.34f+m*(1.42f+.61f*(t<0)+1.38f*sinf(pi*abs(t))-1.13f*abs(t)-.62f*compress)+tubercle*.5f);
  return at(k*corner,y,1.14f+m*(1.74f+.88f*(t<0)+2.24f*sinf(pi*abs(t))-.982f*abs(t)-.514f*compress)+tubercle+pillow);
 };
 // Upper lip (tex=-1) and lower lip (tex=-2) shaded per-pixel with micro-creases & moist sheen.
 for(int side:{-1,1})strip(38,10,[&](float u,float v){return lips(2*u-1,v*side);},M(male?(side==1?0x693627:0x8c4b3a):(side==1?0x823b32:0xad5848),MOUTH,side==1?-1:-2),false);
 // Dark oral cavity backing revealed smoothly whenever the lips slightly part during inhale/smile.
 if(part>.08f){
   strip(24,4,[&](float u,float v){
     float k=(u-.5f)*1.72f;
     return mix(lips(k,.04f),lips(k,-.04f),v)+D*(-.00055f);
   },M(0x1f0b0b,MOUTH,-3),false);
 }
 strand(34,[&](float u){float k=2*u-1;return .5f*(lips(k,.008f)+lips(k,-.008f))+D*.00012f;},.00032f,.00028f,M(0x4a201e,LIDS),6);
 if(!male){
    // Soft parted dark hairline sweeping seamlessly behind the headscarf edge (no temple slivers).
    auto foreheadArc=[&](float a,float v){
      float s=sinf(a);
      float partBias=.09f;
      float arch=3.0f*bellcurve((a-partBias)/.17f);
      float y=58.f-28.f*sq(s)+arch+v*32.f;
      float extra=.75f+1.2f*v*(1.f-v)+.25f*sinf(a*19.f);
      return get(a*.96f,y,extra);
    };
    strip(56,10,[&](float u,float v){return foreheadArc((u-.5f)*2.14f,v);},M(0x1b1212,LOCKS),false);
    // Fine hair strands sweeping diagonally outward along the hairline contour (not stiff vertical sticks).
    for(int j=0;j<42;j++){
      float side=(j%2==0?1.f:-1.f);
      float a=side*(.05f+.94f*(j/42.f));
      float sway=sinf(sec*1.8f+j*.61f)*.0008f;
      V root=foreheadArc(a,.32f);
      V mid=foreheadArc(a+side*.09f,.10f)+B(sway*.5f,-.0012f,.0006f);
      V tip=foreheadArc(a+side*.18f,.02f)+B(sway,-.0022f,.0002f);
      M wCol(j%4==0?0x33221c:(j%3==0?0x251916:0x191110),LOCKS);
      strand(5,[&](float t){return bez(root,mid,tip,t);},.00032f,.00007f,wCol,4);
    }
    // Fine rounded gold-wire rims, nose-pad arms, pearl nose pads, hinges & dark acetate ear tips.
    // Also populate analytic specLens[0..1] for transparent Fresnel glass reflections in lens.h.
    M rim(0x6c4130,COPPER), light(0xc9a36f,COPPER), tipMat(0x2d1812,TIMBER), padMat(0xd9cab8,WAX);
    specLensReady=true;
    for(int s:{-1,1}){
      auto lens=[&](float a){
        float co=cosf(a),si=sinf(a);
        float x=32.55f+23.37f*copysignf(powf(abs(co),.82f),co);
        float y=-3.14f+16.43f*copysignf(powf(abs(si),.82f),si)+1.63f*co;
        return loc(s*x,y,101.1f-.163f*x+.037f*y);
      };
      int li=s>0?1:0;
      V lFwd=unit(D+H*(s*.163f)-U*.037f);
      V lRt=unit(H-D*(s*.163f));
      V lUp=unit(cross(lFwd,lRt));
      specLens[li]={loc(s*32.55f,-3.14f,101.1f-.163f*32.55f+.037f*(-3.14f)),lRt,lUp,lFwd,.02337f*scale,.01643f*scale,.095f};
      strand(48,[&](float u){return lens(tau*u);},.00098f,.00098f,rim,7);
      strand(28,[&](float u){return lens(.11f+2.711f*u)+D*.00050f+U*.00032f;},.00052f,.00042f,light,5);
      // Delicate nose-pad arm curving from the inner rim to an oval nose pad on the nasal bridge.
      V padRoot=lens(pi+.28f);
      V padMid=loc(s*11.2f,1.2f,94.2f);
      V padPos=at(s*9.4f,1.6f,.75f);
      strand(8,[&](float u){return bez(padRoot,padMid,padPos,u);},.00042f,.00036f,light,5);
      oval(padPos,{.0014f,.0034f,.0023f},padMat,8,6);
      // Outer endpiece hinge bar, screw dot, metal temple arm & dark tortoiseshell ear tip.
      V hinge=lens(.267f);
      V endOuter=loc(s*60.2f,2.8f,90.5f);
      rod(hinge,endOuter,.00165f,light,7,.00145f);
      oval(hinge,W*.0020f,light,8,6);
      oval(endOuter+U*.0017f,W*.00085f,rim,6,4);
      auto temple=[&](float u){return bez(endOuter,loc(s*67.5f,5.6f,82.f),loc(73.f*s,-.2f,-14.f),u);};
      strand(9,[&](float u){return temple(u*.58f);},.00148f,.00130f,rim,6);
      strand(7,[&](float u){return temple(.55f+u*.45f);},.00155f,.00125f,tipMat,6);
    }
    strand(12,[&](float u){return bez(loc(-9.8f,1.5f,99.f),loc(0,10.67f,107.7f),loc(9.8f,1.5f,99.f),u);},.00126f,.00126f,light,6);
    // Bengali gold nose pin (bezel collar + warm bead + faint highlight glint).
    V studPos=at(-12.64f,-30.35f,2.28f);
    V studN=unit(D-.48f*H+.18f*U);
    V studU=unit(cross(studN,Y)),studV=cross(studN,studU);
    ring(studPos-studN*.0002f,studU,studV,.00145f,.00052f,finegold,14,6);
    oval(studPos+studN*.00035f,{.00112f,.00112f,.00095f},finegold*1.25f,10,7);
    oval(studPos+studN*.00105f+U*.00035f-H*.00025f,W*.00038f,M(V(1.0f,.84f,.58f),EMIT),6,4);
    return;
 }
 #include "groom.h"
}
