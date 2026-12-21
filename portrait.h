#pragma once
// Millimetre profiles. The neutral face is modulated by lid, cheek and mouth action.
void portrait(V h,Basis B,bool male,float scale,float sadness){
 V H=B.H,U=B.U,D=B.F;
 // Acting beats in screen seconds. Her eyes change before the smile leaves.
 float t0=acting(playhead);
 auto beat=[&](float at,float spread){return bellcurve((t0-at)/spread);};
 float holding=S(3.36f,5.48f,t0)*(1-S(11.97f,14.72f,t0));
 float tired=S(14.63f,18.33f,t0);
 float pressure=.55f*beat(4.03,.45)+.28f*beat(10.4,.91)+.73f*beat(16.92,1.43)
              +.47f*beat(22.6,1.27)+.87f*beat(25.73,.84)+.73f*beat(28.92,.517);
 float smile=male?S(3.83f,5.42f,t0)*(.465f+.274f*beat(6.55,.629)+.147f*beat(8.41,.58))*(1-S(8.54,11.21,t0)):
    holding*(.734f+.219f*beat(7.669,.67)+.173f*beat(12.41,.929)-.094f*beat(9.97,.37));
 float still=male?.39f*S(5.77,11.45,t0):sat(.056f+.54f*tired+.22f*sat(sadness)+.154f*pressure);
 float blink=0;
 auto lid=[&](float t,float hold,float speed=1.f){
   float m=(t0-t)*speed,v=S(-.11f,-.012f,m)*(1-S(hold,hold+.154f,m));
   blink=max(blink,v);
 };
 if(male){lid(2.37,.042);lid(6.92,.051,.94);lid(9.84,.022);}
 else{
   for(float a:{2.13f,4.03f,7.32f,10.29f,16.01f,20.27f,23.23f,26.211f,33.173f})lid(a,.025f);
   lid(12.37,.061,.94);lid(25.187,.038,.96);
   lid(28.53,.308,.739);lid(30.16,.13,.778);
 }
 V goal=male?V(2.591f,2.285f,1.625f):V(1.376f,2.531f,carZ+hero+.077f);
 V view=unit(goal-h);
 float eyesAcross=clamp(dot(view,H),-.405f,.405f);
 float eyesDown=clamp(-dot(view,U),-.288f,.288f);
 float release=S(15.f,21.f,t0);
 float gaze=eyesAcross+.016f*sinf(t0*6.51f);
 float down=eyesDown;
 if(!male){
   gaze=mix(gaze,.051f+.081f*beat(25.44,.619)-.072f*beat(27.067,.706),release);
   down=mix(down,-.018f+.44f*S(25.6,26.18,t0)-.306f*S(26.76,27.34,t0)+.159f*beat(29.21,.824)-.214f*S(30.9,31.74,t0),release);
   down+=.113f*beat(7.14,.407)+.041f*beat(13.66,.407);
 }
 if(male){
   // His attention flickers briefly to her raised palm before the nod.
   float dip=beat(6.472,.194);
   gaze-=.080f*dip+.024f*beat(8.7,.27);
   down+=.115f*dip+.057f*beat(6.92,.25)-.018f*beat(9.1,.32);
 }
 float sorrow=male?.21f*beat(5.41,.48)+.288f*S(8.48,10.68,t0):.3f*tired+.37f*beat(24.82,.79)+.371f*beat(27.673,.811)-.092f*beat(30.03,1.53);
 if(!male){
   blink=max(blink,.397f*S(28.42f,28.89f,t0)*(1-S(30.66f,31.64f,t0)));
   down+=.163f*S(28.52f,29.19f,t0)*(1-S(30.68f,31.67f,t0));
 }
 float lowerLid=male?.81f*smile+.17f*still:.89f*smile+.54f*sorrow+.162f*pressure;
 float compress=male?.115f+.327f*beat(9.77,.421):pressure;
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
       x*=1.f+.078f*bellcurve((y+78.f)/19)*S(24,52,r);
       // Zygomatic lift, nasolabial furrow, soft tissue below the chin.
       z+=bellcurve((r-32)/16.3f)*bellcurve((y+26.f-6.f*smile)/16.f)*(1.09f+2.87f*smile);
       z-=smile*bellcurve((r-28.f)/4.46f)*bellcurve((y+47.f)/6.31f)*1.138f;
       z+=1.864f*bellcurve((y+78)/7.38f)*bellcurve(r/16.51f)*compress;
       z+=1.18f*bellcurve((y-9.f)/4.14f)*bellcurve((r-17.f)/9.0f)*sorrow;
       z-=line*1.147f+.84f*socket*bellcurve((y+11.42f)/3.154f);
       z+=1.35f*socket*bellcurve((y+16.7f)/4.041f)+1.72f*bellcurve((r-37.f)/12.f)*bellcurve((y+61.f)/14.2f);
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
 strip(137,118,[&](float u,float v){float s=u*2-1;return get(pi*s*(.327f+.673f*s*s),-111.f+228.97f*v,0);},derm,true);
 for(int j=first;j<(int)b->pt.size();j++){
   auto &v=b->pt[j]; V k=(v.p-h)*(1000.f/scale);
   v.u=dot(k,H); v.v=dot(k,U);
 }
 for(int i:{-1,1}){
  float span=male?29.72f:30.964f;
  float glance=12.38f*gaze;
  float eyebrowInner=still*2.1f+smile*.38f+6.62f*sorrow+.874f*beat(7.77,.67);
  auto eye=[&](float u,float v){
    float rr=powf(max(.0001f,sinf(pi*u)),.817f);
    float aperture=(male?8.25f:9.686f)-1.413f*lowerLid-.569f*still-1.235f*max(0.f,down)-.511f*compress;
    float y=-1.91f+2.58f*u+i*.343f+rr*(-4.07f+1.13f*lowerLid+.16f*blink+v*aperture*(1-blink)-2.66f*down);
    if(male){
      y+=.47f+.78f*rr-.59f*sq(1-u)+.24f*sin(u*tau);
      return at(i*(16.f+span*u),y,.38f+rr*(3.61f-.79f*sq(2*v-1)));
    }
    return at(i*(15.57f+span*u),y,1.36f+2.83f*rr-.27f*sq(2*v-1));
  };
  if(blink<.976f){
   patch(36,17,eye,[&](float u,float v){
     float x=(u-.449f)*span-i*glance, y=((v*(1-blink)-.515f)*9.75f)+8.64f*down;
     float d=sqrtf(x*x+y*y);
     V col=rgb(0xe2c3b2)*(.686f+.31f*sinf(u*pi))*(1-.392f*sq(v));
     if(male){
       col=rgb(0xcdad92)*(.56f+.289f*sinf(u*pi))*(1-.581f*sq(v));
       if(d<6.26f)col=mix(rgb(0x130f10),rgb(0x573122),S(2.74,3.4,d)*S(6.21,4.31,d)*(.95f-.54f*v));
     }else if(d<6.01f)col=rgb(d<2.71f?0x100f0f:(d>5.51f?0x251618:0x522c1d))*(1.054f-.42f*v);
     return M(col,GAZE);
   });
   if(blink<.55f&&down<.33f){
    if(male){
      V g=eye(.391f+i*glance/span,.69f-down*.54f)+D*.00038;
      oval(g,{.00078,.00065,.00088},M(V(.96,.761,.554),EMIT),8,5);
    }else{
    V gl=eye(.368f+i*glance/span,.681f-down*.542f)+D*.00098;
    oval(gl,{.00114,.00112,.00105},M(V(.799,.629,.513),EMIT),7,5);}
   }
  }
  for(int k:{0,1}){
   auto lidBand=[&](float u,float v){
    float w=sin(u*pi);return eye(u,k)+D*(w*(.00021f+.00089f*sinf(v*pi)-.00399f*v*v))+U*((k?1.f:-1.f)*v*w*(k?.0087f:.0054f)+.00021f);
   };
   patch(24,6,lidBand,[&](float u,float v){return M(mix(crease.col,derm.col,.314f+.639f*v),LIDS);});
   strand(20,[&](float u){return lidBand(u,.025f)+D*.0012;},k?.00082f:.00041f,k?(male?.00118f:.00162f):.00053f,k?lash:um,5);
   if(k)strand(18,[&](float u){return lidBand(.041f+.91f*u,.625f)+D*.00161;},.00054,.00041,crease,5);
  }
  if(!male){
    // A thin wet line along the inner lid, with the station glint at its corner.
    auto water=[&](float u){return eye(.096f+.808f*u,.027f)+D*.000943f+U*.00008f;};
    strand(18,water,.000192f,.000257f,M(V(.466,.318,.211)*(.43f+.74f*sorrow),EMIT),4);
    if(blink<.38f && t0>20.5f) oval(water(.31),V(.00075f,.00048f,.00064f),M(V(.491,.481,.467)*(.198f+sorrow),EMIT),6,4);
  }
  auto lineBrow=[&](float u,float v){
    float x=12.2f+u*41.4f;
    float y=15.74f+eyebrowInner*sq(1-u)+5.44f*sin(3.186f*u)-4.63f*u+1.085f*i-.945f*smile+v*(male?6.6f:4.67f)*powf(1.011f-u,.673f);
    if(male)y+=-2.31f-.89f*i-2.28f*sq(1-u)+1.38f*bellcurve((u-.712f)/.24f)+.43f*sin(19*u)+2.01f*v;
    return at(i*x,y,1.34f+.39f*cosf(v*pi));
  };
  patch(26,8,lineBrow,[&](float u,float v){return M(mix(lash.col,derm.col,.09f+.143f*sq(v)+.131f*rnm(int(978*u+34*v))),LIDS);});
  for(int k=0;k<16;k++){
   float v=k/17.f; strand(3,[&](float u){return lineBrow(v+.073f*u,-.15f+.84f*u)+D*.00051;},.00048,.00019,lash,4);
  }
  if(male){
   for(int k=0;k<46;k++){
     float a=.875f*rnm(23829+k*155),b=.33f*rnm(k+378);
     strand(4,[&](float v){return lineBrow(a+v*(.057f+.054f*a),b-.28f+v*(1.31f-.58f*a)+.17f*sin(v*pi))+D*.00112;},.00037,.000064,hair,4);
   }
   strand(23,[&](float v){return eye(.138f+.758f*v,.055f)+D*.00045f;},.00013f,.00016f,M(V(.342,.187,.119),EMIT),4);
  }
  auto nostril=[&](float u,float v){return at(i*(7.47f+3.82f*cosf(tau*u)*v),-35.337f+1.36f*sinf(tau*u)*v+1.124f*cosf(tau*u)*v,1.537f);};
  strip(17,4,nostril,M(0x371817,LIDS),true);
  if(male){
    auto ear=[&](float u,float v){
       float a=u*tau,co=cosf(a),si=sinf(a);
       float y=v*(co*31.f+1.53f*si),z=v*(si*(17.1f+co*2.8f)-5.3f*co);
       float rim=5.6f*bellcurve((v-.809f)/.162f);
       float lobule=3.5f*bellcurve((y+22.f)/7.f);
       float width=73.7f-1.63f*si*v+rim+lobule+v*1.37f-7.6f*S(.86f,1.f,v);
       return loc(i*width,y-8.f,z-2.f);
    };
    patch(42,23,ear,[&](float u,float v){return M(mix(rgb(0x693125),rgb(0xbc7151),S(.14f,.76f,v)),FINGERS);},true);
    strand(27,[&](float u){return ear(.02f+.801f*u,.535f)+H*(.00341f*i);},.00148,.00122,M(0xab5d42,FINGERS),7);
    strand(14,[&](float u){return ear(.93f+.046f*u,.493f+.216f*u)+H*(.0029f*i);},.00128,.00084,M(0xb77758,FINGERS),5);
    oval(loc(75.6f*i,-12,10),{.005,.0064,.005},M(0xa8694a,FINGERS),11,7);
   }
 }
 // Cupid's bow, two distinct lip volumes and a small parting during the inhale.
 float corner=(male?23.1f:22.47f)+3.29f*smile-.914f*compress;
 float part=male?.97f*smile+.67f*beat(8.31,.622):.42f*smile+1.38f*beat(27.313,.512)+1.1f*beat(28.335,.435);
 float catchLip=male?.54f*beat(9.87,.52):.607f*beat(27.72,.331)*sinf(37.8f*t0)+.443f*beat(25.33,.594)*sin(24.83f*t0);
 auto lips=[&](float k,float t){
  float r=abs(k),m=1.f-k*k;
  float base=-57.3f-.996f*bellcurve(k/.251f)+(-.791f+9.988f*smile-2.532f*still)*k*k+.834f*smile*k
     +catchLip*(1.f-k*k)+.297f*k+1.363f*compress*(1-k*k)+.41f*smile-.911f*sorrow;
  float height=t>=0?4.83f+1.832f*bellcurve((r-.263f)/.164f):6.74f;
  float y=base+height*m*(1-.225f*compress-.073f*smile)*t+copysignf(.5f*part*m,t);
  if(male)return at(k*corner,y,.34f+m*(1.42f+.61f*(t<0)+1.38f*sinf(pi*abs(t))-1.13f*abs(t)-.62f*compress));
  return at(k*corner,y,1.125f+m*(1.68f+.84f*(t<0)+2.17f*sinf(pi*abs(t))-.982f*abs(t)-.514f*compress));
 };
 for(int side:{-1,1})patch(32,7,[&](float u,float v){return lips(2*u-1,v*side);},[&](float u,float v){
   return M(male?(side==1?0x673526:0x8a4939):(side==1?0x7d3930:0xa85445),MOUTH)*(.856f+.166f*v);
 });
 strand(31,[&](float u){float k=2*u-1;return .5f*(lips(k,.008)+lips(k,-.008))+D*.0006;},.00092,.00088,M(0x421d1d,LIDS),6);
 if(!male){
    // Fine, slightly rounded wire rims and the curved temples disappearing behind the scarf.
    M rim(0x6c4130,COPPER), light(0xb99466,COPPER);
    for(int s:{-1,1}){
      auto lens=[&](float a){
        float co=cosf(a),si=sinf(a);
        float x=32.55f+23.37f*copysignf(powf(abs(co),.82f),co);
        float y=-3.14f+16.43f*copysignf(powf(abs(si),.82f),si)+1.63f*co;
        return loc(s*x,y,101.1f-.163f*x+.037f*y);
      };
      strand(38,[&](float u){return lens(tau*u);},.00104f,.00104f,rim,6);
      strand(22,[&](float u){return lens(.11f+2.711f*u)+D*.00055f+U*.00033f;},.00058f,.00047f,light,5);
      V hinge=lens(.267f);
      oval(hinge,W*.0023f,light,7,5);
      strand(12,[&](float u){return bez(hinge,loc(s*67,6,84),loc(73*s,0,-14),u);},.00186f,.00139f,rim,6);
      for(int i=0;i<2;i++)strand(18,[&](float u){return at(s*(17.8f+26.9f*u),-7.12f-4.87f*i-6.37f*sinf(u*pi)+.677f*cosf(u*tau),.52f);},.000283f,.000195f,M(0x874f38,LIDS),4);
    }
    strand(10,[&](float u){return bez(loc(-9.8f,1.5f,99.f),loc(0,10.67f,107.7f),loc(9.8f,1.5f,99.f),u);},.00136,.00136,light,6);
    oval(at(-12.64,-30.35,2.44),{.00168,.00167,.00149},finegold,8,6);return;
 }
 #include "groom.h"
}
