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
// Skin across the heel of the thumb, four independently bending fingers and tapered wrist.
void hand(V wrist,V along,V thumbSide,float curl,float spread,M derm,float size,bool clasp=false,bool left=false){
 derm.k=FINGERS;
 M nailMat(mix(derm.col,rgb(0xd4967d),.48f),FINGERS,-10);
 V up=unit(along),normal=unit(cross(thumbSide,up)),side=unit(cross(up,normal));
 if(left)normal=-normal;
 auto p=[&](float x,float y,float z){return wrist+(side*x+up*y+normal*z)*size;};
 // Taper at the carpus, heel of thumb (thenar eminence), dorsal tendons & MCP knuckles.
   oval(wrist+up*(.004f*size),V(.0232f,.0195f,.0170f)*size,derm,18,10);
 strip(34,22,[&](float u,float v){
  // Taper softly at the wrist (v->0) and round gently into the knuckles (v->1) so there are no hard steps.
  float wristBlend=.88f+.12f*S(0.f,.18f,v);
  float topRound=1.f-.14f*sq(S(.84f,1.f,v));
  float x=(.0230f+.0115f*sinf(v*2.18f)+.0045f*v)*wristBlend*topRound;
  float d=(.0156f+.0048f*cosf(v*1.58f))*(.94f+.06f*wristBlend)*topRound;
  float a=u*tau;
  float sa=sinf(a),ca=cosf(a);
  float f=.0048f*bellcurve((v-.423f)*3.64f)*max(0.f,sa);
  // Subtle dorsal extensor tendons & four MCP knuckle domes across the back of the hand (ca < 0).
  float backMask=sq(max(0.f,-ca));
  float knuckleRow=bellcurve((v-.90f)/.085f)*backMask;
  float tendonRow=S(.18f,.88f,v)*(1.f-S(.88f,1.02f,v))*backMask;
  float knuckle=0,tendon=0;
  float px=x*sa;
  for(int i=0;i<4;i++){
    float kx=(1.5f-i)*.01797f;
    float g=bellcurve((px-kx)/.0065f);
    knuckle+=.0018f*g*knuckleRow;
    tendon+=.00088f*bellcurve((px-kx*(.62f+.38f*v))/.0042f)*tendonRow;
  }
  // Gently sculpted thenar eminence pad on the palm side.
  float thenar=.0034f*bellcurve((v-.36f)/.24f)*bellcurve((sa-.58f)/.44f)*max(0.f,ca);
  float off=knuckle+tendon;
  return p((x+f)*sa,v*(.0873f+.0061f*sa),.0039f*v*v+(d+off)*ca+f+thenar+.0042f*curl*v*v-off*.35f*backMask);
 },derm,true);
 for(int i=0;i<4;i++){
   float turn=(i==0?.011f:i==1?.003f:i==2?-.004f:-.0118f);
   float length=(i==0?.074:i==1?.081:i==2?.075:.061);
   float x=(1.5-i)*.01797f;
   float bend=clamp(curl*(1+i*.052f)+.029f*(i-1)+.012f*sinf(4.731f*sec+i*.736f),.016f,1.13f);
   if(left)bend+=.047f*i+.019f*cosf(sec*4.3f+.61f*i);
   float d0=(clasp?.58f:.36f)*bend+.072f;
   if(left)d0+=.017f*i;
   float d1=d0+1.518f*bend+.033f, d2=d1+.886f*bend+.050f;
   auto at=[&](float v){
    float a=min(v,.461f),b=clamp(v-.461f,0.f,.31f),c=max(0.f,v-.771f);
    float u=a*cosf(d0)+b*cosf(d1)+c*cosf(d2),k=a*sinf(d0)+b*sinf(d1)+c*sinf(d2);
    return p(x+turn*spread*v,.0781f+.0021f*(1.f-i)+length*u,.0042f+.0044f*curl+length*k);
   };
   float thick=1.f-.042f*i;
   auto radius=[&](float t){
     float pad=.00065f*bellcurve((t-.885f)/.09f);
     float d=(.01033f-.00368f*t+.00095f*bellcurve((t-.461f)/.088f)+.00055f*bellcurve((t-.763f)/.078f)+pad)*thick*size;
     return V(d,d*.924f);
   };
   sculpt(at,radius,side,16,11,derm);
   oval(at(.052f),W*radius(.052f).x,derm,10,7);
   oval(at(.992),W*radius(.989f).x,derm,10,7);
   // Subtle glossy curved almond/squoval fingernail plate tucked cleanly on dorsal finger tip.
   V fingernail=unit(normal*cosf(d2)-up*sinf(d2));
   strip(12,7,[&](float a,float f){
    float widthCurve=sqrtf(max(.01f,sinf(pi*clamp(f*.86f+.08f,0.f,1.f))));
    float arch=cosf((a-.5f)*1.42f);
    float v=.815f+.142f*f;
    return at(v)+side*((a-.5f)*.0098f*widthCurve*size*thick)-fingernail*(radius(v).y*(.97f+.08f*arch));
   },nailMat,false);
   // Soft cuticle collar along the base of the nail.
   strand(7,[&](float a){
    float v=.815f-.010f*sinf(a*pi);
    return at(v)+side*((a-.5f)*.0088f*size*thick)-fingernail*(radius(v).y*.98f);
   },.00038f*size,.00038f*size,derm*.74f,4);
   // Soft wrinkles at the proximal and distal interphalangeal joints.
   for(float t:{.471f,.762f}){
    V k=unit(at(t+.02)-at(t-.02)),q=unit(cross(side,k));
    strand(6,[&](float v){float a=(v-.5f)*1.50f;return at(t)+side*(sinf(a)*radius(t).x)-q*(cosf(a)*radius(t).y*1.025f);},.00024f,.00018f,derm*.81f,4);
   }
 }
 // Delicate palmar creases seated cleanly on the palm surface (including thenar offset).
 for(int j=0;j<3;j++){
  strand(14,[&](float u){
    float x=(-.48f+u)*(.052f-.006f*j);
    float y=.068f-.015f*j+.0055f*sinf(u*3.2f+j*1.85f);
    float k=y/.0873f;
    float xRad=.0230f+.0115f*sinf(k*2.18f)+.0045f*k;
    float Sx=clamp(x/xRad,-.96f,.96f);
    float ca=sqrtf(sat(1.f-Sx*Sx));
    float d=.0156f+.0048f*cosf(k*1.58f);
    float thenar=.0034f*bellcurve((k-.36f)/.24f)*bellcurve((Sx-.58f)/.44f)*ca;
    return p(x,y,.0039f*k*k+d*ca+thenar+.0042f*curl*k*k+.00038f);
  },left?.00030f:.00022f,left?.00012f:.00010f,derm*(left?.72f:.80f),4);
 }
 auto pt=[&](float v){return p(.011f+.053f*v-.056f*v*v*curl,.017f+.069f*v,.0005f+.023f*v+.024f*curl*v);};
 auto trad=[&](float v){
   float baseTuck=.86f+.14f*S(0.f,.18f,v);
   float thenar=.0036f*bellcurve((v-.16f)/.22f);
   float r=(.0189f-.0106f*v+thenar+.0013f*bellcurve((v-.628f)/.105f))*baseTuck*size;
   return V(r,r*.856f);
 };
 sculpt(pt,trad,side,14,11,derm);
 oval(pt(1),W*(size*.00847f),derm,10,7);
 // Thumbnail plate and subtle interphalangeal crease.
 V tDir=unit(pt(.98f)-pt(.82f)),tSide=unit(cross(tDir,normal)),tBack=unit(cross(tSide,tDir));
 strip(10,6,[&](float a,float f){
  float wc=sqrtf(max(.01f,sinf(pi*clamp(f*.86f+.08f,0.f,1.f))));
  float arch=cosf((a-.5f)*1.38f);
  float v=.77f+.205f*f;
  return pt(v)+tSide*((a-.5f)*.0118f*wc*size)-tBack*(trad(v).y*(.98f+.12f*arch));
 },nailMat,false);
 strand(6,[&](float v){float a=(v-.5f)*1.45f;return pt(.61f)+tSide*(sinf(a)*trad(.61f).x)-tBack*(cosf(a)*trad(.61f).y*1.02f);},.00024f,.00018f,derm*.81f,4);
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
 // Continuous arm sections. Guided biceps, elbow crease, lateral forearm bulge, narrowing wrist.
 auto top=[&](float t){return mix(a,e,t)+A*(.006*sinf(t*pi));};
 auto lower=[&](float t){return mix(e,w,t)+unit(cross(v,right))*(.008*sinf(t*pi));};
 sculpt(top,[&](float t){float r=scale*(.039+bellcurve((t-.27)/.41)*.017-.004*t);return V(r,r*.914);},right,16,18,derm);
 oval(e,W*(.04*scale),man?derm:M(0x66313b,CLOTH),16,9);
 sculpt(lower,[&](float t){float r=scale*(.035+.0067*bellcurve((t-.218)/.249)-.0136*S(.182,1,t));return V(r*1.09,r*.924);},right,18,20,derm);
 float cuff=man?.676f:.954f;
 patch(28,16,[&](float x,float y){
   float t=mix(-.201f,cuff,y);
   float fold=1+.052f*sinf(x*tau*5+y*.72f)+.021*cosf(tau*(3.24*y-x*2.2));
   float r=((man?.066f:.074f)+.003f*sinf(t*11)-.019f*t+.003f*S(.91,1,y))*fold*scale*(.69f+.31f*S(-.214f,-.021f,t));
   return top(t)+A*(r*cosf(x*tau))+B*(r*.953f*sinf(x*tau));
 },[&](float x,float y){return y>.879?(man?cloth*1.294:M(0x693036,CLOTH)):cloth;},true);
 if(!man){
   V r=unit(cross(right,v)),n=unit(cross(r,v));
   auto sleevePt=[&](float a,float b){
     float t=-.119f+.905f*b,ang=a*tau;
     float wd=(.055f+.0038f*sinf(4.6f*ang+2.27f*t)-.0111f*t+.0029f*cosf(11.f*t+ang))*(.96f+.049f*sinf(37*b+2.118f*ang));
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

