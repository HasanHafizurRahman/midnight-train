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
 V up=unit(along),normal=unit(cross(thumbSide,up)),side=unit(cross(up,normal));
 if(left)normal=-normal;
 auto p=[&](float x,float y,float z){return wrist+(side*x+up*y+normal*z)*size;};
 // Taper at the carpus, heel of thumb and metacarpals.
 oval(wrist+up*(.006f*size),W*(.02191f*size),derm,16,9);
 strip(26,16,[&](float u,float v){
  float x=.0204f+.014f*sinf(v*2.21f)+.005f*v;
  float d=.0142f+.0061f*cosf(v*1.63);
  float a=u*tau;
  float f=.0046f*bellcurve((v-.423f)*3.64f)*max(0.f,sinf(a));
  return p((x+f)*sinf(a),v*(.0873f+.0061f*sinf(a)),.0039f*v*v+d*cosf(a)+f+.0042f*curl*v*v);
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
   auto radius=[&](float t){float d=(.01033f-.00372f*t+.0009f*bellcurve((t-.461f)/.09f)+.0005f*bellcurve((t-.763f)/.08f))*thick*size;return V(d,d*.928);};
   sculpt(at,radius,side,14,9,derm);
   oval(at(.052f),W*radius(.052f).x,derm,9,7);
   oval(at(.992),W*radius(.989f).x,derm,9,7);
   V fingernail=unit(normal*cosf(d2)-up*sinf(d2));
   strip(10,6,[&](float a,float f){
    float v=.922f+.071f*cosf(tau*a)*f;
    return at(v)+side*(.0052f*sinf(tau*a)*f*size*thick)-fingernail*(radius(v).y*(1.095f-.211f*sq(sinf(tau*a)*f)));
   },M(mix(derm.col,rgb(0xcd896e),.458f),FINGERS),true);
   // Soft wrinkles at the proximal and distal interphalangeal joints.
   for(float t:{.471f,.762f}){
    V k=unit(at(t+.02)-at(t-.02)),q=unit(cross(side,k));
    strand(5,[&](float v){float a=(v-.5f)*1.58f;return at(t)+side*(sinf(a)*radius(t).x)-q*(cosf(a)*radius(t).y*1.039f);},.00033,.00025,derm*.713f,4);
   }
 }
 if(left){
   for(int j=0;j<3;j++){
    // Palmar creases in the posed hand.
    strand(12,[&](float u){
      float x=(-.512f+u)*.056f;
      float y=.066f-.014f*j+.006f*sinf(u*3.41f+j*1.96f);
      float k=y/.0873f,Sx=x/(.0204f+.014f*sinf(k*2.21f)+.005f*k);
      float d=.0142f+.0061f*cosf(k*1.63f);
      return p(x,y,.0039f*k*k+d*sqrtf(sat(1.f-Sx*Sx))+.0042f*curl*k*k+.00042f);
    },.00037f,.000148f,derm*.644f,4);
   }
 }
 auto pt=[&](float v){return p(.017+.048f*v-.056f*v*v*curl,.021+.066f*v,.003+.022f*v+.024f*curl*v);};
 sculpt(pt,[&](float v){float r=(.0187f-.0109*v+.0012f*bellcurve((v-.628f)/.109f))*size;return V(r,r*.849f);},side,10,9,derm);
 oval(pt(1),W*(size*.00847f),derm,10,7);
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
 sculpt(top,[&](float t){float r=scale*(.039+bellcurve((t-.27)/.41)*.017-.004*t);return V(r,r*.914);},right,12,13,derm);
 oval(e,W*(.04*scale),man?derm:M(0x66313b,CLOTH),12,7);
 sculpt(lower,[&](float t){float r=scale*(.035+.0067*bellcurve((t-.218)/.249)-.0136*S(.182,1,t));return V(r*1.09,r*.924);},right,14,16,derm);
 float cuff=man?.676f:.954f;
 patch(22,14,[&](float x,float y){
   float t=mix(-.201f,cuff,y);
   float fold=1+.052f*sinf(x*tau*5+y*.72f)+.021*cosf(tau*(3.24*y-x*2.2));
   float r=((man?.066f:.074f)+.003f*sinf(t*11)-.019f*t+.003f*S(.91,1,y))*fold*scale*(.69f+.31f*S(-.214f,-.021f,t));
   return top(t)+A*(r*cosf(x*tau))+B*(r*.953f*sinf(x*tau));
 },[&](float x,float y){return y>.879?(man?cloth*1.294:M(0x693036,CLOTH)):cloth;},true);
 if(!man){
   V r=unit(cross(right,v)),n=unit(cross(r,v));
   patch(24,19,[&](float a,float b){
     float t=-.119f+.905f*b,ang=a*tau;
     float w=(.055f+.0038f*sinf(4.6f*ang+2.27f*t)-.0111f*t+.0029f*cosf(11.f*t+ang))*(.96f+.049f*sinf(37*b+2.118f*ang));
     return lower(t)+(r*cosf(ang)+n*sinf(ang))*w;
   },[&](float a,float b){return M(W,SARI,-5);},true);
 }
 if(!man){
   V r=unit(cross(right,v)),n=unit(cross(r,v));
   for(int j=0;j<3;j++){
    float slide=S(26.511f,27.073f+.081f*j,playhead);
    float settle=.003f*bellcurve((playhead-27.231f-j*.037f)*14.f);
    float f=(.0177f+j*(.0081f-.00175f*slide)+.004f*dot(v,Y)+.003f*slide+settle)/.249f;
    ring(lower(1-f),r,n,.028f+j*.00092f,j%3?.0027:.0039,j==1?carmin:finegold,17,5);
   }
 }
}

