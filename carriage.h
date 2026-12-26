#pragma once
// Units in metres. Each aperture is cut through the coach skin so that the light, chairs
// and passenger behind the rubber and aluminium reveals have their own parallax.
constexpr float pitchBR=1.590f,winY=2.492f,bodyX=1.371f;
const M livery(0x105e39,ENAMEL),flash(0xb93122,ENAMEL),lining(0xe6ddc7,ENAMEL),alloy(0xc6c0aa,BRUSH),soot(0x141513,IRON),strap(0x5d554e,BRUSH);
struct Extrusion{float x,w,h,r;};
void trimBR(int dir,float z,float y,Extrusion old,Extrusion next,M mat,int steps){
 auto F=[&](Extrusion a,int b,float t){
   float u=(b+t)*pi*.5f;
   float dx=(b==0||b==3)?1:-1,dy=(b<2)?1:-1;
   return V(dir*a.x,y+dy*(a.h-a.r)+a.r*sinf(u),z+dx*(a.w-a.r)+a.r*cosf(u));
 };
 for(int k=0;k<4;k++){
   V a=F(old,k,0),b=F(next,k,0);
   for(int j=1;j<=steps+1;j++){
    int ix=j<=steps?k:(k+1)%4;
    float u=j<=steps?j/float(steps):0;
    V c=F(old,ix,u),d=F(next,ix,u);
    if(j>steps||old.r>.0005f||next.r>.0005f)quad(a,b,d,c,mat);
    a=c;b=d;
   }
 }
}
void paintedPanel(int side,float z,float c,float u,float y,float w,float h,M mat){
 panel({side*u,y,z+c},-Z*(side*w),Y*h,mat);
}
namespace cabCast {
// Four Souls hero-grade static passenger (ONLY n==coaches-2 && j==1 && a==1).
// Uses CABIN exclusively so shading respects compartment q/qTint with zero hero leaks or playhead.
struct Frame {
 V o,r,u,f;
 static Frame make(V origin,int a,float yaw,float pitch=0.f,float roll=0.f){
  V f0=unit(V(a*cosf(yaw),0.f,sinf(yaw)));
  V r0=unit(cross(f0,Y));
  V f=unit(f0*cosf(pitch)+Y*sinf(pitch));
  V u0=unit(cross(r0,f));
  V r=unit(r0*cosf(roll)+u0*sinf(roll));
  V u=unit(cross(r,f));
  return {origin,r,u,f};
 }
 V p(float lx,float ly,float lz)const{return o+r*lx+u*ly+f*lz;}
};
struct Pal {
 V qTint;float q;
 M col(int hex,float ao=1.f,float rBoost=1.f,float bMul=1.f)const{
  V c=rgb(hex);
  c=V(c.x*rBoost,c.y,c.z*bMul);
  return M(c*qTint*(q*max(.18f,ao)),CABIN);
 }
 M mixCol(int h0,int h1,float t,float ao=1.f,float rBoost=1.f)const{
  V c=mix(rgb(h0),rgb(h1),sat(t));
  c.x*=rBoost;
  return M(c*qTint*(q*max(.18f,ao)),CABIN);
 }
};
inline float gauss(float x,float s){float t=x/max(s,1e-4f);return expf(-.5f*t*t);}
inline float pinch(float x,float w,float ridge,float env,float sharp){
 if(fabsf(x)>=w)return 0.f;
 float u=x/w,v=fabsf(u),a=1.f-u*u,b=1.f-v;
 return ridge*env*mix(a*a*(1.f-7.f*u*u),b*b*(1.f-4.f*v),sharp);
}
// Single-phase C1 drapery pleat formula (sculpt/lib/20_wrinkle.glsl). Returns [0..1].
inline float pleat(float psi,float a,float sharp){
 float u=fract(psi+.5f)-.5f,v=fabsf(u);
 float p=(v>=a)?(.5f+.5f*cosf(pi*(v-a)/max(.5f-a,1e-4f)))
               :(1.f-.5f*(a*a/max((.5f-a)*(.5f-a),1e-4f))*(1.f-cosf(pi*(a-v)/max(a,1e-4f))));
 float om=1.f-p;
 return sat(p+(2.f*sharp)*p*om*om);
}
// Ribbed knit wale profile (textiles/lib/13_corduroy.glsl). Returns [0..1].
inline float knitRib(float u,float ribs){
 float qu=fract(u*ribs+.5f)-.5f;
 float sd=max(-1.f,min(1.f,qu/.42f));
 return sqrtf(max(0.f,1.f-sd*sd));
}
inline V bez3(V p0,V p1,V p2,float t){float s=1.f-t;return p0*(s*s)+p1*(2.f*s*t)+p2*(t*t);}
inline V clampCoachX(V p,int a){
 float ax=a*p.x;
 if(ax>1.178f)p.x=a*1.178f;
 else if(ax<0.52f)p.x=a*0.52f;
 return p;
}
inline void cRod(V p0,V p1,float r0,M m,int sides,float r1,bool caps,int sideA){
 rod(clampCoachX(p0,sideA),clampCoachX(p1,sideA),r0,m,sides,r1,caps);
}
template<class PFn,class MFn>
void grid(int nu,int nv,bool closedU,int sideA,PFn&& P,MFn&& MF,bool flipW=false){
 int stride=nu+(closedU?0:1);
 uint base=b->pt.size();
 vector<V> pts(stride*(nv+1)),nrm(stride*(nv+1),O);
 for(int iv=0;iv<=nv;iv++){
  float v=iv/float(nv);
  for(int iu=0;iu<stride;iu++)pts[iv*stride+iu]=clampCoachX(P(iu/float(nu),v),sideA);
 }
 auto idx=[&](int iu,int iv){
  if(closedU)iu=(iu%nu+nu)%nu;
  else iu=max(0,min(stride-1,iu));
  iv=max(0,min(nv,iv));
  return iv*stride+iu;
 };
 for(int iv=0;iv<=nv;iv++)for(int iu=0;iu<stride;iu++){
  V du=pts[idx(iu+1,iv)]-pts[idx(iu-1,iv)];
  V dv=pts[idx(iu,iv+1)]-pts[idx(iu,iv-1)];
  V nn=flipW?cross(du,dv):cross(dv,du);
  if(dot(nn,nn)<1e-18f)nn=Y;
  nrm[iv*stride+iu]=unit(nn);
 }
 for(int i=0;i<(int)pts.size();i++)b->point({pts[i],nrm[i]});
 for(int iv=0;iv<nv;iv++)for(int iu=0;iu<nu;iu++){
  int i00=base+iv*stride+iu;
  int i10=base+iv*stride+((iu+1)%stride);
  int i01=base+(iv+1)*stride+iu;
  int i11=base+(iv+1)*stride+((iu+1)%stride);
  M m=MF((iu+.5f)/nu,(iv+.5f)/nv);
  if(flipW){b->tri(i00,i11,i01,m);b->tri(i00,i10,i11,m);}
  else{b->tri(i00,i01,i11,m);b->tri(i00,i11,i10,m);}
 }
}
template<class SpineFn,class RadFn,class MFn>
void tube(int nSeg,int nSide,int sideA,SpineFn&& Sfn,RadFn&& Rfn,MFn&& MF,V upHint=Y){
 auto P=[&](float u,float v){
  V c=Sfn(v);
  V d=unit(Sfn(min(1.f,v+.02f))-Sfn(max(0.f,v-.02f)));
  V ref=fabsf(dot(d,upHint))>.92f?Z:upHint;
  V r1=unit(cross(d,ref)),r2=cross(r1,d);
  float ang=u*tau;
  V rad=Rfn(ang,v);
  return c+r1*(cosf(ang)*rad.x)+r2*(sinf(ang)*rad.y);
 };
 grid(nSide,nSeg,true,sideA,P,MF);
}
// High-resolution hero-grade South Asian middle-aged/older man's head (52x36 loft),
// multi-layer solid ears, curved eyelids/lashes, stratified brows, groom.h-style
// layered swept hair ribbons & clustered directional beard/mustache tufts.
void sculptLoneHead(const Frame&fr,int sideA,float sc,const Pal&pal){
 const float m=.001f*sc;
 const int skinHex=0x7b5137,hairBase=0x17100e,hairWarm=0x2c1e17,hairSalt=0x5f5850;
 auto yToV=[](float yy){
  if(yy<-76.f)return sat((yy+140.f)/64.f*.24f);
  return sat((yy+76.f)/168.f*.68f+.24f);
 };
 auto headPt=[&](float u,float v,float lift=0.f){
  float ang=(u-.5f)*tau,ca=cosf(ang),sa=sinf(ang),aa=fabsf(ang);
  float front=sat(ca);
  float y;
  if(v<.24f)y=mix(-140.f,-76.f,v/.24f);
  else if(v<.92f)y=mix(-76.f,92.f,(v-.24f)/.68f);
  else y=mix(92.f,98.f,(v-.92f)/.08f);
  float neckMask=1.f-S(.16f,.30f,v);
  float flare=S(.14f,0.f,v);
  float dome=sqrtf(max(1e-4f,1.f-sq(clamp((y-10.f)/90.f,-1.f,1.f))));
  float rx=mix(74.f*dome,46.f+12.f*flare,neckMask);
  float rzF=mix(86.f*dome,46.f+10.f*flare,neckMask);
  float rzB=mix(96.f*dome,49.f+14.f*flare,neckMask);
  // Strong tapered mandibular jaw + gonial angle.
  float jawEnv=S(-88.f,-58.f,y)*(1.f-S(-14.f,18.f,y));
  rx+=jawEnv*7.2f*gauss(aa-1.08f,.42f);
  float chin=gauss(y+72.f,12.5f)*gauss(ang,.38f)*9.2f;
  float underChin=-11.2f*gauss(y+89.f,10.5f)*gauss(ang,.62f);
  // Malar cheekbones + subtle mature hollowing beneath.
  float cheek=gauss(y+3.f,13.5f)*gauss(aa-.63f,.27f)*6.6f;
  float hollow=-2.8f*gauss(y+31.f,14.f)*gauss(aa-.76f,.24f);
  // Forehead slope + subtle horizontal worry creases + supraorbital brow ridge.
  float forehead=4.2f*gauss(y-57.f,19.f)*gauss(ang,.78f);
  float fCrease=(pinch(y-52.f,3.6f,-.75f,gauss(ang,.52f),.55f)
                +pinch(y-63.f,3.2f,-.55f,gauss(ang,.44f),.55f));
  float brow=7.2f*gauss(y-34.f,7.8f)*gauss(aa-.34f,.29f);
  brow-=2.3f*gauss(y-32.f,6.2f)*gauss(ang,.14f);
  // Deep recessed orbital sockets + sculpted upper/lower eyelids.
  float orb=-11.4f*gauss(y-16.f,10.f)*gauss(aa-.36f,.18f);
  float upLid=5.0f*gauss(y-17.2f,3.8f)*gauss(aa-.36f,.12f);
  float loLid=3.0f*gauss(y-10.2f,2.9f)*gauss(aa-.36f,.11f);
  float lidCrease=pinch(y-13.8f,2.4f,-1.8f,gauss(aa-.36f,.12f),.7f);
  // Aquiline South Asian nose bridge, tip, soft alae & recessed nostril hollows.
  float nEnv=S(35.f,20.f,y)*S(-26.f,-12.f,y);
  float nBridge=(16.5f+6.5f*gauss(y-1.f,8.5f))*nEnv*gauss(ang,.11f);
  float nTip=13.5f*gauss(y+12.5f,6.8f)*gauss(ang,.105f);
  float alar=5.8f*gauss(y+16.5f,5.2f)*gauss(aa-.152f,.064f);
  float nostrilPit=-3.2f*gauss(y+21.5f,3.0f)*gauss(aa-.118f,.045f);
  float subNose=-4.5f*gauss(y+24.5f,4.2f)*gauss(ang,.22f);
  // Philtrum, nasolabial folds, sculpted upper/lower lips & mentolabial dip.
  float phil=pinch(ang,.065f,-1.6f,gauss(y+31.f,6.5f),.6f);
  float nlbL=pinch(aa-(.17f+.22f*sat((-14.f-y)/36.f)),.072f,-1.95f,
                   S(-56.f,-40.f,y)*S(-8.f,-22.f,y),.62f);
  float lipEnv=gauss(ang,.22f);
  float upLip=6.0f*gauss(y+39.f,4.4f)*lipEnv*(1.f-.18f*gauss(ang,.038f));
  float loLip=6.6f*gauss(y+50.f,4.8f)*lipEnv;
  float mouthCut=pinch(y+44.5f,4.0f,-3.0f,gauss(ang,.22f),.68f);
  float occ=8.5f*gauss(y-18.f,28.f)*sat(-ca);
  float scm=3.6f*neckMask*gauss(aa-(.58f+.20f*(1.f-v/.24f)),.20f);
  float rz=(ca>=0.f)?rzF:rzB;
  float faceRad=chin+underChin+cheek+hollow+forehead+fCrease+brow+orb+upLid+loLid+lidCrease
               +nBridge+nTip+alar+nostrilPit+subNose+phil+nlbL+upLip+loLip+mouthCut;
  float topTaper=(v>.90f)?sqrtf(max(1e-4f,1.f-sq((v-.90f)/.10f))):1.f;
  float lx=(rx*sa+scm*sa)*topTaper;
  float lz=(rz*ca+(front>0.f?faceRad*(.35f+.65f*front):0.f)-occ*sat(-ca))*topTaper;
  V lp(lx,y,lz);
  if(lift!=0.f){
   V rel(lx,y-10.f,lz);
   float rl=sqrtf(max(1e-4f,dot(rel,rel)));
   lp=lp+(rel*(lift/rl));
  }
  return fr.p(lp.x*m,lp.y*m,lp.z*m);
 };
 // Continuous 52x36 sculpted head/face/neck with rich micro-AO, subsurface warmth & soft stubble shadow.
 grid(52,36,true,sideA,[&](float u,float v){return headPt(u,v);},[&](float u,float v){
  float ang=(u-.5f)*tau,aa=fabsf(ang);
  float y=(v<.24f)?mix(-140.f,-76.f,v/.24f):mix(-76.f,92.f,min(1.f,(v-.24f)/.68f));
  float ao=1.f,rBoost=1.f;
  ao-=0.34f*gauss(y-16.f,9.5f)*gauss(aa-.36f,.17f);       // orbital socket AO
  ao-=0.16f*gauss(y-29.f,5.f)*gauss(aa-.34f,.24f);        // under-brow shadow
  ao-=0.28f*gauss(y-13.8f,2.0f)*gauss(aa-.36f,.12f);      // lash crease
  ao-=0.26f*gauss(y+21.5f,3.0f)*gauss(aa-.118f,.055f);    // soft recessed nostril pits
  ao-=0.18f*gauss(y+24.5f,4.0f)*gauss(ang,.18f);          // subnasal shadow
  ao-=0.30f*gauss(y+44.5f,2.0f)*gauss(ang,.21f);          // mouth parting line
  ao-=0.26f*gauss(y+89.f,11.f)*gauss(ang,.66f);           // under-chin / throat
  ao-=0.18f*S(.16f,0.f,v);                                // collar neck AO
  ao-=0.14f*gauss(aa-(.17f+.22f*sat((-14.f-y)/36.f)),.045f)*S(-52.f,-36.f,y)*S(-10.f,-22.f,y);
  ao-=0.08f*(gauss(y-52.f,2.0f)+gauss(y-63.f,1.8f))*gauss(ang,.46f);
  // Subtle warm subsurface blush on cheekbones, nose tip, brow, chin.
  rBoost+=.12f*gauss(y-3.f,13.f)*gauss(aa-.60f,.26f);
  rBoost+=.15f*gauss(y+12.f,7.f)*gauss(ang,.13f);
  rBoost+=.06f*gauss(y-35.f,7.f)*gauss(aa-.30f,.26f);
  // Dark lash crease strip.
  float lash=gauss(y-13.8f,1.4f)*gauss(aa-.36f,.115f);
  if(lash>.52f)return pal.col(0x160f0d,.68f);
  // Sculpted warm rose-brown upper & lower lips.
  float lipM=gauss(y+44.5f,5.6f)*gauss(ang,.19f);
  if(lipM>.34f)return pal.mixCol(skinHex,0x522923,lipM*.74f,ao,1.08f);
  // Soft skin stubble AO strictly along lower jaw/chin below mouth corners (clean cheeks!).
  float beardZone=S(-92.f,-78.f,y)*S(-34.f,-54.f,y)*S(1.14f,.86f,aa);
  float cheekFade=1.f-S(-56.f,-36.f,y)*S(.20f,.72f,1.f-aa);
  float stubble=beardZone*cheekFade*(1.f-.92f*gauss(y+44.f,11.f)*gauss(ang,.28f));
  if(stubble>.14f)return pal.mixCol(skinHex,0x2a1d17,stubble*.34f,max(.60f,ao),1.f);
  return pal.col(skinHex,max(.56f,ao),rBoost);
 });
 // Multi-layer solid sculpted ears (outer helix rim, antihelix ridge, recessed concha, tragus, earlobe).
 for(float es:{-1.f,1.f}){
  grid(14,9,false,sideA,[&](float u,float v){
   float t=u*pi,s=sinf(t),c=cosf(t);
   float ey=mix(-21.f,27.f,c*.5f+.5f);
   float ez=-9.f-15.5f*s*v;
   float helix=4.2f*S(.66f,.96f,v)*s;
   float anti=2.0f*gauss(v-.56f,.11f)*s;
   float concha=-5.2f*gauss(v-.32f,.18f)*s;
   float lobe=2.8f*S(.25f,0.f,u)*v;
   float backClosed=S(1.f,.82f,v);
   float ex=es*(68.5f+(10.5f+helix+anti+concha+lobe)*s*powf(max(0.f,v),.65f)*backClosed);
   return fr.p(ex*m,ey*m,ez*m);
  },[&](float u,float v){
   float ao=.96f-.44f*gauss(v-.32f,.18f)*sinf(u*pi)+.08f*S(.70f,.95f,v);
   return pal.col(skinHex,max(.50f,ao),1.10f);
  },es<0.f);
  // Solid fleshy back wall closing pinna flush onto skull + tragus bump.
  oval(clampCoachX(fr.p(es*70.f*m,-16.f*m,-8.f*m),sideA),
       V(5.5f*m,7.5f*m,6.5f*m),pal.col(skinHex,.86f,1.12f),7,4);
  oval(clampCoachX(fr.p(es*71.f*m,-2.f*m,-2.f*m),sideA),
       V(4.2f*m,4.8f*m,4.0f*m),pal.col(skinHex,.92f,1.08f),6,4);
 }
 // Subtle curled upper eyelashes along downcast lid margin.
 for(float bs:{-1.f,1.f}){
  for(int i=0;i<14;i++){
   float t=i/13.f;
   float ang=bs*mix(.24f,.48f,t);
   float y0=13.8f+1.6f*sinf(t*pi);
   V p0=headPt(ang/tau+.5f,yToV(y0),.8f);
   V p1=headPt((ang+bs*.018f)/tau+.5f,yToV(y0-1.5f),1.8f);
   cRod(p0,p1,.00048f*sc,pal.col(hairBase,.72f),4,.00012f*sc,false,sideA);
  }
  // Stratified arched eyebrow hairs (18 fine directional hairs per brow).
  for(int i=0;i<18;i++){
   float t=i/17.f,rn=rnm(uint(901+i*37+(bs>0?11:53)));
   float ang=bs*mix(.15f,.59f,t);
   float ey=29.5f+5.2f*sinf(t*pi*.82f)-2.6f*t*t+(rn-.5f)*1.8f;
   V p0=headPt(ang/tau+.5f,yToV(ey),1.0f);
   V p1=headPt((ang+bs*.052f)/tau+.5f,yToV(ey+(t<.45f?1.8f:-1.4f)),1.5f);
   cRod(p0,p1,.00075f*sc,pal.mixCol(hairBase,hairSalt,rn>.88f?.28f:0.f,.76f),4,.00018f*sc,false,sideA);
  }
 }
 // Refined directional mustache (48 delicate strands hugging upper lip border).
 for(int s:{-1,1}){
  for(int i=0;i<24;i++){
   float t=i/23.f,rn=rnm(uint(1207+i*59+(s>0?7:31)));
   float a0=s*mix(.01f,.26f,t);
   float y0=-31.5f-3.6f*t*t-rn*2.8f;
   float lenA=s*(.038f+.020f*t);
   float drop=-2.4f-3.4f*t*t-rn*1.2f;
   V p0=headPt(a0/tau+.5f,yToV(y0),.8f);
   V p1=headPt((a0+lenA)/tau+.5f,yToV(y0+drop),2.2f+rn*.5f);
   M mc=pal.mixCol(hairBase,hairSalt,rn>.88f?.30f:0.f,.76f+.14f*rn);
   cRod(p0,p1,.00078f*sc,mc,4,.00016f*sc,false,sideA);
  }
 }
 // Delicate short stubble/beard strictly along lower jawline & chin (<= +1.8mm lift, clean cheeks!).
 for(int j=0;j<380;j++){
  float u=rnm(uint(2100+j*73)),v=rnm(uint(4300+j*97)),rn=rnm(uint(6700+j*131));
  float ang=(u-.5f)*2.16f,aa=fabsf(ang);
  float yTop=mix(-58.f,-38.f,S(.22f,.95f,aa));
  float yBot=-90.f-2.2f*gauss(ang,.38f)+12.f*sq(aa/1.08f);
  float y=mix(yBot,yTop,v);
  if(gauss(y+44.5f,9.5f)*gauss(ang,.25f)>.35f)continue;
  float sDir=(ang>=0.f?1.f:-1.f);
  float aTip=ang+sDir*(.012f+.018f*(aa/1.08f))+(rn-.5f)*.012f;
  float lenMm=2.6f+1.6f*(1.f-.35f*v);
  V p0=headPt(ang/tau+.5f,yToV(y),.4f);
  V p1=headPt(aTip/tau+.5f,yToV(y-lenMm),1.6f+rn*.4f);
  M bc=pal.mixCol(rn>.55f?hairWarm:hairBase,hairSalt,rn>.88f?.32f:0.f,.74f+.20f*v);
  cRod(p0,p1,.00072f*sc,bc,4,.00014f*sc,false,sideA);
 }
 // Fitted textured scalp dome (+9.5mm radial offset — zero bald poke-through!).
 auto hairFloor=[](float aa){return mix(56.f,-20.f,S(.75f,1.65f,aa));};
 grid(36,16,true,sideA,[&](float u,float v){
  float ang=(u-.5f)*tau,aa=fabsf(ang);
  float yStart=mix(54.f,-38.f,S(.64f,1.90f,aa));
  yStart-=11.f*gauss(aa-1.15f,.22f); // sideburns
  float y=mix(yStart,98.f,v);
  float vol=9.5f+4.0f*sinf(v*pi)*(.65f+.35f*sat(cosf(ang*.5f)));
  vol+=1.2f*sinf(ang*14.f-v*4.f)*S(0.f,.5f,v);
  return headPt(u,yToV(y),vol);
 },[&](float u,float v){
  float ao=.70f+.24f*S(.05f,.75f,v)+.06f*sinf(u*tau*11.f);
  return pal.col(hairBase,ao,1.06f);
 });
 // groom.h-style layered hair clumps strictly ABOVE hairline & temples (zero strands crossing face!).
 for(int k=0;k<52;k++){
  float fk=k/51.f,rn=rnm(uint(8100+k*61)),rn2=rnm(uint(9200+k*89));
  float a0=mix(-2.4f,2.4f,fk);
  float a1=a0+(a0<0.f?-.28f:.36f)+.10f*(rn2-.5f);
  float a2=a0+(a0<0.f?-.54f:.66f)+.14f*(rn2-.5f);
  float y0=mix(max(62.f,hairFloor(fabsf(a0))+8.f),96.f,rn);
  float y1=max(hairFloor(fabsf(a1))+6.f,min(97.f,y0+6.f-10.f*rn2));
  float y2=max(hairFloor(fabsf(a2))+2.f,y0-14.f-8.f*rn);
  V p0=headPt(fract(a0/tau+.5f),yToV(y0),9.8f+1.2f*rn);
  V p1=headPt(fract(a1/tau+.5f),yToV(y1),12.8f+2.2f*rn2);
  V p2=headPt(fract(a2/tau+.5f),yToV(y2),10.2f+1.2f*rn);
  M hc=pal.mixCol(k%3==0?hairWarm:hairBase,hairSalt,rn>.88f?.28f:0.f,.76f+.22f*sinf(fk*pi));
  int seg=5;
  V prev=p0;
  for(int i=1;i<=seg;i++){
   float t=i/float(seg);
   V q=bez3(p0,p1,p2,t);
   float r0=(.0044f-.0026f*((i-1)/float(seg)))*sc;
   float r1=(.0044f-.0032f*t)*sc;
   cRod(prev,q,r0,hc,4,max(.0005f*sc,r1),false,sideA);
   prev=q;
  }
 }
 // Soft wispy temple, sideburn & nape strays (strictly |ang| >= 1.05 rad, clear of eyes & cheeks!).
 for(int i=0;i<36;i++){
  float rn=rnm(uint(10500+i*47)),rn2=rnm(uint(11600+i*83));
  float sgn=(i%2==0)?1.f:-1.f;
  float ang=sgn*(1.05f+rn*1.85f);
  float y0=mix(26.f,-26.f,S(1.05f,2.2f,fabsf(ang)))+rn2*8.f;
  V p0=headPt(fract(ang/tau+.5f),yToV(y0),9.8f);
  V p1=headPt(fract((ang+sgn*.08f)/tau+.5f),yToV(y0-10.f-6.f*rn),10.8f);
  cRod(p0,p1,.0010f*sc,pal.mixCol(hairBase,hairWarm,rn2*.4f,.80f),4,.00018f*sc,false,sideA);
 }
}
// Tailored layered winter garments: kurta torso grounded below window sill (-530mm),
// turned-down shirt collar, 2-coil ribbed knit wool muffler with fringed chest end,
// and deeply folded asymmetric slate-indigo wool shawl (chador) with woven border & knotted tassels.
void sculptLoneGarments(const Frame&fr,int sideA,float sc,const Pal&pal){
 const int coatHex=0x262930,collarHex=0x383a3f,shawlHex=0x293951,mufHex=0x52242a,trimHex=0x957342;
 // Base kurta/trouser torso extending cleanly below window sill (-530mm).
 grid(32,18,true,sideA,[&](float u,float v){
  float ang=(u-.5f)*tau,ca=cosf(ang),sa=sinf(ang);
  float y=mix(-.530f,-.008f,v);
  float sh=sinf(sat((v-.10f)/.82f)*pi*.84f);
  float rx=(.108f+.038f*sh)*sc;
  float rz=(.076f+.020f*sh)*(1.f-.30f*S(.76f,1.f,v))*sc;
  if(v>.84f){float t=S(.84f,1.f,v);rx=mix(rx,.056f*sc,t);rz=mix(rz,.054f*sc,t);}
  float fold=pleat(u*4.f-v*.9f,.10f,.24f)*.0038f*S(.85f,.15f,v);
  return fr.p((rx+fold)*sa,y*sc,(rz+fold)*ca);
 },[&](float u,float v){
  float fold=pleat(u*4.f-v*.9f,.10f,.24f);
  return pal.col(coatHex,.80f+.20f*fold-.12f*S(.2f,0.f,v));
 });
 // Turned-down soft shirt collar framing neck with clean V-opening.
 grid(28,5,true,sideA,[&](float u,float v){
  float ang=(u-.5f)*tau,ca=cosf(ang),sa=sinf(ang);
  float notch=S(.14f,.40f,fabsf(ang));
  float y=mix(-.038f,-.002f,v)-.018f*(1.f-notch)*v;
  float r=.056f+.015f*v+.006f*notch;
  return fr.p(r*sa*sc,y*sc,(r+.005f)*ca*sc);
 },[&](float u,float v){
  return pal.mixCol(collarHex,0x19181a,.18f,.74f+.26f*v);
 });
 // Asymmetric folded wool shawl (chador, 56x26) hugging sloped shoulders with multi-scale C1 pleats.
 auto shawlPt=[&](float u,float v){
  float ang=(u-.5f)*tau,ca=cosf(ang),sa=sinf(ang);
  float yLow=-.245f-.026f*sinf(ang+1.2f)-.014f*cosf(ang*2.f);
  float y=mix(yLow,-.010f,v);
  // Smooth organic trapezius-to-deltoid slope (zero rubber-balloon corners!).
  float shCurve=powf(max(0.f,sinf(sat((v+.10f)/1.02f)*pi*.86f)),.78f);
  float rx=(.142f+.036f*shCurve)*sc;
  float rz=(.102f+.022f*shCurve)*(1.f-.28f*S(.74f,1.f,v))*sc;
  if(v>.78f){float t=S(.78f,1.f,v);rx=mix(rx,.068f*sc,t);rz=mix(rz,.066f*sc,t);}
  float p1=pleat(u*4.5f+v*1.15f+.7f,.14f,.42f);
  float p2=pleat(u*8.5f-v*1.9f+1.4f,.10f,.28f);
  float pl=.70f*p1+.30f*p2;
  float bulk=(.008f+.018f*pl*(1.f-.24f*v))*sc;
  return fr.p((rx+bulk)*sa,y*sc,(rz+bulk)*ca);
 };
 grid(56,26,true,sideA,shawlPt,[&](float u,float v){
  float p1=pleat(u*4.5f+v*1.15f+.7f,.14f,.42f);
  float p2=pleat(u*8.5f-v*1.9f+1.4f,.10f,.28f);
  float ao=.66f+.38f*(.70f*p1+.30f*p2);
  // Woven geometric antique-gold border band lifted cleanly above satchel & hands.
  if(v>.19f&&v<.26f){
   float pat=fabsf(sinf(u*tau*14.f))*fabsf(cosf((v-.225f)*90.f));
   return pal.mixCol(shawlHex,trimHex,.42f+.38f*pat,ao);
  }
  if((v>.165f&&v<.177f)||(v>.272f&&v<.284f))return pal.mixCol(shawlHex,trimHex,.55f,ao);
  return pal.col(shawlHex,ao);
 });
 // 14 individually hanging knotted wool tassels along the front lower shawl hem.
 for(int i=0;i<14;i++){
  float u=mix(.26f,.74f,i/13.f);
  V top=shawlPt(u,.01f);
  V bot=top-fr.u*(.024f*sc)+fr.f*(.004f*sinf(i*1.9f)*sc);
  cRod(top,top-fr.u*(.005f*sc),.0034f*sc,pal.col(trimHex,.86f),5,.0034f*sc,true,sideA);
  cRod(top-fr.u*(.004f*sc),bot,.0028f*sc,pal.mixCol(shawlHex,trimHex,.35f,.80f),4,.0012f*sc,true,sideA);
 }
 // Two snug overlapping coils of ribbed-knit maroon muffler around throat + fringed chest tail.
 for(int coil=0;coil<2;coil++){
  float y0=(coil==0)?-.042f:-.014f,y1=(coil==0)?-.002f:.024f;
  float rOff=(coil==0)?.008f:.003f;
  grid(40,8,true,sideA,[&](float u,float v){
   float ang=(u-.5f)*tau,ca=cosf(ang),sa=sinf(ang);
   float rib=knitRib(u+coil*.02f,22.f);
   float y=mix(y0,y1,v)+.004f*sinf(ang+coil*2.1f);
   float r=(.063f+rOff+.009f*sinf(v*pi)+.0048f*rib)*sc;
   return fr.p(r*sa,y*sc,(r+.007f)*ca);
  },[&](float u,float v){
   float rib=knitRib(u+coil*.02f,22.f);
   return pal.col(mufHex,.70f+.28f*rib);
  });
 }
 V s0=fr.p(.026f,-.026f,.072f),s1=fr.p(.040f,-.112f,.108f),s2=fr.p(.046f,-.202f,.114f);
 grid(12,12,false,sideA,[&](float u,float v){
  V c=bez3(s0,s1,s2,v);
  V wDir=fr.r*mix(1.f,.92f,v);
  float w=(u-.5f)*(.046f*sc);
  float rib=knitRib(u,7.f);
  float wave=.003f*sinf(v*pi*2.f)*sc;
  return c+wDir*w+fr.f*(.0045f*rib*sc+wave);
 },[&](float u,float v){
  float rib=knitRib(u,7.f);
  bool stripe=(v>.78f&&v<.86f);
  return stripe?pal.mixCol(mufHex,trimHex,.58f,.84f):pal.col(mufHex,.72f+.26f*rib);
 },true);
 for(int i=0;i<7;i++){
  float u=i/6.f;
  V t0=bez3(s0,s1,s2,1.f)+fr.r*((u-.5f)*.042f*sc);
  cRod(t0,t0-fr.u*(.020f*sc),.0019f*sc,pal.mixCol(mufHex,trimHex,.3f,.82f),4,.0008f*sc,true,sideA);
 }
}
// Continuous Bezier bent sleeve + cuffs + hero-detail 5-finger sculpted hand (rounded blunt tips, nails, knuckle AO).
void sculptLoneArmHand(V sh,V el,V wr,V handDir,V palmOut,int sideA,float sc,bool rightHand,const Pal&pal){
 const int sleeveHex=0x262930,skinHex=0x7b5137,nailHex=0xa37558;
 tube(18,12,sideA,[&](float v){return bez3(sh,el,wr,v);},
      [&](float ang,float v){
       float base=mix(.040f,.028f,v)*sc;
       float crease=pinch(v-.50f,.14f,-.0045f*sc,sat(sinf(ang)),.55f);
       float wrinkle=.0015f*sinf(v*tau*5.f+ang*2.f)*sc;
       return V(base+crease+wrinkle,base*1.04f+crease+wrinkle,0.f);
      },
      [&](float u,float v){
       float wrinkle=.5f+.5f*sinf(v*tau*5.f+u*tau*2.f);
       float ao=.74f+.18f*S(.36f,.52f,fabsf(v-.5f))+.08f*wrinkle;
       if(v>.90f)ao*=.84f;
       return pal.col(sleeveHex,ao);
      });
 V wd=unit(wr-el);
 cRod(wr-wd*.014f,wr+wd*.008f,.030f*sc,pal.mixCol(sleeveHex,0x17181c,.25f,.80f),12,.027f*sc,false,sideA);
 V hf=unit(handDir);
 V hp=unit(palmOut-hf*dot(palmOut,hf));
 V hs=unit(cross(hp,hf));
 float thSide=rightHand?-1.f:1.f;
 // Arched sculpted palm with thenar thumb pad & hypothenar heel.
 grid(12,7,true,sideA,[&](float u,float v){
  float ang=u*tau,ca=cosf(ang),sa=sinf(ang);
  float wPalm=mix(.026f,.036f,S(0.f,.85f,v))*sinf(.30f+v*.82f*pi*.5f)*sc;
  float tPalm=(.014f-.003f*v)*sc;
  float thenar=.0055f*gauss(v-.32f,.22f)*max(0.f,ca*thSide)*max(0.f,sa)*sc;
  float cup=.004f*sinf(v*pi)*max(0.f,sa)*sc;
  return wr+hf*(v*.062f*sc)+hs*(ca*wPalm)+hp*(sa*tPalm+thenar-cup);
 },[&](float u,float v){
  float ao=.88f+.10f*sinf(v*pi)-.10f*S(.74f,1.f,v);
  return pal.col(skinHex,ao,1.06f);
 });
 // 4 distinct tapered articulated fingers (3 phalanges, knuckle contours, flexion AO, rounded blunt tips, subtle nails).
 static constexpr float fOff[4]={-.024f,-.008f,.008f,.023f};
 static constexpr float fLen[4]={.063f,.069f,.064f,.050f};
 static constexpr float fRad[4]={.0074f,.0078f,.0074f,.0064f};
 for(int i=0;i<4;i++){
  V p0=wr+hf*(.060f*sc)+hs*(fOff[i]*thSide*sc);
  V p1=p0+hf*(fLen[i]*.42f*sc)+hp*(.006f*sc);
  V p2=p1+hf*(fLen[i]*.32f*sc)+hp*(.014f*sc);
  V p3=p2+hf*(fLen[i]*.26f*sc)+hp*(.016f*sc);
  float r=fRad[i]*sc;
  cRod(p0,p1,r,pal.col(skinHex,.86f,1.06f),6,r*.92f,false,sideA);
  cRod(p1,p2,r*.90f,pal.col(skinHex,.92f,1.08f),6,r*.82f,false,sideA);
  cRod(p2,p3,r*.80f,pal.col(skinHex,.96f,1.12f),6,r*.66f,true,sideA);
  oval(clampCoachX(p3-hf*(r*.45f)-hp*(r*.55f),sideA),
       V(r*.58f,r*.42f,r*.58f),pal.col(nailHex,1.0f,1.06f),6,3);
 }
 // Opposable thumb (2 phalanges + nail cap).
 V t0=wr+hf*(.018f*sc)+hs*(thSide*.026f*sc);
 V t1=t0+hf*(.027f*sc)+hs*(thSide*.015f*sc)+hp*(.008f*sc);
 V t2=t1+hf*(.023f*sc)+hs*(thSide*.004f*sc)+hp*(.012f*sc);
 cRod(t0,t1,.0092f*sc,pal.col(skinHex,.90f,1.06f),6,.0078f*sc,false,sideA);
 cRod(t1,t2,.0076f*sc,pal.col(skinHex,.96f,1.12f),6,.0064f*sc,true,sideA);
 oval(clampCoachX(t2-hf*(.003f*sc)-hp*(.003f*sc),sideA),
      V(.0042f*sc,.0030f*sc,.0042f*sc),pal.col(nailHex,1.0f,1.06f),6,3);
}
// Detailed weathered leather/canvas travel satchel with gusseted rounded body, stitched flap,
// dual riveted cinch straps & brass buckles.
void sculptSatchel(const Frame&fr,int sideA,float sc,const Pal&pal){
 const int bodyHex=0x493524,flapHex=0x3a291b,strapHex=0x261a12,brassHex=0x9d7f4b,stitchHex=0x7c674f;
 // Rounded pillowed gusseted satchel body (24x10).
 grid(24,10,true,sideA,[&](float u,float v){
  float ang=u*tau,ca=cosf(ang),sa=sinf(ang);
  float sqC=(ca>=0?1.f:-1.f)*powf(max(0.f,fabsf(ca)),.58f);
  float sqS=(sa>=0?1.f:-1.f)*powf(max(0.f,fabsf(sa)),.58f);
  float sag=.006f*sinf(v*pi)*sc;
  float lx=sqS*(.112f*sc)+sag*(sa>0?1.f:-1.f);
  float ly=(-.312f+(v-.5f)*.160f)*sc;
  float lz=(.156f+sqC*.088f)*sc;
  return fr.p(lx,ly,lz);
 },[&](float u,float v){
  float ao=.78f+.20f*sinf(v*pi)+.05f*sinf(u*tau*6.f);
  return pal.col(bodyHex,ao);
 });
 // Curved overhanging leather flap with stitched dash trim ticks (clear below sleeves/wrists!).
 grid(16,6,false,sideA,[&](float u,float v){
  float lx=mix(-.106f,.106f,u)*sc;
  float ly=mix(-.296f,-.230f,v)*sc;
  float lz=(.242f+.008f*sinf(v*pi)-.008f*sq(u-.5f)*4.f)*sc;
  return fr.p(lx,ly,lz);
 },[&](float u,float v){
  return pal.col(flapHex,.82f+.16f*v);
 });
 for(int i=0;i<11;i++){
  float lx=mix(-.094f,.094f,i/10.f)*sc;
  V sA=fr.p(lx,-.288f*sc,.247f*sc),sB=fr.p(lx+.008f*sc,-.288f*sc,.247f*sc);
  cRod(sA,sB,.0013f*sc,pal.col(stitchHex,.96f),4,.0013f*sc,false,sideA);
 }
 // Dual leather cinch straps, rivets & brass buckles.
 for(float sx:{-.052f,.052f}){
  V p0=fr.p(sx*sc,-.232f*sc,.240f*sc),p1=fr.p(sx*sc,-.324f*sc,.248f*sc);
  cRod(p0,p1,.0095f*sc,pal.col(strapHex,.82f),6,.0090f*sc,true,sideA);
  V bk=fr.p(sx*sc,-.286f*sc,.254f*sc);
  ring(clampCoachX(bk,sideA),fr.r,fr.u,.013f*sc,.0028f*sc,pal.col(brassHex,1.04f),10,4);
  oval(clampCoachX(fr.p(sx*sc,-.244f*sc,.250f*sc),sideA),
       V(.0042f*sc,.0042f*sc,.003f*sc),pal.col(brassHex,1.0f),6,3);
 }
}
} // namespace cabCast
void passengerWindow(int n,int a,float z,int j){
 bool front=n==coaches-2 && j==0 && a==1;
 bool near=n==coaches-2 && a==1;
 bool fine=n==coaches-2 || n==coaches-1;
 int seg=near?12:(fine?7:4);
 float gy=winY;
 const float extent=front?1.198f:1.116f;
 auto line=[&](Extrusion b,Extrusion s,M m){
   if(b.r>0){ b.w*=extent; b.r*=1.12f; }
   if(s.r>0){ s.w*=extent; s.r*=1.12f; }
   trimBR(a,z,gy,b,s,m,seg);
 };
 // A continuous quarter-round cutaway in the surrounding bodywork.
 Extrusion cut={bodyX,.554f,.466f,.115f};
 line({bodyX,pitchBR*.5f,.532f,0},cut,livery);
 line(cut,{1.382,.56,.475,.128},soot);
 line({1.382,.56,.475,.128},{1.395,.554,.467,.124},alloy*1.24f);
 line({1.395,.554,.467,.124},{1.396,.503,.416,.076},alloy);
 line({1.396,.503,.416,.076},{1.389,.498,.409,.074},alloy*.45f);
 line({1.389,.498,.409,.074},{1.37,.498,.409,.074},strap);
 line({1.37,.498,.409,.074},{1.363,.479,.393,.069},soot);
 line({1.363,.479,.393,.069},{1.349,.475,.389,.064},strap);
 line({1.349,.475,.389,.064},{1.282,.475,.389,.064},soot);
 line({1.282,.475,.389,.064},{1.269,.466,.38,.064},alloy*.574f);
 line({1.269,.466,.38,.064},{1.212,.466,.38,.064},M(0x6e5743,CABIN));
 if(near){
   auto rivet=[&](float t,float k){
    V r(1.3976f,gy+k,z+t*extent);
    oval(r,V(.0032,.0064,.0064),strap*.77f,7,4);
    oval(r+Y*.0013f+X*.0021f,V(.0018,.0045,.0045),alloy*1.4,6,3);
   };
   for(int side:{1,-1}){
    for(int k=-2;k<=2;k++)rivet(k*.18f,side*.443f);
    for(int k=-1;k<=1;k++)rivet(side*.531f,k*.248f);
    for(int k:{-1,1})rivet(side*.498,k*.411);
   }
 }
 auto boxat=[&](float x,float y,float u,float w,float h,float d,M m){
   cube(a*x,gy+y,z+(x>1.18f?u*extent:u),d,h,x>1.18f?w*extent:w,m);
 };
 // Deep vestibule walls, cream bulkheads and leather headrests beneath warm strip lights.
 float q=front?1.13f:(.571f+.506f*rnm(987*n+114*j+73*a));
 V qTint=W;
 bool nearHero=n==coaches-2 && a==1 && abs(j)<=1;
 uint wSeed=uint(n*97+(j+16)*131+(a>0?17:53)+19940);
 bool hasPass=(n==coaches-2 && j==1 && a==1);
 if(!front){
   bool dim1=(n*7+j*53)%5==0;
   float dimRoll=rnm(wSeed*31u+13u);
   if(!nearHero && dimRoll<.22f){
     // Very dim blue-amber sleeping compartment (cancels part of CABIN warm multiply).
     q*=.18f+.16f*rnm(wSeed*47u+19u);
     qTint=V(.46f,.78f,1.75f);
   }else if(dim1){
     q*=.439f;
     qTint=V(.94f,.95f,1.02f);
   }
   if(nearHero && q<.56f)q=.56f;
 }
 auto interior=[&](int color,float l=1.f){return M(rgb(color)*qTint*(q*l),CABIN);};
 boxat(.273,0,0,1.602,1.192,.055,interior(0xfcd7a3));
 for(int k:{1,-1}){
   boxat(.772,0,k*.788,.028,1.19,1.10,interior(0xd4ae84,.85));
   boxat(1.227,.498*k,0,1.6,.221,.08,interior(0x795338,.82));
   boxat(1.219,0,k*.66,.38,1.14,.021,interior(0xb38c67,.63));
 }
 boxat(.75,.479,0,1.524,.058,1.057,interior(0xffdfb5));
 float emitQ=qTint.z>1.1f?q*.55f:q;
 boxat(.88,.429,0,1.32,.029,.118,M(V(2.37,1.654,.914)*qTint*emitQ,EMIT));
 boxat(.31,.088,.356,.016,.746,.021,interior(0xaa8060));
 boxat(.315,.118,.338,.012,.786,.021,interior(0xffe0be));
 boxat(.324,.067,.267,.054,.114,.033,interior(0x604438));
 boxat(.34,.103,.267,.031,.026,.017,interior(0xc24622));
 boxat(.495,.205,-.474,.482,.029,.438,interior(0xa98d6e));
 boxat(.516,.274,-.41,.279,.104,.251,interior(0x774238));
 boxat(.512,.273,-.494,.023,.109,.256,interior(0xb48755));
 boxat(.729,.24,-.479,.471,.014,.018,interior(0xe8ddb5));
 boxat(.63,-.222,-.169,.433,.416,.094,interior(0x776555));
 if(fine){
  boxat(.738,hasPass?-.264f:-.224f,-.15,.392,hasPass?.277f:.357f,.204,interior(0x605248));
  if(!hasPass){
   oval({.74f*a,gy-.077f,z-.153f},{.113,.065,.197},interior(0x75675a),12,6);
   boxat(.804,-.14,-.151,.331,.161,.103,interior(0x9b8467));
  }
  boxat(.93,-.306,.458,.266,.368,.089,interior(0x4b423b));
  for(int k=0;k<3;k++)boxat(.356,.265,.031,.208,.011,.035,interior(0x91674c));
  for(int k:{-1,1}){
   boxat(1.302,.001,k*.462,.012,.672,.02,strap*.84);
   boxat(1.276,-.363,0,.857,.011,.037,alloy*.69);
  }
 }
 if(!front&&fine){
   int sign=(j+5)%2?1:-1;
   float rr=rnm(327+j*53+317*n);
   float x=1.043+.051*rr, zz=-.386+.14*rr, y=-.184-.034*rr;
   if(sign<0)zz-=.136;
   if(!hasPass){
    M leather=interior(j%2?0x63615a:0x73624c,.926);
    boxat(x,y-.112f,zz,.101,.325,.328,leather);
    oval({a*x,gy+y+.013f,z+zz},{.166,.094,.059},leather,18,9);
    boxat(x,y+.001f,zz+.048,.011,.089,.256,interior(0x968775,.71));
    boxat(x,y+.033f,zz+.056,.005,.005,.27,interior(0xbea988,.96));
   }
   boxat(.991,.182,-.727,.022,.121,.071,interior(0x9e8368));
   boxat(1.009,.183,-.709,.021,.056,.047,interior(0x4c3023));
   boxat(1.083,.018,-.753,.024,.791,.025,interior(0x916c52));
   boxat(1.103,.019,-.746,.016,.791,.013,interior(0xffdfaf));
   for(int i=0;i<4;i++)boxat(.942f,.284f+i*.015f,-.73,.033,.009,.29,interior(0x705143));
   boxat(.96,.066,-.734,.014,.015,.382,interior(0xe8bf91));
   boxat(.968,.08,-.712,.015,.011,.35,interior(0xfed99c,1.48));
   if(j%2==1||j==-1){
    boxat(1.055,.131,-.664,.118,.093,.274,interior(0x9e5943));
    boxat(1.062,.137,-.602,.011,.083,.261,interior(0xbb6545));
    boxat(1.152,.136,-.601,.017,.109,.018,interior(0x6b3521));
   }
 }
 if(hasPass){
   // Four Souls minimal cast: ONLY ONE lone passenger across the entire 7-coach train
   // (n==coaches-2 && j==1 && a==1), right behind the son in Shot 1. All other 124 windows empty.
   const float sc=.99f,uB=-.345f,xB=1.042f,yaw=.88f;
   cabCast::Pal pal{qTint,q};
   auto bodyFr=cabCast::Frame::make(V(a*xB,gy+.004f,z+uB),a,yaw,-.10f,0.f);
   auto headFr=cabCast::Frame::make(bodyFr.p(0.f,.095f*sc,.026f*sc),a,yaw-.04f,-.22f,.06f);
   cabCast::sculptLoneGarments(bodyFr,a,sc,pal);
   cabCast::sculptLoneHead(headFr,a,sc,pal);
   cabCast::sculptSatchel(bodyFr,a,sc,pal);
   for(float sgn:{-1.f,1.f}){
     // Emerge cleanly beneath lifted shawl hem (zero cuff/shawl z-fight).
     V sh=bodyFr.p(sgn*.112f*sc,-.228f*sc,.055f*sc);
     V el=bodyFr.p(sgn*.126f*sc,-.242f*sc,.136f*sc);
     V wr=bodyFr.p(sgn*.054f*sc,-.194f*sc,.172f*sc);
     cabCast::sculptLoneArmHand(sh,el,wr,
       bodyFr.f*.52f-bodyFr.r*sgn*.68f-bodyFr.u*.28f,-bodyFr.u,
       a,sc,sgn<0.f,pal);
   }
 }
 if(front){
   // Top of the window-side seat. Curved upholstery with a separate edge seam.
   auto seatSide=[&](float u,float v){
     float t=u*tau, r=1.f-.32f*S(.79f,1.f,v);
     return V(1.278f+.081f*r*cosf(t),
        gy-.443f+.321f*v-.018f*sq(sinf(t)),z-.469f+.267f*r*sinf(t));
   };
   for(int k=0;k<30;k++){
     float u=k/30.f, v=(k+1)/30.f;
     for(int f=0;f<7;f++){
       float t=f/7.f;
       quad(seatSide(u,t),seatSide(v,t),seatSide(v,t+.142857f),seatSide(u,t+.142857f),interior(0x615a51,.89f));
     }
     tri(seatSide(u,1.f),seatSide(v,1.f),V(1.278f,gy-.119f,z-.469f),interior(0x777268,.823f));
     rod(seatSide(u,.91f),seatSide(v,.91f),.00225,interior(0x8d8071,1.f),4);
   }
   boxat(1.013,-.272,-.345,.156,.272,.283,interior(0x44382e));
   oval({1.013,gy-.137f,z-.345f},{.139,.067,.078},interior(0x504237),14,6);
   boxat(1.033,.171,-.727,.022,.679,.034,interior(0x967852));
   boxat(1.011,.117,-.704,.024,.774,.014,interior(0xfbe9ba,1.49));
 }
 if(!front){
  float f=(rnm(j+16*n)*.167f+.211f);
  boxat(1.325,f,0,.938,.057,.043,alloy*.86f);
  boxat(1.35,f-.035,0,.925,.011,.017,soot);
  boxat(1.316,(f+.383f)/2,0,.018,.38f-f,.036,strap);
  boxat(1.31,(f+.383f)/2,0,.933,.38f-f,.002,M(0x282a2e,SASH));
  int l=1+int(rnm(53+j*29+n)*3);
  for(int k=0;k<l;k++)boxat(1.191-.006f*k,0,.456f-.023f*k,.034,.809,.022,interior(k%2?0x6d4b3c:0x8d6448));
 }else{
  boxat(1.32,.36,0,.891,.028,.033,alloy*.78f);
  boxat(1.282,-.387,0,.92,.023,.170,alloy);
  boxat(1.363,-.421,0,.88,.061,.059,alloy*.885f);
  boxat(1.382,-.398,0,.853,.009,.022,strap);
 }
}
void brBoards(int a,float c,int n){
 auto billboard=[&](float x,float y,float z,float w,float h,int id){
   cube(a*(x-.029),y,c+z,.071,h+.03,w+.037,strap);
   cube(a*(x+.007),y,c+z,.016,h+.010,w+.018,soot);
   paintedPanel(a,c,z,x+.017f,y,w,h,id==33?M(W,LED,33):M(W,DECAL,id));
   for(float s:{-1.f,1.f}){
    cube(a*(x+.019),y+h*.5f*s,c+z,.025,.014,w+.025,alloy*.77f);
    cube(a*(x+.019),y,c+z+w*.5f*s,.025,h,.018,alloy*.79f);
   }
 };
 billboard(1.43,3.208,.016,1.27,.279,33);
 billboard(1.417,3.578,-.095,1.59,.195,31);
 billboard(1.417,3.578,1.557,1.603,.195,32);
 for(float u:{-.63f,.58f,1.00f,2.18f})cube(a*1.347,3.51,c+u,.141,.248,.035,iron);
}
void coachBody(int n){
 float c=-engineLen-coachLen*(n+.5f),L=17.886;
 float eps=.00025;
 auto band=[&](float l,float h,M col){cube(0,.5f*(l+h),c,2*bodyX,h-l,L,col);};
 band(.974,1.208,livery);
 band(1.208,1.257,flash);
 band(1.257,1.555,lining);
 band(1.555,1.611,flash);
 band(1.611,winY-.532,livery);
 band(winY+.532,3.293,livery);
 band(3.293,3.425,flash);
 band(3.425,3.463,lining);
 const float cover=4.5f*pitchBR;
 for(float k:{-1.f,1.f})cube(0,winY,c+k*(cover+(L*.5f-cover)*.5f),2*bodyX,1.064,L*.5f-cover,livery);
 cube(0,.974,c,2.628,.174,L,smoke);
 for(int j=0;j<20;j++){
  auto pt=[](float t){return V(1.399f*sinf(t),3.429f+.397f*cosf(t),0);};
  V l=pt(pi*(j/20.f-.5)),r=pt(pi*((j+1)/20.f-.5));
  quad(l+Z*(c-.5f*L),r+Z*(c-.5f*L),r+Z*(c+.5f*L),l+Z*(c+.5f*L),zinc*R(.86,1.08));
  for(int a:{-1,1})tri(l+Z*(c+.5*a*L),r+Z*(c+.5*a*L),V(0,3.426,c+.5*a*L),tin);
 }
 for(int j=0;j<6;j++)cube(0,3.83,c+2.78*(j-2.5f),1.183,.174,1.179,tin);
 for(int a:{-1,1}){
  for(int j=-4;j<=4;j++)passengerWindow(n,a,c+j*pitchBR,j);
  brBoards(a,c,n);
  float x=a*1.379;
  for(int f:{-1,1}){
   float z=c+8.098f*f;
   cube(x,2.159,z,.063,2.291,1.092,smoke);
   cube(x+a*.029,2.17,z,.028,2.193,1.011,livery);
   cube(x+a*.053,2.506,z,.035,.756,.598,alloy);
   cube(x+a*.067,2.506,z,.024,.692,.529,soot);
   cube(x+a*.081,2.506,z,.013,.653,.477,M(fire*.58f,WINDOW));
   for(int i:{-1,1}){
    rod({x+.069f*a,1.31,z+i*.506},{x+.069f*a,2.782,z+i*.506},.017,alloy,9);
    for(float v:{1.32f,2.778f})cube(x+a*.047,v,z+i*.506,.074,.029,.037,alloy);
   }
   for(int k=0;k<3;k++)cube(x-a*.104,.484+k*.233,z,.319,.047,.981,wrought);
   paintedPanel(a,c,7.318f*f,1.393,2.58,.266,.263,M(W,DECAL,20));
   for(int k=0;k<4;k++)cube(x,1.876f+.044f*k,c+7.285*f,.013,.021,.246,soot);
   quad({1.373f*a,1.257f,c+7.052f*f},{1.373f*a,1.554f,c+7.052f*f},{1.373f*a,1.89f,c+7.544f*f},{1.373f*a,1.257f,c+7.544f*f},lining);
  }
  paintedPanel(a,c,-3.444,1.376,1.799,1.776,.172,M(W,DECAL,a>0?14:18));
  paintedPanel(a,c,4.72,1.376,1.801,1.097,.18,M(W,DECAL,15));
  paintedPanel(a,c,-2.04,1.376,1.744,.582,.106,M(W,DECAL,34));
  paintedPanel(a,c,5.372,1.376,3.153,.487,.142,M(W,DECAL,19));
 }
 for(float z:{-6.11f,6.11f})bogie(c+z,false,n==coaches-2||n==coaches-1);
 cube(0,.659,c,1.7,.644,4.586,smoke);
 for(float a:{-1.f,1.f})rod({.91f*a,.611,c-2.713},{.91f*a,.611,c+2.713},.192,wrought,12);
 float z=c-L/2;
 cube(0,2.237,z-.205,1.219,2.308,.453,smoke);
 for(int k=0;k<5;k++)cube(0,2.237,z-k*.089,1.291,2.382,.053,iron);
 if(n!=coaches-1)return;
 cube(0,2.199,z-.398,.975,2.118,.09,coach*.62);
 cube(0,2.634,z-.451,.574,.681,.051,iron);
 panel({0,2.635,z-.481},-X*.52,Y*.61,M(fire*.713f,WINDOW));
 panel({0,1.738,z-.47},-X*.686,Y*.271,M(W,SIGN,22));
 for(int a:{-1,1}){
  V l(a*.989,1.84,z-.117);
  rod(l+Z*.122,l,.164,iron,18);
  rod(l,l-Z*.03,.122,M(crimson*9,EMIT),24);
  lit(l-Z*.049,crimson*2.29,.106,1.86f);
  for(int j=0;j<6;j++)cube(.979*a,2.49+j*.065,z-.054,.403,.031,.114,wrought);
  rod({.735f*a,1.162,z-.109},{.735f*a,2.68,z-.109},.021,steel,8);
 }
 buffer(z-.116,-1,false);
}
