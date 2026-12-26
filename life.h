#pragma once
#include "weather.h"
const M ink(0x161415,CLOTH),skin(0x844527,SKIN),cocoa(0x39201a,SKIN),cotton(0xc5b69a,CLOTH),madder(0x90191b,CLOTH),jade(0x105252,CLOTH),jute(0xb48148,CLOTH),brass(0xffbb43,COPPER);
void suitcase(V p,float w,float h,float d,M m){
 box(p+Y*(h*.5f),V(w,h,d),m);
 for(int i:{1,-1}){
  box(p+V(w*.309*i,.501*h,0),V(w*.068,h*1.022,d*1.033),ink);
  for(int l:{1,-1}){
   box(p+V(w*.307*i,.601*h,d*.514*l),V(w*.08,h*.096,.015),bronze);
   rod(p+V(w*.488*i,0,d*.484*l),p+V(w*.488*i,h,d*.484*l),.014,ink,6);
  }
  rod(p+V(w*.149*i,h,0),p+V(w*.149*i,h+.054,0),.012,ink,6);
 }
 rod(p+V(-w*.149,h+.055,0),p+V(w*.149,h+.055,0),.015,rubber,6);
}
void props(){
 b=&station;state=4419;
 for(int j=0;j<6;j++){
  V p(R(3.18,7.864),pl,R(-57,46));if((p.z>-.9&&p.z<17)||(p.z<-1&&p.z>-4))continue;
  if(j%3==0)suitcase(p,.514,.328,.232,j%2?madder:wood);
  else{
   oval(p+Y*.243,{.24,.277,.251},jute*R(.37,.762),8,6,.114);
   rod(p+Y*.45,p+Y*.591,.041,jute*.54,9,.073);
   for(int i:{1,-1})ring(p+Y*(.25+i*.089),X,Z,.239,.011,wood,14,4);
  }
 }
 // Worn leather cases and wicker baskets at the board
 suitcase({5.801,pl,2.754},.678,.398,.298,M(0x5f3021,TIMBER));
 suitcase({5.831,pl+.407,2.769},.496,.284,.248,jade);
 V p={5.115,pl,2.715};
 rod(p,p+Y*.374,.184,M(0x784421,TIMBER),26,.253);
 for(int j=0;j<21;j++)ring(p+Y*(j*.0187),X,Z,.18+.071*j/20,.009,jute*R(.35,.795),24,4);
 for(int j=0;j<25;j++){
  V a=rot(X,tau*j/25);
  rod(p+a*.193,p+a*.26+Y*.378,.006,jute*.87,5);
  oval(p+a*R(0,.212)+Y*R(.365,.412),{.052,.052,.056},M(j%3?0x748137:0xa86525,CRUST),7,4,.114);
 }
 for(int i=0;i<62;i++){
  V a(R(1.781,2.924),pl+.002,R(-27,19)),v=rot(X,R(0,tau));
  V d=unit(cross(Y,v));
  quad(a+.053f*v,a+.034f*d+Y*.003,a-.076f*v+Y*.006,a-.026f*d,M(i%3?0x75542e:0x4c4c24,CLOTH));
 }
 for(int k=0;k<=5;k++){
  float z=k*13.6+1.46;
  for(int j=0;j<4;j++){
   V p(3.242+.063*j,5.067,z);
   cable(p,p+Z*13.6,.26f+R(.18,.657),.012,ebony,15);
  }
 }
}
V clockP(6.027,3.871,3.56);
void clockface(){
 V p=clockP;
 for(int j:{1,-1}){
  rod(p+V(j*.206,.34,0),p+V(j*.206,1.43f,0),.016,iron,8);
  rod(p+V(j*.206,.41,0),p+V(j*.206,.46,0),.026,smoke,10);
  rod(p+V(j*.206,1.34f,0),p+V(j*.206,1.40f,0),.032,smoke,10);
 }
 rod(p-Z*.158,p+Z*.059,.462,wrought,64);
 ring(p+Z*.048,X,Y,.422,.042,M(0x6c4c2a,IRON),72,12);
 ring(p+Z*.066,X,Y,.434,.008,M(0x3f2e1d,DIFF),72,8);
 ring(p+Z*.077,X,Y,.401,.013,smoke,64,10);
 ring(p+Z*.0775,X,Y,.392,.004,M(0x231e19,DIFF),72,6);
 int idx=sec<24?23:24;
 for(int i=0;i<60;i++){
  V v=rot(X,tau*i/60),w=rot(X,tau*(i+1)/60);v.y=v.z;v.z=0;w.y=w.z;w.z=0;
  uint k=b->point({p+Z*.076,O,.5,.5});
  for(V a:{v,w})b->point({p+a*.399+Z*.076,O,.5f+.5f*a.x,.5f-.5f*a.y});
  b->tri(k,k+1,k+2,M(W*1.076,SIGN,idx));
 }
 // Raised forged-iron hour/minute hands aligned with decals 23/24 (01:41 / 01:44)
 // so close-ups gain crisp relief and bezel glint without double-hand ghosting.
 float mHand=sec<24?41.f:44.f;
 float aHr=(5.f+mHand/12.f)*tau/60.f,aMn=mHand*tau/60.f;
 M handIron(0x14171c,IRON);
 auto flatHand=[&](float ang,float tail,float tip,float w,float zOff){
  V dir=Y*cosf(ang)+X*sinf(ang),perp=Y*(-sinf(ang))+X*cosf(ang);
  block(p+Z*zOff+dir*((tip-tail)*.5f),dir*(tip+tail),perp*w,Z*.0035f,handIron);
 };
 flatHand(aHr,.048f,.198f,.027f,.080f);
 flatHand(aMn,.048f,.306f,.017f,.085f);
 float a=(playhead+1.72f)*tau/60.f;
 V ax=Y*cosf(a)+X*sinf(a);
 rod(p+Z*.093f-ax*.078f,p+Z*.093f+ax*.356f,.0055f,ruby,10);
 rod(p+Z*.091f-ax*.058f,p+Z*.096f-ax*.058f,.016f,ruby,16);
 rod(p+Z*.082f,p+Z*.105f,.024f,smoke,20);
 rod(p+Z*.105f,p+Z*.111f,.010f,bronze*.88f,16);
}
// Forward-declare Round-5B-verified hero hand() from anatomy.h at GLOBAL scope (defined later in film.cpp).
void hand(V wrist,V along,V thumbSide,float curl,float spread,M derm,float size,bool clasp,bool left,float waveCascade,V wristDir,float f0,float f1,float f2,float f3,float thumbOpp);
// Hero-grade procedural extras isolated in namespace ex (life.h is included before anatomy.h).
namespace ex{
struct Basis{
 V H,U,F;
 V operator()(float x,float y,float z)const{return H*x+U*y+F*z;}
 Basis(V d,float pitch=0,float bank=0){
  d=unit(d);V right=unit(cross(d,Y)),up=unit(cross(right,d));
  F=d*cosf(pitch)+up*sinf(pitch);up=unit(cross(right,F));
  U=up*cosf(bank)-right*sinf(bank);H=right*cosf(bank)+up*sinf(bank);
 }
};
inline float bell(float v){return expf(-v*v);}
inline V bez(V a,V c,V e,float t){return a*sq(1.f-t)+c*(2.f*t*(1.f-t))+e*sq(t);}
inline float smin(float a,float c,float k){float kk=max(k,1e-6f),h=max(kk-fabsf(a-c),0.f)/kk;return min(a,c)-h*h*kk*.25f;}
// Volume-conserving pinch crease (glsl-studies sculpt/lib/27_pinch_crease.glsl).
inline float pinch(float x,float w,float ridge,float env,float sharp){
 if(fabsf(x)>=w)return 0.f;float u=x/w,v=fabsf(u),a=1.f-u*u,c=1.f-v;
 return ridge*env*mix(a*a*(1.f-7.f*u*u),c*c*(1.f-4.f*v),sharp);
}
// Single-phase C1 cloth pleats (glsl-studies sculpt/lib/20_wrinkle.glsl).
inline float pleat(float psi,float a,float sharp){
 float u=fract(psi+.5f)-.5f,v=fabsf(u);
 float p=(v>=a)?(.5f+.5f*cosf(pi*(v-a)/max(.5f-a,1e-4f)))
               :(1.f-.5f*(a*a/max((.5f-a)*(.5f-a),1e-4f))*(1.f-cosf(pi*(a-v)/max(a,1e-4f))));
 float om=1.f-p;return p+(2.f*sharp)*p*om*om;
}
// Ribbed knit wales (glsl-studies textiles/lib/13_corduroy.glsl): returns (crown, ribAO).
inline pair<float,float> knitWales(float u,float ribs){
 float qu=fract(u*ribs+.5f)-.5f,sd=clamp(qu/.42f,-1.f,1.f),cr=sqrtf(max(0.f,1.f-sd*sd));
 return {cr,.77f+.20f*cr};
}
// Damped spring-harmonic winter gust (glsl-studies common/wind.glsl).
inline V windGust(float t,float per,float inten,float flPh){
 auto wH=[](float ph,float n){float r=n/3.35f,re=1.f-r*r,lo=.48f*r;return (re*cosf(n*ph)+lo*sinf(n*ph))/max(re*re+lo*lo,1e-6f);};
 float ph=tau*fract(t/per),g=.5f-.5f*cosf(ph);g*=g;g*=g;
 float bend=(35.f-56.f*wH(ph,1.f)+28.f*wH(ph,2.f)-8.f*wH(ph,3.f)+wH(ph,4.f))/128.f;
 float ld=sat(inten)*g,fl=S(.18f,.76f,ld);
 return V(sat(inten)*bend,.16f*ld+.43f*fl*sinf(8.f*ph+flPh-.55f),fl*sinf(8.f*ph+flPh-1.18f));
}
inline V elbowIK(V sh,V wr,V pole,float L1,float L2){
 V d=wr-sh;float L=len(d);
 if(L<1e-4f)return sh+unit(pole)*L1;
 float lc=clamp(L,fabsf(L1-L2)+.003f,L1+L2-.003f);
 V ax=d/L;float a=(L1*L1-L2*L2+lc*lc)/(2.f*lc),h=sqrtf(max(0.f,L1*L1-a*a));
 V p=pole-ax*dot(pole,ax);if(dot(p,p)<1e-6f)p=cross(ax,fabsf(ax.y)>.9f?X:Y);
 return sh+ax*a+unit(p)*h;
}
template<int N>inline float profile(const float (&tab)[N][5],float t,int c){
 t=clamp(t,tab[0][0],tab[N-1][0]);int i=0;while(i<N-2&&tab[i+1][0]<t)i++;
 int l=max(0,i-1),h=min(N-1,i+2);float k=tab[i+1][0]-tab[i][0],u=(t-tab[i][0])/k,g=1.f-u;
 float v=tab[i][c],w=tab[i+1][c],a=(w-tab[l][c])*k/(tab[i+1][0]-tab[l][0]),cc=(tab[h][c]-v)*k/(tab[h][0]-tab[i][0]);
 return v+(w-v)*u*u*(3.f-2.f*u)+a*u*g*g-cc*g*u*u;
}
template<class P,class C>inline void patch(int n,int rows,P p,C m,bool wrap=false){
 uint start=b->pt.size();int step=n+1;
 for(int j=0;j<=rows;j++)for(int i=0;i<=n;i++)b->point({p(i/float(n),j/float(rows)),O,i/float(n),j/float(rows)});
 auto gp=[&](int i,int j){return b->pt[start+j*step+i].p;};
 for(int j=0;j<=rows;j++)for(int i=0;i<=n;i++){
  uint k=start+j*step+i;
  V x=gp(i==n?(wrap?1:n):i+1,j)-gp(i==0?(wrap?n-1:0):i-1,j);
  V y=gp(i,min(j+1,rows))-gp(i,max(j-1,0));
  b->pt[k].n=unit(cross(x,y));
  if(i<n&&j<rows){M a=m((i+.5f)/n,(j+.5f)/rows);b->tri(k,k+1,k+step,a);b->tri(k+1,k+1+step,k+step,a);}
 }
}
template<class P>inline void strip(int n,int rows,P p,M m,bool wrap=false){
 patch(n,rows,p,[&](float,float){return m;},wrap);
}
template<class P>inline void strand(int n,P path,float r,float r2,M m,int k=4){
 V last=path(0.f);
 for(int j=1;j<=n;j++){float t=j/float(n);V v=path(t);rod(last,v,mix(r,r2,(j-1.f)/n),m,k,mix(r,r2,t),false);last=v;}
}
// Shared skull contour (exact match for head, tupi & temple hair -> zero poke-through!).
inline V exHeadSurf(V h,Basis B,float scale,float a,float y,float extra){
 const float skull[][5]={
  {-111,8,74,64,1.03},{-108,21,87,41,.99},{-100,34,94,16,.95},
  {-90,45,98,1,.90},{-78,53,95,-14,.86},{-65,60,97,-39,.84},
  {-52,64,97,-63,.83},{-36,67,94,-88,.83},{-19,71,93,-102,.82},
  {0,71,91,-107,.84},{15,72,95,-108,.88},{29,72,95,-108,.89},
  {48,74,90,-105,.93},{65,71,82,-98,.97},{82,64,71,-89,1},
  {100,48,53,-67,1},{113,26,27,-40,1},{118,.02,-7,-7,1}};
 float s=sinf(a),c=cosf(a);
 float br=profile(skull,y,1),hi=profile(skull,y,2),lo=profile(skull,y,3);
 float x=(br+extra)*s;
 float z=.5f*(hi+lo)+(.5f*(hi-lo)+extra)*copysignf(powf(max(fabsf(c),1e-5f),profile(skull,y,4)),c);
 float ax=fabsf(x);
 x*=1.f+.042f*bell((y+76.f)/19.f)*S(22.f,48.f,ax);
 if(c>0.f&&extra<2.f){
  float sock=bell((ax-31.f)/20.f),tip=bell((y+30.f)/9.4f);
  float alae=bell((ax-11.8f)/6.0f)*bell((y+32.f)/6.0f);
  float mouth=bell((y+56.f)/16.5f)*bell(x/24.f),cheek=bell((ax-40.f)/20.f)*bell((y+20.f)/15.f);
  float subMalar=bell((ax-42.f)/13.f)*bell((y+44.f)/13.f);
  float naso=pinch((ax-18.8f+.46f*(y+38.f)),5.8f,-2.8f,bell((y+46.f)/16.f),.35f);
  float phil=bell((y+45.f)/5.4f),chin=bell((y+89.f)/10.8f)*bell(ax/18.f);
  float browWrinkle=pinch(y-34.f+.0016f*x*x,3.2f,-.75f,bell(ax/30.f),.3f)+pinch(y-44.f,2.8f,-.45f,bell(ax/24.f),.3f);
  z-=sock*(6.8f*bell(y/10.5f)+1.4f*bell((y+11.f)/3.8f));
  z+=sock*4.0f*bell((y-14.f)/8.0f);
  z+=4.0f*cheek-1.3f*subMalar+mouth*5.2f+chin*4.2f+naso+browWrinkle;
  z+=phil*(1.6f*bell((ax-3.4f)/1.7f)-.95f*bell(x/2.1f));
  z+=1.08f*(13.0f*bell((y+13.f)/20.5f)+14.2f*tip)*bell(x/(8.1f+tip*2.7f));
  z+=alae*7.8f+tip*2.3f*bell(x/16.2f)-bell((y+75.f)/4.6f)*2.4f*bell(x/13.5f);
  z+=3.4f*bell((y+7.f)/18.f)*bell(x/9.0f);
  z+=pinch(y-19.f,7.f,.70f,bell(ax/32.f)*S(2.f,10.f,ax),.3f);
 }
 return h+B(x*1.025f,y+extra*max(-.6f,y*.0085f),z)*(.001f*scale);
}
// Hero-grade sculpted South Asian male head/face (56x40 loft) using safe FINGERS (-1) skin + vertex AO.
// Closed resting eyes w/ lashes, stratified brows, aquiline nose, lips, mustache, fine stubble, solid multi-layer ears.
inline void sculptHead(V h,Basis B,V neckBase,V baseSkin,float scale,uint seed){
 V H=B.H,U=B.U,D=B.F;
 const float skull[][5]={
  {-111,8,74,64,1.03},{-108,21,87,41,.99},{-100,34,94,16,.95},
  {-90,45,98,1,.90},{-78,53,95,-14,.86},{-65,60,97,-39,.84},
  {-52,64,97,-63,.83},{-36,67,94,-88,.83},{-19,71,93,-102,.82},
  {0,71,91,-107,.84},{15,72,95,-108,.88},{29,72,95,-108,.89},
  {48,74,90,-105,.93},{65,71,82,-98,.97},{82,64,71,-89,1},
  {100,48,53,-67,1},{113,26,27,-40,1},{118,.02,-7,-7,1}};
 auto loc=[&](float x,float y,float z){return h+B(x*1.025f,y,z)*(.001f*scale);};
 auto get=[&](float a,float y,float extra){return exHeadSurf(h,B,scale,a,y,extra);};
 auto at=[&](float x,float y,float lift=0.f){return get(asinf(clamp(x/profile(skull,y,1),-.998f,.998f)),y,0.f)+D*(.001f*lift);};
 // Continuous 56x40 head/face loft with orbital/brow/nasolabial/philtrum/forehead/submental AO + cheek warmth.
 patch(56,40,[&](float u,float v){
  float s=u*2.f-1.f;return get(pi*s*(.34f+.66f*s*s),-111.f+228.9f*v,0.f);
 },[&](float u,float v){
  float s=u*2.f-1.f,ang=pi*s*(.34f+.66f*s*s),y=-111.f+228.9f*v;
  float ax=fabsf(sinf(ang))*profile(skull,y,1),c=cosf(ang),front=S(-.05f,.35f,c);
  float sock=bell((ax-31.f)/18.f)*bell((y-1.f)/10.f)*front;
  float underBrow=bell((ax-31.f)/18.f)*bell((y-9.f)/4.5f)*front;
  float underNose=bell(ax/13.5f)*bell((y+37.f)/3.8f)*front;
  float naso=bell((ax-18.8f+.46f*(y+38.f))/3.4f)*bell((y+47.f)/14.f)*front;
  float phil=bell(ax/4.2f)*bell((y+45.f)/4.5f)*front;
  float underLip=bell(ax/17.f)*bell((y+69.f)/5.f)*front;
  float fhLine=(bell((y-34.f)/1.8f)+.65f*bell((y-44.f)/1.6f))*bell(ax/28.f)*front;
  float subJaw=S(-78.f,-108.f,y),temple=S(42.f,68.f,ax)*S(6.f,45.f,y)*front;
  float ao=clamp(1.f-.30f*sock-.15f*underBrow-.30f*underNose-.18f*naso-.12f*phil-.22f*underLip-.10f*fhLine-.28f*subJaw-.14f*temple,.46f,1.f);
  float apple=bell((ax-37.f)/17.f)*bell((y+22.f)/13.f)*front;
  float noseT=bell(ax/8.5f)*bell((y+30.f)/7.f)*front;
  V col=baseSkin*V(1.f+.11f*apple+.10f*noseT,1.f-.06f*apple-.06f*noseT,1.f-.09f*apple-.09f*noseT);
  // Subtle follicular jaw/chin shadow underneath fine directional stubble tufts.
  float jawMask=S(54.f,18.f,ax)*S(-40.f,-64.f,y)*S(-108.f,-92.f,y)*front;
  float stip=.70f+.30f*rnm(uint(u*240)*97u+uint(v*240)*193u+seed);
  col=mix(col,rgb(0x231712),jawMask*.38f*stip);
  return M(col*ao,FINGERS,-1);
 },true);
 // Tiny recessed soft dark-brown nostril pits.
 for(int i:{-1,1})oval(at(i*6.5f,-36.0f,2.3f),{.0023f,.0014f,.0020f},M(0x361b14,DIFF),6,3);
 // Sculpted tapered neck with sternocleidomastoid ridges & suprasternal hollow.
 patch(28,14,[&](float u,float f){
  float a=tau*u,co=cosf(a),si=sinf(a);
  float ridge=.0028f*bell((fabsf(si)-(.44f+.42f*f))/.16f)*max(co,0.f);
  float hollow=-.0032f*bell(f/.25f)*bell(si/.25f)*max(co,0.f);
  float rx=(.054f+.013f*sq(1.f-f)+ridge)*scale,rz=(.056f+.016f*sq(1.f-f)+hollow)*scale;
  return mix(neckBase,h-U*(.072f*scale)-D*(.012f*scale),f)+H*(si*rx)+D*(co*rz);
 },[&](float u,float f){
  float co=cosf(tau*u),ao=clamp(.68f+.22f*f+.10f*max(co,0.f)-(f>.72f?.18f*(f-.72f)/.28f:0.f),.50f,1.f);
  return M(baseSkin*ao,FINGERS,-1);
 },true);
 // Multi-layered solid ears: outer helix rim, antihelix ridge, recessed concha bowl, tragus & soft earlobe.
 for(int i:{-1,1}){
  patch(18,14,[&](float u,float v){
   float a=tau*u,sa=sinf(a),ca=cosf(a);
   float env=.65f+.35f*sinf(v*pi);
   float lobe=bell((v-.10f)/.12f)*.004f;
   float cup=bell((v-.50f)/.24f)*max(0.f,ca);
   float antiH=bell((v-.56f)/.22f)*bell((a-.7f)/.35f)*.0028f;
   float rx=(.0105f*env+antiH-.0040f*cup+lobe*.5f)*scale;
   float ry=.030f*scale,rz=(.0165f*env+lobe)*scale;
   float ey=-5.f+40.f*(v-.5f),ez=-14.f+4.f*v;
   return loc(i*69.f,ey,ez)+H*(sa*rx+i*.002f*env)+U*((v-.5f)*2.f*ry)+D*(ca*rz);
  },[&](float u,float v){
   float cup=bell((v-.50f)/.24f)*max(0.f,cosf(tau*u));
   float rim=S(.25f,.95f,fabsf(sinf(tau*u)));
   V c=baseSkin*(.94f+.08f*rim)*(.60f+.40f*(1.f-cup));
   return M(mix(c,baseSkin*V(1.10f,.90f,.86f),.20f*rim),FINGERS,-1);
  },true);
  // Tragus flap anchored at anterior ear edge.
  oval(loc(i*71.5f,-6.f,-2.f),{.0045f,.0075f,.0055f},M(baseSkin*.92f,FINGERS,-1),7,4);
 }
 // Closed downcast resting eyelids with supratarsal crease, 24 individual curved lashes & 36 stratified brow hairs.
 M lashM(0x160f0d,LOCKS);
 for(int i:{-1,1}){
  float span=29.2f;
  auto eyePt=[&](float u,float v){
   float rr=powf(max(.0001f,sinf(pi*u)),.82f);
   float y=-1.6f+2.3f*u+i*.25f+rr*(-3.4f+v*.9f-2.1f);
   float dome=sqrtf(max(0.f,1.f-sq((u-.5f)*1.86f)-sq((v-.5f)*1.65f)));
   return at(i*(15.8f+span*u),y,.7f+rr*2.2f+dome*1.5f);
  };
  for(int k:{0,1}){
   auto lb=[&](float u,float v){
    float w=sinf(u*pi);
    return eyePt(u,k)+D*(w*(.0003f+.0009f*sinf(v*pi)-.0034f*v*v))+U*((k?1.f:-1.f)*v*w*(k?.0092f:.0055f)+.0002f);
   };
   patch(14,5,lb,[&](float,float v){return M(baseSkin*(.68f+.28f*v),FINGERS,-1);});
   strand(10,[&](float u){return lb(u,.03f)+D*.0009f;},k?.00062f:.00032f,k?.00074f:.00036f,lashM,3);
   if(k)strand(10,[&](float u){return lb(.06f+.88f*u,.60f)+D*.0008f;},.00032f,.00022f,M(baseSkin*.62f,FINGERS,-1),3);
  }
  strand(12,[&](float u){return eyePt(u,.5f)+D*.0012f;},.00090f,.00080f,lashM,3);
  // 24 individual downward-curved tapered eyelashes per eye.
  for(int j=0;j<24;j++){
   float u=.08f+.84f*j/23.f,r1=rnm(uint(j)*97u+seed+(i>0?17u:0u));
   V root=eyePt(u,.5f)+D*.0011f;
   V tip=root+D*(.0022f+.0008f*r1)-U*(.0026f+.0009f*r1)+H*(i*(u-.38f)*.0018f);
   rod(root,tip,.00028f,lashM,3,.00006f,false);
  }
  // 36 stratified two-tier tapered South Asian eyebrow hairs (rich dark w/ rare silver strand).
  for(int j=0;j<36;j++){
   int tier=j&1;float u=(j>>1)/17.f,ar=sinf(u*pi);
   float bx=i*(11.f+35.f*u),by=10.6f+4.8f*ar-1.6f*u+(tier?1.7f:-.4f);
   V p0=at(bx,by+.9f*(rnm(uint(j)*41u+seed)-.5f),1.4f);
   V p1=at(bx+i*(3.8f+.9f*rnm(uint(j)*59u+seed)),by+1.5f-2.4f*u+(tier?.6f:-.4f),2.1f);
   M bm((j%11==0)?0x4b433e:((j%3==0)?0x241916:0x140d0b),LOCKS);
   rod(p0,p1,.00082f,bm,3,.00018f,false);
  }
 }
 // Sculpted upper & lower lips with philtrum notch, Cupid's bow & warm parting shadow seam.
 for(int k:{0,1}){
  patch(18,6,[&](float u,float v){
   float t=u*2.f-1.f,at_=fabsf(t),env=sqrtf(max(0.f,1.f-t*t));
   float bow=k?(1.05f*bell((at_-.22f)/.24f)-.55f*bell(at_/.14f)):0.f;
   float y=k?(-50.0f-3.8f*v+bow*v-2.2f*t*t):(-55.7f-4.6f*(1.f-v)+1.6f*t*t);
   float pOut=(k?4.4f:5.1f)*env*sinf(pi*(.18f+.68f*(k?v:1.f-v)));
   return at(22.5f*t,y,pOut+1.0f);
  },[&](float u,float v){
   float at_=fabsf(u*2.f-1.f),ao=1.f-.32f*S(.56f,1.f,at_)-.24f*(k?(1.f-v):v);
   return M(rgb(0x5e2d26)*ao,FINGERS,-1);
  });
 }
 strand(12,[&](float u){float t=u*2.f-1.f;return at(22.f*t,-54.8f-.6f*t*t,1.9f);},.00075f,.00065f,M(0x28110e,DIFF),3);
 // Organic tapered dark mustache (2x95 directional strands) with faint salt-and-pepper flecks.
 for(int i:{-1,1})for(int j=0;j<95;j++){
  float r=rnm(uint(j)*37u+seed+(i>0?13u:0u)),u=.3f+23.8f*r;
  float y=-42.0f-5.4f*sq(r)-4.6f*rnm(uint(j)*73u+seed);
  float sway=1.3f+2.4f*r;
  V p0=at(i*u,y,.9f),p1=at(i*(u+sway),y-2.2f-2.4f*r*r,2.2f);
  M mc((j%11==0)?0x59504a:((j%3==0)?0x291c16:0x17100e),LOCKS);
  rod(p0,p1,.00056f,mc,3,.00012f,false);
 }
 // Fine weathered mandibular & chin directional stubble tufts (2x280, following growth flow!).
 for(int i:{-1,1})for(int j=0;j<280;j++){
  float a=.02f+1.08f*rnm(uint(j)*57u+37u+seed+(i>0?7u:0u));
  float y=-104.f+58.f*rnm(uint(j)*113u+47u+seed+(i>0?5u:0u));
  if(y>-62.f&&fabsf(a)<.48f)continue;
  float len_=1.6f+2.8f*rnm(uint(j)*211u+seed);
  V p0=get(i*a,y,.55f),p1=get(i*(a+.018f),y-len_,1.05f+len_*.28f);
  M bc((j%13==0)?0x4c423c:((j%3==0)?0x271c17:0x18110e),LOCKS);
  rod(p0,p1,.00044f,bc,3,.00008f,false);
 }
}
// Continuous smooth Bezier cloth sleeve with rounded elbow & tucked shoulder dome.
inline void closedSleeve(V sh,V el,V wr,float rSh,float rWr,M coatM,M cuffM){
 V ctrl=el*1.22f-(sh+wr)*.11f;
 patch(18,18,[&](float u,float t){
  V pos=bez(sh,ctrl,wr,t);
  V tang=unit(bez(sh,ctrl,wr,min(1.f,t+.015f))-bez(sh,ctrl,wr,max(0.f,t-.015f)));
  V s1=unit(Y-tang*dot(Y,tang));if(dot(s1,s1)<1e-4f)s1=X;
  V n1=unit(cross(tang,s1));
  float a=tau*u,fold=.0030f*sinf(a*3.f+t*11.f)*bell((t-.50f)/.20f);
  float r=mix(rSh,rWr,t)+fold;
  if(t>.94f)r*=mix(1.f,.74f,(t-.94f)/.06f);
  return pos+s1*(sinf(a)*r)+n1*(cosf(a)*r);
 },[&](float u,float t){
  float ao=.88f+.12f*sinf(tau*u*3.f+t*11.f)*bell((t-.50f)/.20f);
  return t>.90f?cuffM:M(coatM.col*ao,coatM.k,coatM.tex);
 },true);
 oval(sh,{rSh*.90f,rSh*.86f,rSh*.90f},coatM,10,6);
}
// Sculpted stitched dark-leather shoe with rounded toe cap, heel counter, welt sole, tongue, brass eyelets & laces.
inline void sculptShoe(V heel,V fwd,V rt,float floorY,float lenM,float widthM,M upperM,M weltM,M soleM){
 V f=unit(fwd),r=unit(rt);
 patch(20,12,[&](float u,float v){
  float a=tau*u,sa=sinf(a),ca=cosf(a);
  float toe=(v>.56f)?S(.56f,1.f,v):0.f;
  float w=widthM*.5f*(.82f+.22f*bell((v-.64f)/.28f)-.28f*toe*toe);
  float hTop=.016f+.066f*(1.f-S(.22f,.70f,v))+.050f*S(.70f,.26f,v)*(1.f-toe)+.026f*(1.f-toe*toe);
  float capSeam=pinch(v-.70f,.04f,-.0018f,max(0.f,ca),.4f);
  float zOff=(v-.18f)*lenM;
  float yy=floorY+.014f+(ca>0.f?ca*(hTop+capSeam):ca*.003f);
  return heel+f*zOff+r*(sa*w)+Y*(yy-heel.y);
 },[&](float u,float v){
  float seamAO=1.f-.18f*bell((v-.70f)/.022f)*max(0.f,cosf(tau*u));
  float vampAO=.90f+.10f*max(0.f,cosf(tau*u));
  return M(upperM.col*seamAO*vampAO,upperM.k,upperM.tex);
 },true);
 // Distinct stacked welt + rubber sole touching exact floorY (zero floating, zero sinking).
 patch(16,4,[&](float u,float v){
  float a=tau*u,sa=sinf(a),ca=cosf(a);
  float zOff=(.04f+.92f*v-.18f)*lenM;
  float w=widthM*.55f*(.86f+.16f*bell((v-.62f)/.28f)-.24f*sq(S(.66f,1.f,v)));
  return heel+f*zOff+r*(sa*w)+Y*(floorY+.0085f+.0085f*ca-heel.y);
 },[&](float u,float){return cosf(tau*u)>.35f?weltM:soleM;},true);
 // Raised leather instep tongue + 2x4 brass eyelets + criss-cross waxed cotton laces.
 M brassM(0xb8843b,COPPER),laceM(0x161210,DIFF);
 for(int k=0;k<4;k++){
  float t=.27f+k*.075f,tNext=t+.075f;
  auto ep=[&](float tv,int s){return heel+f*((tv-.18f)*lenM)+r*(.019f*s)+Y*(floorY+.071f+.024f*(1.f-tv)*1.2f-heel.y);};
  for(int s:{-1,1})oval(ep(t,s),{.0032f,.0032f,.0032f},brassM,5,3);
  if(k<3){
   rod(ep(t,-1),ep(tNext,1),.0015f,laceM,4,-1,false);
   rod(ep(t,1),ep(tNext,-1),.0015f,laceM,4,-1,false);
  }
 }
}
} // namespace ex

// FOUR SOULS MINIMAL CAST — sole platform extra (distantGuard() completely removed!).
// Hero-grade solitary seated traveller on Platform 1 bench j=2 (5.47, 13.328), 12.4 m from mother.
void distantTraveller(){
 using namespace ex;
 MotionSample ms=motionAt(playhead);
 V hip(5.41f,pl+.54f,13.70f);
 V fwd=unit(V(-.92f,0,.39f)),rt=unit(cross(fwd,Y));
 float breathe=sinf(playhead*.21f*tau);
 float chestRise=.005f*breathe;
 V gust=windGust(playhead,6.4f,.36f+.42f*ms.gust,1.4f);
 V skinCol=rgb(0x6b3e28);
 M trouserM(0x252120,WRAP,-3),sockM(0x46413b,WRAP,-1),bootM(0x1c1715,DIFF),weltM(0x3a2a1e,DIFF),soleM(0x0f0f11,DIFF);
 M shawlCol(0x2c3c55,WRAP,-3),shawlDark(0x151e2c,WRAP,-3),shawlOchre(0x7a5132,WRAP,-3);
 M tupiCol(0x212732,WRAP,-1),mufflerCol(0x542628,WRAP,-1),mufflerStripe(0x2a1518,WRAP,-1);
 // Tailored wool trousers (22x20) with draped thighs, bunched knee creases & vertical calf crease.
 for(int s:{-1,1}){
  V hP=hip+rt*(.088f*s)-Y*.01f;
  V kn=hip+fwd*.355f+rt*(.105f*s)-Y*.042f;
  V ak(kn.x-.060f,pl+.058f,kn.z-.010f);
  auto legSp=[&](float t)->pair<V,V>{
   if(t<.50f){float u=t/.50f;return {mix(hP,kn,u),unit(kn-hP)};}
   float u=(t-.50f)/.50f;return {mix(kn,ak,u),unit(ak-kn)};
  };
  patch(22,20,[&](float u,float t){
   auto sp=legSp(t);V ax=sp.second,s1=unit(rt-ax*dot(rt,ax)),n1=unit(cross(ax,s1));
   float a=tau*u,sa=sinf(a),ca=cosf(a);
   float bunch=.0048f*sinf(t*32.f+a*1.6f)*bell((t-.50f)/.22f);
   float calfCrease=.0025f*bell(sa/.18f)*max(0.f,ca)*S(.52f,.90f,t);
   float cuffRoll=S(.93f,1.f,t)*.005f*sinf(pi*clamp((t-.93f)/.07f,0.f,1.f));
   float r=mix(.082f,.050f,t)+pinch(t-.50f,.12f,-.008f,max(0.f,ca),.4f)+bunch+calfCrease+cuffRoll;
   return sp.first+s1*(sa*r)+n1*(ca*r*.94f);
  },[&](float u,float t){
   float cr=.5f+.5f*sinf(t*32.f+tau*u*1.6f);
   float ao=.72f+.22f*sinf(tau*u)-.14f*bell((t-.50f)/.09f)+.10f*cr;
   return M(trouserM.col*clamp(ao,.48f,1.f),WRAP,-3);
  },true);
  // Ribbed knit wool socks (36x6, 10 chunky ribs -> zero Nyquist aliasing!) above leather shoes.
  patch(36,6,[&](float u,float v){
   auto kw=knitWales(u,10.f);float a=tau*u,r=.040f+.0022f*kw.first+.004f*v;
   return ak+Y*(-.010f+.064f*v)+rt*(sinf(a)*r)+fwd*(cosf(a)*r);
  },[&](float u,float){return M(sockM.col*knitWales(u,10.f).second,WRAP,-1);},true);
  sculptShoe(V(ak.x+.02f,pl,ak.z-.008f),fwd,rt,pl,.240f,.092f,bootM,weltM,soleM);
 }
 V chest=hip+fwd*.082f+Y*(.27f+chestRise);
 V shoulders=hip+fwd*.122f+Y*(.43f+chestRise);
 V neckBase=shoulders+fwd*.028f+Y*.035f;
 V headPos=neckBase+fwd*.070f+Y*(.122f-.006f*breathe);
 ex::Basis headB(unit(fwd+rt*(-.14f)),-.38f+.028f*sinf(playhead*.19f*tau+.7f),.05f);
 // Solid core torso beneath shawl so zero gaps ever appear between asymmetric folds.
 oval(chest,{.158f,.205f,.152f},M(0x1b2434,WRAP,-3),16,10);
 // Deeply sculpted asymmetric wool shawl (`chador`, 72x36) with multi-scale C1 pleats & ochre/navy border.
 auto shawlSurf=[&](float u,float v,float extra){
  float a=tau*u,sa=sinf(a),ca=cosf(a);
  float shCurve=S(.72f,1.f,v);
  float topY=mix(pl+.485f,shoulders.y+.058f,v)+.012f*sinf(pi*shCurve);
  float waistCin=.018f*bell((v-.48f)/.22f)*(1.f-shCurve);
  float rx=mix(.236f,.194f,S(.10f,.76f,v))*(1.f-.66f*shCurve*shCurve)-waistCin;
  float rz=mix(.218f,.166f,S(.10f,.76f,v))*(1.f-.62f*shCurve*shCurve)-waistCin;
  float fwdOff=mix(.14f*max(0.f,ca)-.02f,.095f,v);
  // Multi-scale C1 pleats + asymmetric diagonal drape swell.
  float f1=pleat(u*8.f+.35f*sinf(v*4.f)+.16f*v,.10f,.52f);
  float f2=pleat(u*17.f-.40f*v,.14f,.35f);
  float fold=(f1*.72f+f2*.28f)*(1.f-shCurve);
  float asym=.014f*sinf(a+v*2.8f-.6f)*(1.f-shCurve);
  float radAdd=(.010f+.024f*(1.f-v))*fold+asym+extra;
  float fl=(1.f-v)*(1.f-v)*gust.x*.026f*(.6f+.4f*sinf(a*3.f+gust.z*2.f));
  return V(hip.x,topY,hip.z)+fwd*(fwdOff+ca*(rz+radAdd)+fl)+rt*(sa*(rx+radAdd)+.35f*fl);
 };
 patch(72,36,[&](float u,float v){return shawlSurf(u,v,0.f);},[&](float u,float v){
  float shCurve=S(.72f,1.f,v);
  float f1=pleat(u*8.f+.35f*sinf(v*4.f)+.16f*v,.10f,.52f);
  float f2=pleat(u*17.f-.40f*v,.14f,.35f);
  float fold=(f1*.72f+f2*.28f)*(1.f-shCurve);
  float navyBand=S(.04f,.075f,v)*(1.f-S(.15f,.185f,v));
  float ochreRule=bell((v-.082f)/.009f)+bell((v-.142f)/.008f)+.6f*bell((v-.112f)/.014f)*S(.3f,.7f,fract(u*28.f));
  V c=mix(shawlCol.col,shawlDark.col,navyBand);
  c=mix(c,shawlOchre.col,sat(ochreRule)*.82f);
  return M(c*(.68f+.36f*fold),WRAP,-3);
 },true);
 // Asymmetric diagonal shoulder throw crossing chest cleanly over primary shawl.
 patch(30,14,[&](float u,float v){
  float uu=mix(-.18f,.24f,u);
  float vv=mix(.46f+.28f*u,.90f-.12f*u,v);
  float ridge=.010f*pleat(v*3.5f+.2f*u,.12f,.4f);
  return shawlSurf(fract(uu+1.f),vv,.009f+ridge);
 },[&](float u,float v){
  float r=pleat(v*3.5f+.2f*u,.12f,.4f);
  float stripe=bell((v-.09f)/.045f)+.8f*bell((v-.16f)/.022f);
  V c=mix(shawlCol.col*.94f,shawlOchre.col,sat(stripe)*.75f);
  return M(c*(.78f+.26f*r),WRAP,-3);
 });
 // 26 individually hanging knotted wool tassels fluttering softly along front shawl hem.
 for(int i=0;i<26;i++){
  float a=tau*(i+.5f)/26.f;if(cosf(a)<-.15f)continue;
  V p0=shawlSurf(fract(a/tau),0.f,0.f);
  strand(3,[&](float t){return p0-Y*(.036f*t)+fwd*(gust.x*.028f*t*t+.004f*sinf(float(i)*2.3f+gust.z*3.f)*t);},.0032f,.0018f,shawlDark,3);
  oval(p0-Y*.004f,{.0036f,.0036f,.0036f},shawlOchre*.65f,4,3);
 }
 // Articulated closed Bezier sleeves + Round-5B-verified global ::hand() interlaced in lap.
 V lapC=hip+fwd*.315f+Y*(.148f+chestRise*.5f);
 for(int s:{-1,1}){
  V sh=shoulders+rt*(.138f*s)-Y*.048f;
  V wr=lapC+rt*(.042f*s)+Y*(s>0?-.011f:.009f);
  V el=elbowIK(sh,wr,rt*(.72f*s)-fwd*.45f-Y*.78f,.255f,.225f);
  closedSleeve(sh,el,wr,.052f,.038f,shawlCol,shawlDark);
  V wDir=unit(wr-el);
  V hAlong=unit(-rt*(.78f*s)+fwd*.56f-Y*.12f);
  V hSide=unit(s>0?cross(Y,hAlong):cross(hAlong,Y));
  ::hand(wr,hAlong,hSide,s>0?.42f:.34f,.10f,M(skinCol,FINGERS),.94f,false,s<0,0.f,wDir,0.f,0.f,0.f,0.f,0.f);
 }
 // Hero-grade sculpted South Asian head (56x40 loft, closed downcast eyes, mustache, stubble, solid ears).
 sculptHead(headPos,headB,neckBase,skinCol,1.00f,1073u);
 // Two snug overlapping ribbed-knit maroon wool muffler turns (72x12, 20 chunky ribs -> zero aliasing!)
 // plus one organic fringed chest end fluttering subtly over the upper shawl.
 for(int tr=0;tr<2;tr++){
  patch(72,12,[&](float u,float v){
   float a=tau*u,sa=sinf(a),ca=cosf(a);
   auto kw=knitWales(u,20.f);
   float r=.061f+tr*.0065f+.004f*sinf(v*pi)+.0028f*kw.first;
   float yy=neckBase.y-.012f+tr*.024f+.032f*v;
   return V(neckBase.x+fwd.x*.010f,yy,neckBase.z+fwd.z*.010f)+fwd*(ca*r*1.04f)+rt*(sa*r*.99f);
  },[&](float u,float v){
   auto kw=knitWales(u,20.f);
   float stripe=bell((v-.50f)/.12f)*(tr==1?1.f:0.f);
   return M(mix(mufflerCol.col,mufflerStripe.col,stripe*.65f)*kw.second,WRAP,-1);
  },true);
 }
 patch(16,14,[&](float u,float v){
  float uu=-.06f+.10f*(u-.5f);
  float vv=.94f-.28f*v;
  float sw=v*v*gust.x*.022f;
  V base=shawlSurf(fract(uu+1.f),vv,.024f);
  auto kw=knitWales(u,6.f);
  return base+fwd*(sw+.003f*kw.first);
 },[&](float u,float v){
  auto kw=knitWales(u,6.f);
  float stripe=bell((v-.82f)/.07f);
  return M(mix(mufflerCol.col,mufflerStripe.col,stripe*.70f)*kw.second,WRAP,-1);
 });
 for(int i=0;i<10;i++){
  float u=i/9.f,uu=-.06f+.10f*(u-.5f);
  V p0=shawlSurf(fract(uu+1.f),.66f,.024f)+fwd*(gust.x*.022f);
  strand(3,[&](float t){return p0-Y*(.030f*t)+fwd*(gust.x*.020f*t*t);},.0028f,.0016f,mufflerStripe,3);
 }
 // Crisp ribbed knit winter tupi (96x20, 24 chunky hand-knit vertical ribs -> ZERO Nyquist aliasing!)
 // built strictly outside exact skull contour with thick folded cuffed brim.
 patch(96,20,[&](float u,float v){
  float a=tau*(u-.5f),y=mix(32.f,118.f,v);
  auto kw=knitWales(u,24.f);
  float cuff=S(.32f,0.f,v)*5.8f*sinf(pi*clamp(v/.32f,0.f,1.f));
  float extra=6.2f+2.4f*kw.first+cuff;
  return exHeadSurf(headPos,headB,1.00f,a,y,extra);
 },[&](float u,float v){
  auto kw=knitWales(u,24.f);
  float ao=kw.second*(v<.28f?.88f:1.03f);
  return M(tupiCol.col*ao,WRAP,-1);
 },true);
 // 64 wispy tapered dark temple/sideburn/nape hair strands peeking naturally beneath tupi cuff.
 for(int i=0;i<64;i++){
  float a=pi*(.44f+1.12f*i/63.f),r1=rnm(uint(i)*31u+1073u);
  bool sideburn=(i<8||i>55);
  float yEnd=sideburn?(-18.f-8.f*r1):(-6.f-12.f*r1);
  V p0=exHeadSurf(headPos,headB,1.00f,a,36.f,1.6f);
  V p1=exHeadSurf(headPos,headB,1.00f,a+.04f*(r1-.5f),yEnd,2.8f);
  V pm=mix(p0,p1,.5f)+headB.H*(.0012f*(r1-.5f));
  M hm((i%9==0)?0x3e3632:0x191210,LOCKS);
  strand(2,[&](float t){return bez(p0,pm,p1,t);},.0022f,.0007f,hm,3);
 }
 // Gravity-slumped weathered canvas/jute travel bundle grounded squarely on pl at (5.06, pl, 13.44).
 V bag(5.06f,pl,13.44f);
 patch(44,22,[&](float u,float v){
  float a=tau*u,sa=sinf(a),ca=cosf(a);
  float pinchNeck=S(.58f,.84f,v),flareTop=S(.84f,1.f,v);
  float slump=1.f+.10f*S(.45f,.0f,v);
  float lean=.014f*S(.25f,.95f,v);
  float rr=(mix(sinf(pi*powf(max(v,.001f),.68f)),.23f,pinchNeck)+.23f*flareTop)*slump;
  float gather=pleat(u*11.f+.16f*sinf(a*3.f),.09f,.55f)*pinchNeck;
  float seam=pinch(fract(u*4.f+.5f)-.5f,.06f,-.004f,1.f-pinchNeck,.3f);
  float rx=(.164f*rr+.011f*gather+seam),rz=(.144f*rr+.011f*gather+seam);
  return V(bag.x+ca*rx+lean,pl+max(0.f,v*.278f),bag.z+sa*rz+.008f*lean);
 },[&](float u,float v){
  float g=pleat(u*11.f,.09f,.55f);
  float seamAO=1.f-.14f*bell((fract(u*4.f+.5f)-.5f)/.03f);
  return M(rgb(0x5c4c38)*(.72f+.28f*g*(.35f+.65f*v))*seamAO,WRAP,-3);
 },true);
 // Braided 3-coil hemp rope tie with tied knot & two tucked short loops hugging the bundle shoulder.
 M ropeM(0x826541,TIMBER);
 for(int k=0;k<3;k++){
  strand(28,[&](float t){
   float a=tau*t,r=.045f+.0022f*sinf(a*9.f+k*2.1f);
   return bag+V(.012f+cosf(a)*r,.208f+k*.0085f+.0018f*cosf(a*9.f+k*2.1f),sinf(a)*r);
  },.0042f,.0042f,ropeM,4);
 }
 oval(bag+V(.055f,.216f,.008f),{.010f,.009f,.011f},ropeM,7,5);
 for(int s:{-1,1}){
  strand(6,[&](float t){return bag+V(.056f+.020f*sinf(pi*t),.214f-.024f*t,.008f+s*.022f*sinf(pi*t));},.0038f,.0026f,ropeM,4);
 }
}
#include "leaf.h"
void people(){clockface();distantTraveller();winterLeaf();}
