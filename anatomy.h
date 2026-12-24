#pragma once
// Orthonormal body frame. Local right, vertical, line of sight.
struct Basis {
 V H,U,F;
 V operator()(float x,float y,float z)const{return H*x+U*y+F*z;}
 Basis(V d,float pitch=0,float bank=0){
   d=unit(d);V right=unit(cross(d,Y)),up=unit(cross(right,d));
   F=d*cosf(pitch)+up*sinf(pitch);
   up=unit(cross(right,F));
   U=up*cosf(bank)-right*sinf(bank);H=right*cosf(bank)+up*sinf(bank);
 }
};
constexpr float m1=.001f;
M finegold(0xdb9956,COPPER),carmin(0x74151c,CLOTH),sandal(0x412924,CLOTH),coalt(0x150f12,CLOTH),brow(0x1d1112,CLOTH);
M sariBlue(0x11525a,CLOTH),pallu(0x296463,CLOTH),redClay(0x973222,CLOTH),sienna(0x96563d,SKIN),chalk(0xfbdfb6,CLOTH);
float bellcurve(float v){return expf(-v*v);}
// Tensor product patches with continuous vertex normals even on a wrap seam.
template<class P,class C>void patch(int n,int rows,P p,C m,bool wrap=false){
 uint start=b->pt.size();
 int step=n+1;
 for(int j=0;j<=rows;j++)for(int i=0;i<=n;i++){
  V v=p(i/(float)n,j/float(rows));
  b->point({v,O,i/float(n),j/float(rows)});
 }
 auto get=[&](int i,int j){return b->pt[start+j*step+i].p;};
 for(int j=0;j<=rows;j++)for(int i=0;i<=n;i++){
  uint k=start+j*step+i;
  V x=get(i==n?(wrap?1:n):i+1,j)-get(i==0?(wrap?n-1:0):i-1,j);
  V y=get(i,min(j+1,rows))-get(i,max(j-1,0));
  b->pt[k].n=unit(cross(x,y));
  if(i<n&&j<rows){
    auto a=m((i+.5f)/n,(j+.5f)/rows);
    b->tri(k,k+1,k+step,a);b->tri(k+1,k+1+step,k+step,a);
  }
 }
}
template<class P>void strip(int n,int rows,P p,M m,bool wrap=false){
 patch(n,rows,p,[&](float u,float v){return m;},wrap);
}
template<class P>void strand(int n,P path,float r,float r2,M m,int k=5){
 V last=path(0);
 for(int j=1;j<=n;j++){
  V v=path(float(j)/n);rod(last,v,mix(r,r2,(j-1.f)/n),m,k,mix(r,r2,j/float(n)),false);last=v;
 }
}
V bez(V a,V b,V c,float t){return a*sq(1-t)+b*(2*t*(1-t))+c*sq(t);}
template<class P,class R>void sculpt(P path,R radius,V ref,int steps,int slices,M m){
 V o=path(0),v=unit(path(1)-o);
 V e=unit(cross(ref,v));
 strip(slices,steps,[&](float u,float f){
   V d=unit(path(f+.003f)-path(f-.003f)),q=unit(cross(e,d)),l=cross(d,q);
   auto r=radius(f);
   return path(f)+q*(r.x*cosf(u*tau))+l*(r.y*sinf(u*tau));
 },m,true);
}
template<int N>float profile(const float (&table)[N][5],float t,int c){
 t=clamp(t,table[0][0],table[N-1][0]);int i=0;
 while(i<N-2&&table[i+1][0]<t)i++;
 int l=max(0,i-1),h=min(N-1,i+2);
 float k=table[i+1][0]-table[i][0],u=(t-table[i][0])/k,g=1-u;
 float v=table[i][c],w=table[i+1][c],a=(w-table[l][c])*k/(table[i+1][0]-table[l][0]),b=(table[h][c]-v)*k/(table[h][0]-table[i][0]);
 return v+(w-v)*u*u*(3-2*u)+a*u*g*g-b*g*u*u;
}
#include "portrait.h"
// Organic smooth-min / smooth-max and volume-conserving pinch crease helpers (C1/C2 safe).
static inline float sminH(float a,float b,float k){
 float kk=max(k,1e-6f),h=max(kk-fabsf(a-b),0.f)/kk;
 return min(a,b)-h*h*kk*.25f;
}
static inline float smaxH(float a,float b,float k){return -sminH(-a,-b,k);}
// Returns +1 at groove center and gently negative flanking shoulders (multiply by -depth).
static inline float pinchCrease(float dist,float w,float sharp=.35f){
 float ww=max(w,1e-5f);
 if(fabsf(dist)>=ww)return 0.f;
 float u=dist/ww,v=fabsf(u),a=max(0.f,1.f-u*u),b=max(0.f,1.f-v);
 return mix(a*a*(1.f-7.f*u*u),b*b*(1.f-4.f*v),sharp);
}
static inline float distQuadBez2D(float px,float py,float ax,float ay,float bx,float by,float cx,float cy){
 float best=1e9f;
 float lx=ax,ly=ay;
 for(int i=1;i<=10;i++){
  float t=i*.1f,g=1.f-t;
  float nx=g*g*ax+2.f*g*t*bx+t*t*cx;
  float ny=g*g*ay+2.f*g*t*by+t*t*cy;
  float dx=nx-lx,dy=ny-ly,l2=dx*dx+dy*dy+1e-12f;
  float s=clamp(((px-lx)*dx+(py-ly)*dy)/l2,0.f,1.f);
  float ex=px-(lx+dx*s),ey=py-(ly+dy*s);
  best=min(best,ex*ex+ey*ey);
  lx=nx;ly=ny;
 }
 return sqrtf(max(0.f,best));
}
// Sculpted anatomically faithful human hand:
// - Articulated carpal wrist transition matching arm() inside bangles (optional wristDir).
// - Transverse metacarpal arch, thenar & hypothenar eminences, central palmar hollow,
//   dorsal extensor tendons, 4 MCP knuckle domes, first dorsal interosseous pad.
// - Volume-conserving sculpted palm creases (life, head, heart, wrist flexion lines).
// - 4 smoothly tapered articulated fingers with condyle bulges, subtle dorsal knuckle ripples,
//   plump palmar distal pads, recessed nail beds, curved squoval nails (-10) & cuticle collars (-13).
// - 3 interdigital web bridges + first (thenar) web saddle eliminating flat shelf/tube seams.
// - Deeply anchored opposable thumb with broad thumbnail & soft lateral nail folds.
// Surface-locked FINGERS mat.tex contract: -10 nail, -11 palm, -12 dorsum, -13 cuticle/fold.
void hand(V wrist,V along,V thumbSide,float curl,float spread,M derm,float size,bool clasp=false,bool left=false,float waveCascade=0.f,V wristDir=O,float f0=0.f,float f1=0.f,float f2=0.f,float f3=0.f,float thumbOpp=0.f){
 derm.k=FINGERS;
 M palmM(derm.col,FINGERS,-11);
 M dorsM(derm.col,FINGERS,-12);
 // Pass neutral derm base to -10 so skinlight.h owns vascular bed / lunula / free edge colors.
 M nailMat(derm.col,FINGERS,-10);
 M cutiMat(derm.col,FINGERS,-13);

 V up=unit(along);
 V rawN=cross(thumbSide,up);
 if(dot(rawN,rawN)<1e-6f)rawN=cross(fabsf(up.y)<.9f?Y:X,up);
 V normal=unit(rawN);
 V side=unit(cross(up,normal));
 if(left)normal=-normal;

 // Articulated radiocarpal spine from y=-0.032 (inside wrist/bangles) to y=+0.020 (palm base).
 bool hasWristDir=dot(wristDir,wristDir)>.04f;
 V wDir=hasWristDir?unit(wristDir):up;
 if(dot(wDir,up)<.15f)wDir=unit(mix(up,wDir,.65f));
 constexpr int SP_K=28;
 V carPos[SP_K],carU[SP_K],carS[SP_K],carN[SP_K];
 const float carY0=-.032f,carY1=.022f;
 float dyCar=(carY1-carY0)/(SP_K-1);
 // Integrate forward from y=0 to carY1 and backward from y=0 to carY0 so y=0 sits exactly at `wrist`.
 int iZero=0;float bestZero=1e9f;
 for(int j=0;j<SP_K;j++){
  float yy=mix(carY0,carY1,j/float(SP_K-1));
  if(fabsf(yy)<bestZero){bestZero=fabsf(yy);iZero=j;}
  float blend=S(carY0+.004f,carY1-.004f,yy);
  V t=unit(mix(wDir,up,blend));
  V s=side-t*dot(side,t);
  if(dot(s,s)<1e-5f)s=cross(t,normal);
  s=unit(s);
  V n=unit(cross(s,t));
  if(left)n=-n;
  carU[j]=t;carS[j]=s;carN[j]=n;
 }
 carPos[iZero]=wrist;
 for(int j=iZero+1;j<SP_K;j++)carPos[j]=carPos[j-1]+(carU[j-1]+carU[j])*(.5f*dyCar*size);
 for(int j=iZero-1;j>=0;j--)carPos[j]=carPos[j+1]-(carU[j]+carU[j+1])*(.5f*dyCar*size);
 // Re-express wrist-aligned palm origin smoothly for points y >= carY1.
 V palmOrg=carPos[SP_K-1]-up*(carY1*size);
 auto frameAtY=[&](float y,V&org,V&axS,V&axU,V&axN){
  if(y>=carY1||!hasWristDir){
   org=palmOrg+up*(y*size);axS=side;axU=up;axN=normal;return;
  }
  float ff=clamp((y-carY0)/(carY1-carY0),0.f,1.f)*(SP_K-1);
  int i0=min(SP_K-2,int(ff));float fr=ff-i0;
  org=mix(carPos[i0],carPos[i0+1],fr);
  axU=unit(mix(carU[i0],carU[i0+1],fr));
  axS=unit(mix(carS[i0],carS[i0+1],fr));
  axN=unit(mix(carN[i0],carN[i0+1],fr));
 };
 auto pLocal=[&](float x,float y,float z){
  V o,s,u,n;frameAtY(y,o,s,u,n);
  return o+(s*x+n*z)*size;
 };
 auto pPalm=[&](float x,float y,float z){return palmOrg+(side*x+up*y+normal*z)*size;};

 // Shared anthropometric MCP layout (index=0, middle=1, ring=2, pinky=3).
 // Subtle concave palm cupping (increases organically with curl).
 float cupAmt=.0026f+.0048f*sat(curl);
 const float mcpX[4]   ={ .0250f,  .0080f, -.0088f, -.0246f};
 const float mcpY[4]   ={ .0826f,  .0860f,  .0810f,  .0698f};
 const float mcpZBase[4]={ .0006f, -.0012f,  .0002f,  .0038f};
 float mcpZ[4];
 for(int i=0;i<4;i++){
  float kCup=(i==0?.35f:i==1?0.f:i==2?.42f:1.f);
  mcpZ[i]=mcpZBase[i]+cupAmt*kCup;
 }
 const float fLen[4]   ={.0735f, .0825f, .0765f, .0595f};
 const float fRx[4]    ={.0087f, .0090f, .0083f, .0070f};
 const float fRy[4]    ={.0080f, .0083f, .0077f, .0066f};
 const float fSplay0[4]={.148f,  .018f, -.086f, -.208f};
 const float fRoll0[4] ={-.075f, -.020f,  .050f,  .105f};
 const float fExtra[4] ={f0,f1,f2,f3};

 // Helper: smooth convex metacarpal height arch along sa in [-1, 1] (pinky=-1, thumb=+1).
 auto archY=[&](float sa){
  float x=sa*.033f;
  // Smooth arch peaking at middle MCP (x=.008 -> .0886), matching ring (.0836), pinky (.0724), index (.0852).
  float hMid=.0886f;
  float dipUlnar=.0218f*powf(sat((.006f-x)/.040f),1.75f);
  float dipRadial=.0094f*sq(S(.011f,.035f,x));
  return hMid-dipUlnar-dipRadial;
 };

 // 1. Continuous sculpted Palm + Carpal Wrist Collar (wrapped U, smooth rounded MCP top).
 //    v=0..1 maps y from -0.032 (inside wrist bangles) to distal knuckle crest archY(sa).
 auto palmEval=[&](float u,float v,float&creaseOut,float&saOut,float&caOut,float&vOut){
  float ang=u*tau;
  float sa=sinf(ang),ca=cosf(ang); // sa:+1 thumb/radial, -1 pinky/ulnar; ca:+1 palm, -1 dorsum
  saOut=sa;caOut=ca;
  float topY=archY(sa);
  // Real hand anatomy: palmar distal skin reaches ~0.008m further distally past the dorsal MCP crest,
  // while the dorsal skin dips softly between the 4 knuckles toward the web valleys!
  float webDip=0.f;
  for(int w=0;w<3;w++){
   float wx=.5f*(mcpX[w]+mcpX[w+1]);
   float gx=sa*.033f-wx;
   webDip+=bellcurve(gx/.0058f);
  }
  // Smooth C1 transitions across ca=0 so lateral palm/radial silhouette has zero crease stitch!
  float caPalmW=S(-.22f,.38f,ca),caDorsW=S(.22f,-.38f,ca);
  float dorsalMask=caDorsW*caDorsW;
  float palmarMask=caPalmW*caPalmW;
  topY+=.0068f*caPalmW-.0042f*webDip*dorsalMask;
  float y=mix(carY0,topY,v);
  // Normalized hand-body coordinate vn: 0 at wrist crease (y=0), 1 at MCP arch.
  float vn=sat(y/max(.04f,topY));
  vOut=vn;

  // Match arm() wrist smoothly at y = -0.032..-0.008 (woman ~22.4x16.5mm, clear inside bangles!).
  float wristRx=.0246f,wristRz=.0182f;
  // Smooth flare into palm breadth using soft C1 curves (no sudden step!).
  float flareW=S(-.006f,.72f,vn);
  float pinchWrist=-.0007f*bellcurve((y+.003f)/.012f);
  // Slightly wider palm on thumb side (thenar flare) and gently straighter ulnar heel.
  float radialFlare=.0088f*S(.08f,.62f,vn)*(1.f-.28f*S(.74f,1.f,vn))*S(-.18f,.42f,sa);
  float ulnarFlare=.0070f*S(.06f,.58f,vn)*S(.18f,-.42f,sa);
  float carTuck=.96f+.04f*S(carY0,-.006f,y);
  float baseRx=(wristRx+pinchWrist+.0082f*flareW+.0018f*sinf(vn*pi)+radialFlare*.38f+ulnarFlare*.22f)*carTuck;
  float baseRz=(wristRz+pinchWrist*.60f+.0012f*bellcurve((vn-.42f)/.28f))*carTuck;

  // Soft transverse squircle cross-section: flat-oval palm rather than round sausage!
  float squircle=1.f+.065f*S(.18f,.85f,vn)*sq(sinf(ang*2.f));
  float rx=baseRx*squircle;
  // Fuller distal palm thickness meets rounded finger bases cleanly (zero cup-rim cutoff!).
  float distalThin=1.f-.15f*S(.62f,.98f,vn);
  float rz=baseRz*distalThin*(1.f-.11f*S(.15f,.85f,vn)*palmarMask+.04f*S(.15f,.85f,vn)*dorsalMask);

  // Balanced distal rounding: dips naturally between knuckles without a puffy loaf or sharp cliff.
  float topT=S(.83f,1.f,v);
  float topCap=sqrtf(max(.22f,1.f-.75f*topT*topT));
  // Stronger interdigital web pinch so palm flows cleanly into finger valleys instead of bulging across gaps.
  float webPinch=webDip*S(.62f,1.f,v);
  float px=rx*sa*(1.f-.075f*topT*topT)+radialFlare*.62f*sa*(1.f-.23f*topT);
  float pz=rz*ca*topCap*(1.f-.46f*webPinch);

  // Transverse metacarpal cupping arch (edges curl slightly palmarly, dorsum bows smoothly convex).
  float archMask=S(.14f,.92f,vn);
  pz+=cupAmt*(sa*sa-.32f)*archMask;

  // Thenar eminence (plump muscular thumb ball enveloping thumb root seamlessly, C1 across ca=0).
  float thenarEnv=bellcurve((vn-.35f)/.26f)*bellcurve((sa-.64f)/.46f);
  float thenarH=.0104f*thenarEnv*(.30f+.70f*caPalmW);
  float thenarX=.0058f*bellcurve((vn-.33f)/.26f)*S(.06f,.85f,sa);
  // Hypothenar eminence (elongated cushion along ulnar/pinky heel).
  float hypoEnv=bellcurve((vn-.44f)/.30f)*bellcurve((sa+.72f)/.35f);
  float hypoH=.0054f*hypoEnv*(.25f+.75f*caPalmW);
  // Shallow central palmar hollow (prevents dark center-palm bruise shadow!).
  float hollowEnv=bellcurve((vn-.52f)/.24f)*bellcurve((sa-.04f)/.36f);
  float hollow=(-.0016f-.0010f*sat(curl))*hollowEnv*palmarMask;
  // Soft distal palmar pads directly under the 4 fingers (plump cushion before webs).
  float palmPads=0.f;
  float padEnv=bellcurve((vn-.84f)/.11f)*palmarMask;
  if(padEnv>1e-4f){
   for(int i=0;i<4;i++){
    palmPads+=.0022f*bellcurve((px-mcpX[i])/.0074f)*padEnv;
   }
  }
  // Dorsal anatomy: gentle flowing MCP knuckles (no cliff overhang) + extensor tendons + 1st dorsal interosseous.
  float knuckle=0.f,tendon=0.f,dorsPad=0.f;
  if(dorsalMask>1e-4f){
   float kEnv=bellcurve((vn-.84f)/.135f)*dorsalMask;
   float tEnv=S(.14f,.86f,vn)*(1.f-S(.88f,1.02f,vn))*dorsalMask*(1.f-.30f*sat(curl));
   for(int i=0;i<4;i++){
    float kt=.0013f*(i==3?.82f:1.f);
    knuckle+=kt*bellcurve((px-mcpX[i])/.0072f)*kEnv;
    float tx=mix(mcpX[i]*.42f,mcpX[i],vn);
    tendon+=.00090f*bellcurve((px-tx)/.0038f)*tEnv;
   }
   dorsPad=.0019f*bellcurve((vn-.58f)/.22f)*bellcurve((sa-.72f)/.28f)*dorsalMask;
  }

  // Subtle volume-conserving sculpted palmar creases (life line, head line, heart line, wrist flexion lines).
  float cr=0.f,crMark=0.f;
  if(ca>.12f){
   float cm=S(.12f,.44f,ca);
   float sNorm=px/.033f;
   float dLife=distQuadBez2D(sNorm,vn,.72f,.72f,.24f,.54f,.18f,.17f);
   float dHead=distQuadBez2D(sNorm,vn,.68f,.70f,.05f,.62f,-.62f,.52f);
   float dHeart=distQuadBez2D(sNorm,vn,-.84f,.70f,-.24f,.79f,.38f,.88f);
   float dW1=fabsf(y+.002f-.0018f*cosf(sNorm*1.8f))/.033f;
   float dW2=fabsf(y+.009f-.0015f*cosf(sNorm*1.8f))/.033f;
   float wMask=S(.88f,.25f,fabsf(sNorm));
   float gLife=-.00085f*pinchCrease(dLife,.058f,.35f);
   float gHead=-.00072f*pinchCrease(dHead,.052f,.35f);
   float gHeart=-.00078f*pinchCrease(dHeart,.056f,.35f);
   float gW=-.00038f*wMask*(pinchCrease(dW1,.045f,.30f)+.72f*pinchCrease(dW2,.042f,.30f));
   cr=(gLife+gHead+gHeart+gW)*cm;
   crMark=sat((-min(0.f,gLife)-min(0.f,gHead)-min(0.f,gHeart)-min(0.f,gW))*650.f)*cm;
  }
  creaseOut=crMark;
  px+=thenarX*S(.10f,.95f,sa);
  pz+=thenarH+hypoH+hollow+palmPads-(knuckle+tendon+dorsPad)+cr;
  pz+=.0038f*sat(curl)*vn*vn;
  return pLocal(px,y,pz);
 };
 {
  constexpr int PU=56,PV=36;
  uint start=b->pt.size(),step=PU+1;
  vector<float> pCrease((PU+1)*(PV+1),0.f),pCa((PU+1)*(PV+1),0.f);
  for(int j=0;j<=PV;j++)for(int i=0;i<=PU;i++){
   float u=i/float(PU),v=j/float(PV),cr=0,sa=0,ca=0,vn=0;
   V wp=palmEval(u,v,cr,sa,ca,vn);
   pCrease[j*step+i]=cr;pCa[j*step+i]=ca;
   // Surface-locked continuous UVs across wrap seam (0 radial -> 1 ulnar, 0 wrist -> 1 MCP).
   float uvU=sat(.5f-.5f*sa),uvV=sat(vn);
   b->point({wp,O,uvU,uvV});
  }
  auto get=[&](int i,int j){return b->pt[start+j*step+i].p;};
  for(int j=0;j<=PV;j++)for(int i=0;i<=PU;i++){
   uint k=start+j*step+i;
   V x=get(i==PU?1:i+1,j)-get(i==0?PU-1:i-1,j);
   V y=get(i,min(j+1,PV))-get(i,max(j-1,0));
   V nn=cross(x,y);
   b->pt[k].n=dot(nn,nn)>1e-14f?unit(nn):up;
   if(i<PU&&j<PV){
    float caMid=.25f*(pCa[j*step+i]+pCa[j*step+i+1]+pCa[(j+1)*step+i]+pCa[(j+1)*step+i+1]);
    float crMid=.25f*(pCrease[j*step+i]+pCrease[j*step+i+1]+pCrease[(j+1)*step+i]+pCrease[(j+1)*step+i+1]);
    // Exact ca>0 split sits on uvU=0 / uvU=1; skinlight.h owns crease tone (no double-darkening bruise!).
    M mm=(caMid>0.f?palmM:dorsM);
    (void)crMid;
    b->tri(k,k+1,k+step,mm);b->tri(k+1,k+1+step,k+step,mm);
   }
  }
 }

 // 2. Precompute smooth arc-length finger frames (4 fingers, index=0 .. pinky=3).
 constexpr int FN=32;
 constexpr float fT0=-.17f,fT1=1.f;
 struct FingerData{
  V pos[FN+1],T[FN+1],Sd[FN+1],Nr[FN+1];
  float rxBase,ryBase,len,roll;
  float bend,d0,d1,d2;
 };
 FingerData fd[4];
 float splayScale=1.f-.55f*sat(curl);
 for(int i=0;i<4;i++){
  float cascadeLag=waveCascade*(.055f*i-.04f)*sinf(sec*4.8f-i*.55f);
  float restGrad=left?(.042f*i+.015f*cosf(sec*4.3f-.68f*i)):(.028f*i);
  float bend=clamp(curl*(1.f+i*.062f)+restGrad+cascadeLag+fExtra[i]+.012f*sinf(4.2f*sec-i*.62f),.015f,1.22f);
  float d0=(clasp?.54f:.30f)*bend+.068f+(left?.015f*i:0.f);
  float d1=d0+1.42f*bend+.032f;
  float d2=d1+.86f*bend+.042f;
  float splay=(fSplay0[i]*spread)*splayScale+(i==0?.014f:i==2?-.010f:i==3?-.026f:0.f);
  float roll=fRoll0[i]*(1.f+.45f*sat(curl));
  // Smooth finger root frame rotated gently by splay & subtle axial roll.
  V fSide0=unit(side*cosf(splay)-up*sinf(splay));
  V fUp0=unit(up*cosf(splay)+side*sinf(splay));
  V fNorm0=normal;
  // Apply subtle axial pronation/supination roll around fUp0.
  V rSide=unit(fSide0*cosf(roll)+fNorm0*sinf(roll));
  V rNorm=unit(fNorm0*cosf(roll)-fSide0*sinf(roll));

  fd[i].rxBase=fRx[i];fd[i].ryBase=fRy[i];fd[i].len=fLen[i];fd[i].roll=roll;
  fd[i].bend=bend;fd[i].d0=d0;fd[i].d1=d1;fd[i].d2=d2;

  auto flexAt=[&](float t){
   // Smooth circular-arc joint transitions (no sharp piecewise elbow kink!).
   float j1=S(.39f,.52f,t);
   float j2=S(.70f,.82f,t);
   float baseBend=S(-.06f,.08f,t)*d0;
   return baseBend+(d1-d0)*j1+(d2-d1)*j2;
  };
  // Integrate spine starting from MCP center (t=0) both forward and backward.
  float dt=(fT1-fT0)/FN;
  int iMCP=int(roundf(-fT0/dt));
  iMCP=clamp(iMCP,1,FN-2);
  V mcpWorld=pPalm(mcpX[i],mcpY[i],mcpZ[i]);
  for(int j=0;j<=FN;j++){
   float t=mix(fT0,fT1,j/float(FN));
   float ang=flexAt(t);
   V tang=unit(fUp0*cosf(ang)+rNorm*sinf(ang));
   V norm=unit(rNorm*cosf(ang)-fUp0*sinf(ang));
   fd[i].T[j]=tang;fd[i].Nr[j]=norm;fd[i].Sd[j]=rSide;
  }
  fd[i].pos[iMCP]=mcpWorld;
  for(int j=iMCP+1;j<=FN;j++)fd[i].pos[j]=fd[i].pos[j-1]+(fd[i].T[j-1]+fd[i].T[j])*(.5f*dt*fLen[i]*size);
  for(int j=iMCP-1;j>=0;j--)fd[i].pos[j]=fd[i].pos[j+1]-(fd[i].T[j]+fd[i].T[j+1])*(.5f*dt*fLen[i]*size);
 }

 auto sampleFinger=[&](int i,float t,V&pos,V&tang,V&sd,V&nm){
  float ff=clamp((t-fT0)/(fT1-fT0),0.f,1.f)*FN;
  int j=min(FN-1,int(ff));float fr=ff-j;
  pos=mix(fd[i].pos[j],fd[i].pos[j+1],fr);
  tang=unit(mix(fd[i].T[j],fd[i].T[j+1],fr));
  sd=unit(mix(fd[i].Sd[j],fd[i].Sd[j+1],fr));
  nm=unit(mix(fd[i].Nr[j],fd[i].Nr[j+1],fr));
 };

 auto fingerRadii=[&](int i,float t,float sa,float ca,float&rxOut,float&ryOut){
  // Smooth organic phalanx taper + continuous base + blunt plump U-shaped tip dome!
  float tn=clamp(t,0.f,1.f);
  // Gentle base continuity (slightly fuller inside MCP socket — zero plugged-cylinder seam!).
  float rootBlend=1.0f+.10f*S(.10f,fT0,t);
  float taper=1.f-.25f*S(.0f,.92f,tn);
  // Subtle graceful waisting (never pinched/beaded like bamboo!).
  float waist=-.022f*bellcurve((tn-.24f)/.12f)-.016f*bellcurve((tn-.61f)/.10f);
  // Gentle bicondylar PIP (0.455) and DIP (0.760) joint contours.
  float pip=bellcurve((tn-.455f)/.080f);
  float dip=bellcurve((tn-.760f)/.070f);
  float caPalm=S(-.22f,.38f,ca),caDors=S(.22f,-.38f,ca);
  float backMask=caDors*caDors;
  float palmMask=caPalm*caPalm;
  // Subtle sculpted dorsal knuckle skin ripples.
  float kRipple=(.00018f*sinf((tn-.455f)*160.f)*bellcurve((tn-.455f)/.048f)
                +.00014f*sinf((tn-.760f)*170.f)*bellcurve((tn-.760f)/.040f))*backMask;
  // Gentle palmar flexion hollows right under PIP & DIP joints (volume-conserving!).
  float pCrease=(-.00036f*pinchCrease(tn-.455f,.055f,.32f)
                 -.00028f*pinchCrease(tn-.760f,.048f,.32f))*palmMask;
  // Plump rounded palmar distal fingertip pad right near blunt tip.
  float pulp=.00110f*bellcurve((tn-.915f)/.085f)*caPalm;
  // Soft recessed dorsal nail bed framed by subtle raised lateral folds & eponychium rim.
  float bedSpan=S(.785f,.818f,tn)*(1.f-S(.945f,.990f,tn));
  float bedRecess=-.00036f*bedSpan*S(-.35f,-.75f,ca);
  float latFold=.00028f*bedSpan*bellcurve((fabsf(sa)-.66f)/.15f)*S(-.15f,-.60f,ca);
  float eponych=.00024f*bellcurve((tn-.796f)/.020f)*S(-.30f,-.72f,ca);

  // Blunt plump U-shaped tip dome spanning only distal ~6.5%, slightly flatter dorsoventrally!
  float tipU=sat((t-.935f)/.065f);
  float tipRad2=max(.012f,1.f-.96f*tipU*tipU);
  float domeX=powf(tipRad2,.36f);
  float domeY=sqrtf(tipRad2);
  float rx=(fd[i].rxBase*(taper+waist+.058f*pip+.038f*dip)*rootBlend+latFold)*domeX;
  float ry=(fd[i].ryBase*(taper+waist+.035f*pip+.026f*dip)*rootBlend+pulp+bedRecess+kRipple+pCrease+eponych)*domeY;
  rxOut=max(.00028f,rx*size);
  ryOut=max(.00028f,ry*size);
 };

 // 3. Build 4 smooth closed fingers + fitted curved nails (-10) + flush proximal cuticle arc (-13).
 for(int i=0;i<4;i++){
  constexpr int FU=24,FV=32;
  auto fPos=[&](float u,float v){
   float t=mix(fT0,fT1,v),ang=u*tau;
   float sa=sinf(ang),ca=cosf(ang);
   V pos,tang,sd,nm;sampleFinger(i,t,pos,tang,sd,nm);
   float rx,ry;fingerRadii(i,t,sa,ca,rx,ry);
   return pos+sd*(rx*sa)+nm*(ry*ca);
  };
  uint fStart=b->pt.size(),step=FU+1;
  for(int j=0;j<=FV;j++)for(int k=0;k<=FU;k++){
   float u=k/float(FU),v=j/float(FV),ang=u*tau;
   float sa=sinf(ang),ca=cosf(ang),t=mix(fT0,fT1,v);
   // Continuous surface-locked UVs: u 0=radial -> 1=ulnar, v 0=MCP -> 1=tip.
   b->point({fPos(u,v),O,sat(.5f-.5f*sa),sat(t)});
  }
  auto get=[&](int k,int j){return b->pt[fStart+j*step+k].p;};
  for(int j=0;j<=FV;j++)for(int k=0;k<=FU;k++){
   uint idx=fStart+j*step+k;
   V x=get(k==FU?1:k+1,j)-get(k==0?FU-1:k-1,j);
   V y=get(k,min(j+1,FV))-get(k,max(j-1,0));
   V nn=cross(x,y);
   b->pt[idx].n=dot(nn,nn)>1e-14f?unit(nn):fd[i].T[FN];
   if(k<FU&&j<FV){
    float um=(k+.5f)/FU,vm=(j+.5f)/FV,tm=mix(fT0,fT1,vm),cam=cosf(um*tau);
    // Exact ca>0 split aligns with uvU=0 / uvU=1 for seamless palm/dorsum shading blend!
    bool isCuticle=(tm>.772f&&tm<.802f&&cam<-.48f);
    M mm=isCuticle?cutiMat:(cam>0.f?palmM:dorsM);
    b->tri(idx,idx+1,idx+step,mm);b->tri(idx+1,idx+1+step,idx+step,mm);
   }
  }
  // Flush convex fingertip dome closure (zero nipple spike, zero dark cap ring!).
  V tipC(0);for(int k=0;k<FU;k++)tipC+=get(k,FV);
  tipC=tipC*(1.f/float(FU));
  uint capV=b->point({tipC,fd[i].T[FN],.5f,1.f});
  for(int k=0;k<FU;k++){uint a=fStart+FV*step+k;b->tri(a,a+1,capV,palmM);}

  // Curved convex squoval fingernail plate (-10) hugging the blunt U-shaped fingertip (zero beak/corners!).
  auto nailPt=[&](float a,float f){
   float xn=a*2.f-1.f; // -1..+1 across width
   float xn2=xn*xn;
   float tBase=.802f+.022f*xn2+.006f*xn2*xn2;
   float tTip =.978f-.020f*xn2-.014f*powf(max(0.f,fabsf(xn)),3.5f);
   float t=mix(tBase,tTip,f);
   float endRound=sqrtf(max(.22f,1.f-.78f*sq(S(.74f,1.f,f))));
   float halfW=(.60f+.05f*sinf(f*pi*.82f))*endRound*fd[i].rxBase*size;
   V pos,tang,sd,nm;sampleFinger(i,t,pos,tang,sd,nm);
   float rx0,ry0;fingerRadii(i,t,xn*.62f,-1.f,rx0,ry0);
   // Smooth convex transverse arch (positive across interior, tucked gently into lateral folds!).
   float archH=.00028f*size*(1.f-1.35f*xn2)+.00022f*sinf(pi*f)*size;
   float tipLip=max(0.f,f-.84f)/.16f;
   float lift=max(.00008f*size,ry0+archH-.00032f*size*sq(tipLip));
   float ext=.00022f*sq(tipLip)*size;
   return pos+tang*ext+sd*(xn*halfW)-nm*lift;
  };
  patch(14,10,[&](float a,float f){return nailPt(a,f);},[&](float,float){return nailMat;},false);

  // Delicate flush proximal eponychium cuticle arc (-13) — non-zero tang spread guarantees zNorm=0!
  strip(16,4,[&](float a,float v){
   float fade=sinf(a*pi);
   float fadeTan=.08f+.92f*fade;
   float ang=(a-.5f)*2.10f;
   float s=sinf(ang),c=cosf(ang);
   float tEdge=mix(.848f,.798f,c);
   float halfW=.58f*fd[i].rxBase*size;
   V pos,tang,sd,nm;sampleFinger(i,tEdge,pos,tang,sd,nm);
   float rx0,ry0;fingerRadii(i,tEdge,s*.64f,-.92f,rx0,ry0);
   float lift=sinf(v*pi)*fade*.00024f*size;
   return pos+tang*((v-.45f)*.0012f*fadeTan*size)+sd*(s*halfW)-nm*(ry0*(.97f-.05f*s*s)+lift);
  },cutiMat,false);
 }

 // 4. Three Recessed Interdigital Web Bridges (between fingers 0-1, 1-2, 2-3).
 //    Buried deep inside finger axes so zero dark fin triangles poke out even when widely splayed!
 for(int w=0;w<3;w++){
  patch(12,10,[&](float u,float v){
   float crest=sinf(v*pi);
   float tSide=mix(.00f,.12f,v);
   float tCrest=mix(.020f,.078f,v);
   float sideBlend=S(0.f,1.f,u);
   float archDrop=sinf(u*pi);
   float tCur=mix(tSide,tCrest,archDrop*.58f);
   V pA,tA,sA,nA,pB,tB,sB,nB;
   sampleFinger(w,tCur,pA,tA,sA,nA);
   sampleFinger(w+1,tCur,pB,tB,sB,nB);
   float rxA,ryA,rxB,ryB;
   fingerRadii(w,tCur,-1.f,0.f,rxA,ryA);
   fingerRadii(w+1,tCur,1.f,0.f,rxB,ryB);
   V span=pB-pA;
   V dirA=span-tA*dot(span,tA);dirA=dot(dirA,dirA)>1e-8f?unit(dirA):-sA;
   V dirB=(-span)-tB*dot(-span,tB);dirB=dot(dirB,dirB)>1e-8f?unit(dirB):sB;
   V flankA=pA+dirA*(rxA*.42f);
   V flankB=pB+dirB*(rxB*.42f);
   V mid=mix(flankA,flankB,sideBlend);
   V nAvg=unit(mix(nA,nB,sideBlend));
   V tAvg=unit(mix(tA,tB,sideBlend));
   float thick=mix(.0038f,.0015f,crest*archDrop)*size;
   float zOff=mix(-1.f,1.f,v)*thick;
   float scallop=-.0032f*crest*archDrop*size;
   return mid+tAvg*scallop+nAvg*zOff;
  },[&](float u,float v){return v<.5f?dorsM:palmM;},false);
 }

 // 5. Deeply Anchored Opposable Thumb + First Interdigital Web Saddle + Broad Thumbnail.
 constexpr int TN=28;
 V thPos[TN+1],thT[TN+1],thS[TN+1],thN[TN+1];
 {
  // Thumb metacarpal roots deep inside the sculpted thenar eminence (x=+0.015, y=0.015, z=+0.005).
  float opp=clamp(.28f+thumbOpp+.32f*sat(curl),-.05f,1.05f);
  float tFlex1=.20f+.30f*sat(curl)+.20f*max(0.f,opp-.30f);
  // Subtle natural slight IP extension when waving, soft flexion when clasping shawl.
  float tFlex2=clasp?(.48f+.26f*sat(curl)):(-.06f+.32f*sat(curl)+.16f*thumbOpp);
  // Anchor deeper inside radial/palmar heel so thenar muscle swallows root smoothly (zero plug seam!).
  V thStart=pPalm(.004f,.008f,.003f);
  // Thumb frame rotated into real opposable abduction (~58° palmar-radial facing).
  float yaw=.78f+.14f*spread*(1.f-.35f*sat(curl))-.18f*opp;
  float pitch=.32f+.28f*opp;
  V tAxis0=unit(up*cosf(yaw)+side*sinf(yaw)+normal*sinf(pitch));
  // Thumbnail faces radially outward (~65° twisted from palm dorsal).
  V tLat0=unit(cross(tAxis0,normal*.76f-side*.65f));
  V tNorm0=unit(cross(tLat0,tAxis0));
  if(left)tNorm0=-tNorm0;
  // Wait: verify tNorm0 points toward the palmar pulp side (opposite thumbnail) consistently for both hands.
  if(dot(tNorm0,normal-side*.35f)<0.f){tNorm0=-tNorm0;tLat0=-tLat0;}
  const float thLen=.092f;
  float dt=1.f/TN;
  for(int j=0;j<=TN;j++){
   float v=j*dt;
   float f1=tFlex1*S(.26f,.48f,v);
   float f2=tFlex2*S(.64f,.80f,v);
   float ang=f1+f2;
   // Metacarpal sweeps gracefully out then proximal & distal curve subtly across toward index.
   V baseDir=unit(mix(tAxis0,unit(up*.86f+side*.28f+normal*(.24f+.36f*opp)),S(.0f,.44f,v)));
   V tang=unit(baseDir*cosf(ang)+tNorm0*sinf(ang));
   V nm=unit(tNorm0*cosf(ang)-baseDir*sinf(ang));
   V sd=unit(cross(nm,tang));
   if(dot(sd,tLat0)<0.f)sd=-sd;
   thT[j]=tang;thN[j]=nm;thS[j]=sd;
  }
  thPos[0]=thStart;
  for(int j=1;j<=TN;j++)thPos[j]=thPos[j-1]+(thT[j-1]+thT[j])*(.5f*dt*thLen*size);
 }
 auto sampleThumb=[&](float t,V&pos,V&tang,V&sd,V&nm){
  float ff=clamp(t,0.f,1.f)*TN;
  int j=min(TN-1,int(ff));float fr=ff-j;
  pos=mix(thPos[j],thPos[j+1],fr);
  tang=unit(mix(thT[j],thT[j+1],fr));
  sd=unit(mix(thS[j],thS[j+1],fr));
  nm=unit(mix(thN[j],thN[j+1],fr));
 };
 auto thumbRadii=[&](float t,float sa,float ca,float&rxOut,float&ryOut){
  float tn=clamp(t,0.f,1.f);
  // Smooth tucked root inside the thenar eminence, swelling into thumb heel with zero plug step.
  float rootTuck=.62f+.38f*S(0.f,.24f,tn);
  float thenarRoot=.0052f*bellcurve((tn-.19f)/.21f);
  float base=((.0128f-.0042f*S(.16f,.96f,tn))+thenarRoot)*rootTuck;
  float mcpB=.0010f*bellcurve((tn-.42f)/.08f);
  float waist=-.00065f*bellcurve((tn-.57f)/.08f);
  float ipB=.00088f*bellcurve((tn-.71f)/.065f);
  float backMask=sq(max(0.f,-ca));
  float palmMask=sq(max(0.f,ca));
  float ipRip=(.00020f*sinf((tn-.71f)*170.f)*bellcurve((tn-.71f)/.04f))*backMask;
  float pFold=-.00040f*pinchCrease(tn-.71f,.055f,.32f)*palmMask;
  float pulp=.00125f*bellcurve((tn-.915f)/.085f)*max(0.f,ca);
  float bedSpan=S(.772f,.808f,tn)*(1.f-S(.945f,.990f,tn));
  float bedRec=-.00040f*bedSpan*S(-.35f,-.75f,ca);
  float latFold=.00032f*bedSpan*bellcurve((fabsf(sa)-.66f)/.15f)*S(-.15f,-.60f,ca);
  float epon=.00026f*bellcurve((tn-.782f)/.020f)*S(-.30f,-.72f,ca);
  float tipU=sat((tn-.925f)/.075f);
  float tipRad2=max(.012f,1.f-.96f*tipU*tipU);
  float domeX=powf(tipRad2,.36f);
  float domeY=sqrtf(tipRad2);
  rxOut=max(.00028f,((base+mcpB+waist+ipB)*1.04f+latFold)*domeX*size);
  ryOut=max(.00028f,((base+mcpB+waist+ipB)*.89f+pulp+bedRec+ipRip+pFold+epon)*domeY*size);
 };
 {
  constexpr int TU=24,TV=28;
  uint start=b->pt.size(),step=TU+1;
  for(int j=0;j<=TV;j++)for(int k=0;k<=TU;k++){
   float u=k/float(TU),v=j/float(TV),ang=u*tau;
   float sa=sinf(ang),ca=cosf(ang);
   V pos,tang,sd,nm;sampleThumb(v,pos,tang,sd,nm);
   float rx,ry;thumbRadii(v,sa,ca,rx,ry);
   b->point({pos+sd*(rx*sa)+nm*(ry*ca),O,sat(.5f-.5f*sa),sat(v)});
  }
  auto get=[&](int k,int j){return b->pt[start+j*step+k].p;};
  for(int j=0;j<=TV;j++)for(int k=0;k<=TU;k++){
   uint idx=start+j*step+k;
   V x=get(k==TU?1:k+1,j)-get(k==0?TU-1:k-1,j);
   V y=get(k,min(j+1,TV))-get(k,max(j-1,0));
   V nn=cross(x,y);
   b->pt[idx].n=dot(nn,nn)>1e-14f?unit(nn):thT[TN];
   if(k<TU&&j<TV){
    float um=(k+.5f)/TU,vm=(j+.5f)/TV,cam=cosf(um*tau);
    bool isCut=(vm>.768f&&vm<.798f&&cam<-.48f);
    M mm=isCut?cutiMat:(cam>0.f?palmM:dorsM);
    b->tri(idx,idx+1,idx+step,mm);b->tri(idx+1,idx+1+step,idx+step,mm);
   }
  }
  V tipC(0);for(int k=0;k<TU;k++)tipC+=get(k,TV);
  tipC=tipC*(1.f/float(TU));
  uint capV=b->point({tipC,thT[TN],.5f,1.f});
  for(int k=0;k<TU;k++){uint a=start+TV*step+k;b->tri(a,a+1,capV,palmM);}
 }
 // First interdigital web saddle (thenar web) tucked cleanly inside radial palm & thumb base.
 V idxMcpWorld=pPalm(mcpX[0],mcpY[0],mcpZ[0]);
 patch(14,12,[&](float u,float v){
  float vCrest=sinf(v*pi);
  float tThumb=mix(.30f,.46f,vCrest*.60f+v*.20f);
  float tPalmY=mix(.074f,.056f,v);
  V palmEdge=pPalm(.019f,tPalmY,mix(-.0065f,.0055f,v));
  V pT,tgT,sT,nT;sampleThumb(tThumb,pT,tgT,sT,nT);
  float rxT,ryT;thumbRadii(tThumb,0.f,0.f,rxT,ryT);
  V toIdx=idxMcpWorld-pT;
  V thToIdx=toIdx-tgT*dot(toIdx,tgT);
  thToIdx=dot(thToIdx,thToIdx)>1e-8f?unit(thToIdx):-side;
  V thumbEdge=pT+thToIdx*(rxT*.28f)-nT*(mix(.0030f,-.0030f,v)*size);
  float midDip=sinf(u*pi)*vCrest;
  V web=mix(palmEdge,thumbEdge,u);
  web=web-up*(.0072f*midDip*size)-normal*(mix(.0028f,-.0028f,v)*size*(1.f-.55f*midDip));
  return web;
 },[&](float,float v){return v<.5f?dorsM:palmM;},false);

 // Broad convex squoval thumbnail plate (-10) hugging blunt rounded dorsal thumb tip + flush cuticle arc (-13).
 auto thNailPt=[&](float a,float f){
  float xn=a*2.f-1.f,xn2=xn*xn;
  float tBase=.794f+.024f*xn2+.006f*xn2*xn2;
  float tTip =.974f-.020f*xn2-.014f*powf(max(0.f,fabsf(xn)),3.5f);
  float t=mix(tBase,tTip,f);
  float endRound=sqrtf(max(.22f,1.f-.78f*sq(S(.74f,1.f,f))));
  float halfW=(.60f+.05f*sinf(f*pi*.82f))*endRound*.0092f*size;
  V pos,tang,sd,nm;sampleThumb(t,pos,tang,sd,nm);
  float rx0,ry0;thumbRadii(t,xn*.62f,-1.f,rx0,ry0);
  float archH=.00028f*size*(1.f-1.35f*xn2)+.00022f*sinf(pi*f)*size;
  float tipLip=max(0.f,f-.84f)/.16f;
  float lift=max(.00008f*size,ry0+archH-.00032f*size*sq(tipLip));
  float ext=.00022f*sq(tipLip)*size;
  return pos+tang*ext+sd*(xn*halfW)-nm*lift;
 };
 patch(14,10,[&](float a,float f){return thNailPt(a,f);},[&](float,float){return nailMat;},false);
 strip(16,4,[&](float a,float v){
  float fade=sinf(a*pi);
  float fadeTan=.08f+.92f*fade;
  float ang=(a-.5f)*2.10f;
  float s=sinf(ang),c=cosf(ang);
  float tEdge=mix(.842f,.790f,c);
  float halfW=.58f*.0092f*size;
  V pos,tang,sd,nm;sampleThumb(tEdge,pos,tang,sd,nm);
  float rx0,ry0;thumbRadii(tEdge,s*.64f,-.92f,rx0,ry0);
  float lift=sinf(v*pi)*fade*.00026f*size;
  return pos+tang*((v-.45f)*.0012f*fadeTan*size)+sd*(s*halfW)-nm*(ry0*(.97f-.05f*s*s)+lift);
 },cutiMat,false);
}
V elbowIK(V s,V w,V out,float upper,float forearm){
 V l=w-s;float d=max(.018f,len(l));
 V u=unit(l);V v=unit(out-u*dot(u,out));
 float f=(upper*upper-forearm*forearm+d*d)/(2*d);
 return s+u*f+v*sqrtf(max(0.f,upper*upper-f*f));
}
void arm(V a,V e,V w,V right,M cloth,M derm,bool man){
 V u=unit(e-a),v=unit(w-e);
 V A=unit(cross(right,u)),B=unit(cross(u,A));
 derm.k=FINGERS;
 float scale=man?1.129f:1.f;
 // Continuous arm sections: biceps, elbow crease, brachioradialis bulge, tapering smoothly into flattened wrist
 // tucked slightly inside the carpal collar of hand() so zero gap or horizontal step appears.
 auto top=[&](float t){return mix(a,e,t)+A*(.006f*sinf(t*pi));};
 auto lower=[&](float t){return mix(e,w,t)+unit(cross(v,right))*(.008f*sinf(t*pi));};
 sculpt(top,[&](float t){float r=scale*(.039f+bellcurve((t-.27f)/.41f)*.017f-.004f*t);return V(r,r*.914f);},right,16,18,derm);
 oval(e,W*(.04f*scale),man?derm:M(0x66313b,CLOTH),16,9);
 // Lower forearm tapers flush to wrist dimensions, tucking smoothly inside bangles & palm base.
 {
  constexpr int LS=24,LT=24;
  V eo=lower(0),ev=unit(lower(1)-eo);
  V eRef=unit(cross(right,ev));
  strip(LS,LT,[&](float uf,float vf){
   float t=vf*1.02f;
   V d=unit(lower(t+.003f)-lower(t-.003f)),q=unit(cross(eRef,d)),l=cross(d,q);
   float ang=uf*tau,ca=cosf(ang),sa=sinf(ang);
   float rBase=scale*(.0352f+.0067f*bellcurve((t-.218f)/.249f)-.0156f*S(.16f,.96f,t));
   float flatK=S(.45f,.96f,t);
   float ulnarBump=scale*.0011f*bellcurve((t-.905f)/.055f)*max(0.f,-ca);
   float tuck=1.f-.10f*S(.91f,1.02f,t);
   float rx=(rBase*mix(1.06f,1.07f,flatK)+ulnarBump)*tuck;
   float rz=rBase*mix(.92f,.79f,flatK)*tuck;
   return lower(t)+q*(rx*ca)+l*(rz*sa);
  },derm,true);
 }
 float cuff=man?.676f:.954f;
 patch(28,16,[&](float x,float y){
   float t=mix(-.201f,cuff,y);
   float fold=1.f+.052f*sinf(x*tau*5+y*.72f)+.021f*cosf(tau*(3.24f*y-x*2.2f));
   float r=((man?.066f:.074f)+.003f*sinf(t*11)-.019f*t+.003f*S(.91f,1.f,y))*fold*scale*(.69f+.31f*S(-.214f,-.021f,t));
   return top(t)+A*(r*cosf(x*tau))+B*(r*.953f*sinf(x*tau));
 },[&](float x,float y){return y>.879f?(man?cloth*1.294f:M(0x693036,CLOTH)):cloth;},true);
 if(!man){
   V r=unit(cross(right,v)),n=unit(cross(r,v));
   auto sleevePt=[&](float a,float b){
     // Keep blouse cuff gracefully clear of the 5-bangle Bengali churi stack even at rest!
     float t=-.119f+.805f*b,ang=a*tau;
     float wd=(.054f+.0036f*sinf(4.6f*ang+2.27f*t)-.0110f*t+.0027f*cosf(11.f*t+ang))*(.96f+.046f*sinf(37*b+2.118f*ang));
     return lower(t)+(r*cosf(ang)+n*sinf(ang))*wd;
   };
   patch(30,22,sleevePt,[&](float a,float b){return M(W,SARI,-5);},true);
   // Subtle woven blouse-cuff piping along the forearm hem.
   strand(36,[&](float a){return sleevePt(a,.992f);},.0014f,.0014f,finegold*.78f,6);
 }
 if(!man){
   // Smooth 5-bangle Bengali churi stack alternating burnished gold and deep red lac.
   V r=unit(cross(right,v)),n=unit(cross(r,v));
   for(int j=0;j<5;j++){
    float slide=S(26.511f,27.073f+.065f*j,playhead);
    float settle=.0025f*bellcurve((playhead-27.231f-j*.032f)*14.f);
    float f=(.0138f+j*(.0056f-.00115f*slide)+.0038f*dot(v,Y)+.0028f*slide+settle)/.249f;
    float rad=.0276f+j*.00086f;
    float thick=(j%2==0)?.0021f:.0030f;
    M bm=(j%2==0)?finegold:carmin;
    ring(lower(1-f),r,n,rad,thick,bm,34,10);
   }
 }
}

