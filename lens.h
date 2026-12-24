#pragma once
#include "geo.h"
#include "silk.h"
#include "lightstudy.h"
#include "whiskers.h"
V dryCentre;
V womanAt,shoeAt[2],lastHeel;
float heelTime=-1;
int width=432,height=768,frame=0,shotid=0;
struct Cam{
 V eye,fw,rt,up;float px,focus,stop;
 void aim(V from,V at,float fov,float focusOffset=0,float strength=.2,float roll=0){
  eye=from;fw=unit(at-from);rt=unit(cross(fw,Y));up=unit(cross(rt,fw));focus=len(at-from)+focusOffset;stop=strength;
  px=height*.5/tanf(pi*fov/360);rt=rt*cosf(roll)+up*sinf(roll);up=unit(cross(rt,fw));
 }
 V project(V p)const{V d=p-eye;float z=dot(d,fw);return {width*.5f+dot(d,rt)*px/z,height*.5f-dot(d,up)*px/z,z};}
 V ray(float x,float y){return unit(fw*px+rt*(x-width*.5f)-up*(y-height*.5f));}
}cam;
struct Hit{Surface* s;float t,u,v;uint k;V norm;};
bool hit(V p,V d,Hit&h,float near=.002f,float far=360.f,bool dynamic=true){
 Ray r{p.x,p.y,p.z,near,d.x,d.y,d.z,0,far,~0u,0,0};
 r.geom=~0u;
 rtcIntersect1(station.scene,&r,nullptr);h.s=&station;
 if(dynamic&&live.scene){r.geom=~0u;float f=r.hi;auto tmp=r;rtcIntersect1(live.scene,&r,nullptr);if(r.hi<f)h.s=&live;else r=tmp;}
 if(train.scene){r.oz=p.z-carZ;float f=r.hi;auto temp=r;rtcIntersect1(train.scene,&r,nullptr);if(r.hi<f)h.s=&train;else r=temp;}
 if(r.hi>=far)return false;
 h.t=r.hi;h.u=r.u;h.v=r.v;h.k=r.prim;h.norm={r.nx,r.ny,r.nz};
 return true;
}
bool shadow(V p,V to,float dz=.031f,bool includeCar=true){
 V d=to-p;float l=len(d);d=d/l;
 Ray r{p.x,p.y,p.z,.004f,d.x,d.y,d.z,0,l-dz,~0u,0,0};
 rtcOccluded1(station.scene,&r,nullptr);
 if(r.hi>0&&live.scene)rtcOccluded1(live.scene,&r,nullptr);
 if(r.hi>0&&train.scene&&includeCar){r.oz-=carZ;rtcOccluded1(train.scene,&r,nullptr);}
 return r.hi<=0;
}
V sink(V x,V a,float d){return a+(x-a)*expf(-d);}
constexpr V haze(.008,.032,.052), cool(.16,.41,.62),warm(1,.506,.211),sunlight(1,.74,.394);
const float canopy=6.8f,startLit=1.46f;
constexpr float coachLen=18.37f,engineLen=15.75f;
const int coaches=7;
float tailZ;
V trackFace[2],trackHands[4];
// An extended window throws a soft amber stripe across each fold of cloth.
// The spacing follows the lamps in the seven articulated coaches.
float windowSpill(V p){
 float rear=p.z-tailZ;
 if(rear<-.7f||p.x>4.6f)return 0;
 float z=carZ-engineLen-9.185f-p.z-.179f*(p.y-2.31f)-.336f*(p.x-2.49f);
 z-=18.37f*roundf(z/18.37f);
 float pane=z-1.59f*roundf(z/1.59f);
 float blur=.385f+.086f*abs(p.x-1.37f);
 float pool=expf(-sq(pane/blur));
 return (.124f+.876f*pool)*S(7.9f,6.774f,fabsf(z))*S(-.21f,1.31f,rear)*S(4.86f,2.536f,p.x);
}
V softlamp(V n,V p,V E,V light,V col,float power,float spec,float rough=.02,bool test=false,float skip=.23){
 V u=light-p;float l=dot(u,u)+.013f;u=u*(1/sqrtf(l));float f=dot(u,n);
 if(f<0)return O;
 if(test&&shadow(p+n*.005,light,skip))return O;
 V h=unit(u+E);float q=sat(dot(n,h));float k=rough/(rough+1-q*q);
 return col*(power*(f+spec*k*k)/(.84f+l));
}
V atmosphere(V p,V d,float L,V source){
 float t=.0065f*L*(1.f+.16f*d.y);
 V fog=haze*(.71f+.253f*sat(d.y*4+.51f));
 return sink(source,fog,t);
}
V sky(V p,V d){
 float w=.5f+.5f*d.y;
 return mix(V(.006,.026,.039),V(.001,.005,.021),S(.47f,.847f,w))*(.638f+.551f*noise(d*V(3,8,4)+V(sec*.017,0,0)));
}
float wetFace(V p){return S(.281,.588,noise(p*V(1.369,2,.83)+V(.145,12,.621)));}
V shade(V o,V d,const Hit&h,bool bounce);
// Transparent curved optical spectacle lens reflection (zero shadow occlusion, zero faceting).
V applyGlassesLens(V o,V d,float maxT,V baseCol){
 if(!specLensReady)return baseCol;
 V out=baseCol;
 for(int s=0;s<2;s++){
  const SpecLens &L=specLens[s];
  float den=dot(d,L.fwd);
  if(fabsf(den)<1e-4f)continue;
  float tp=dot(L.c-o,L.fwd)/den;
  if(tp<.02f||tp>=maxT)continue;
  V q=o+d*tp-L.c;
  float lx=dot(q,L.rt),ly=dot(q,L.up);
  // Match portrait.h lens(a) superellipse boundary (exponent 1/0.82 -> 2/0.82 ≈ 2.439).
  float nx=fabsf(lx)/L.rx,ny=fabsf(ly)/L.ry;
  float se=powf(nx,2.44f)+powf(ny,2.44f);
  if(se>1.00f)continue;
  // Subtle dome curvature for realistic bent reflections of the passing carriage & night sky.
  float dome=sqrtf(max(0.f,1.f-.35f*(lx*lx+ly*ly)/(L.rx*L.rx)));
  V pL=o+d*tp+L.fwd*(.0028f*(dome-.75f));
  V nL=unit(L.fwd+(L.rt*(lx/L.curveR)+L.up*(ly/L.curveR)));
  if(dot(d,nL)>0)nL=-nL;
  float NoV=sat(dot(-d,nL));
  float F=study::fresnelDielectric(NoV,1.0f,1.52f);
  float edgeMask=S(.72f,1.0f,se);
  V refl=reflect(d,nL);
  Hit secH;
  V env=hit(pL+nL*.002f,refl,secH,.004f,95.f)?shade(pL+nL*.002f,refl,secH,true):sky(pL,refl);
  // Soft warm carriage-window sweep mirrored on the glass surface.
  float pass=1.f-S(20.4f,22.8f,playhead);
  float winBand=windowSpill(pL+refl*.8f)*pass;
  float winRefl=powf(sat(dot(refl,unit(V(-.92f,.18f,.35f)))),4.5f)*pass;
  env+=V(.95f,.58f,.24f)*(.16f*winRefl+.08f*winBand);
  // Faint cool platform sky band at upper lens edge.
  env+=V(.18f,.30f,.42f)*S(-.1f,.65f,refl.y)*.18f;
  // AR-coated faint green-cyan reflection tint mixed with neutral optical Fresnel.
  V arTint=mix(W,V(.62f,1.0f,.88f),.30f);
  float weight=clamp(F*.95f+.024f,.022f,.135f);
  // Keep her iris crisp & dark underneath while adding convincing glass gleam + thin rim bevel.
  out=out*(1.f-weight*.42f)+env*arTint*(weight*.92f);
  out+=V(.16f,.19f,.20f)*edgeMask*(.10f+.20f*F);
  break;
 }
 return out;
}
V shade(V o,V d,const Hit&h,bool bounce){
 auto&part=*h.s;
 const Tri&t=part.ix[h.k];M mat=part.mat[h.k];
 V p=o+d*h.t,sk=p;
 const Pt &a=part.pt[t.a],&b1=part.pt[t.b],&c=part.pt[t.c];
 float w=1-h.u-h.v;
 V N=a.n*w+b1.n*h.u+c.n*h.v;
 if(dot(N,N)<.08f)N=h.norm;
 N=unit(N);if(dot(d,N)>0)N=-N;V E=-d;
 bool car=h.s==&train,metal=mat.k==IRON||mat.k==COPPER||mat.k==RAIL||mat.k==TRAIN;
 if(car)sk.z-=carZ;
 V A=mat.col;
 if(mat.tex>=0){
  float u=w*a.u+h.u*b1.u+h.v*c.u,v=w*a.v+h.u*b1.v+h.v*c.v;
  A=A*tex[mat.tex].at(u,v);
 }
 if(mat.k==EMIT){
   if (!car&&p.x>5.39&&p.x<8.16&&p.z>9.8&&p.z<13.21&&p.y<3.2) A*=stallLight();
   return atmosphere(o,d,h.t,A);
 }
#include "cabinpaint.h"
#include "skinlight.h"
 const float depth=h.t;
 bool close=h.t<53.f&&!bounce;
 float spec=metal?.113f:.008f,wet=0;
 if(close){
  float grain=value(sk*153.776f),patch=value(sk*4.17f+V(11,6,9));
  if(mat.k==WET||mat.k==STONE||mat.k==SOIL||mat.k==BRICK||mat.k==CRUST){
   float grit=value(sk*36.33),rust=noise(sk*V(5,11,3));
   A*=.16+.444*patch+.411*grain+.473*grit+.312*rust;
   A*=.48f+.611f*S(.102,.319,rust);
   if(mat.k==WET&&N.y>.867){
    float Xp=fract(sk.x*.559),Yp=fract(sk.z*.626+.433*floor(sk.x*.559));
    float lines=min(min(Xp,1-Xp),min(Yp,1-Yp)); A*=.391f+.61*S(.0003,.005,lines);

    float u=p.x-1.62f, zt=fract(sk.z*3.333f);
    if (u<.419f) {
      float d=fract(u*5.f),grout=min(min(d,1-d),min(zt,1-zt));
      A=mix(rgb(0x55382f),rgb(0xb86449),S(.007,.052,grout)*(.49f+.37f*patch+.25f*grain));
    }else if (u<.628f){
      float strip=S(.349,.471,sinf(sk.x*162.f));
      A=mix(rgb(0xb98842),rgb(0xfde092),.258f+.33f*strip+.31f*grit)*(.67f+.31f*S(.02,.043,zt));
    }
    wet=0;
   }
   if(mat.k==SOIL&&N.y>.51&&p.y<-.094f)wet=.007;
   if(mat.k==BRICK){
    float j=sk.z+sk.x,l=sk.y*11,u=fract(j*4.13+.5*floor(l)),v=fract(l);
    A*=.84f+.32f*rnm(7183u*(int)floor(l)+(uint)abs(10000+floor(j*4.13+.5*floor(l))));
    A=mix(A,rgb(0x827560),.59*S(.077f,.027f,min(v,u*2)));
   }
  }else if(mat.k==TIMBER){
   A*=.23f+.379f*patch+.263f*grain+.91f*noise(sk*V(23.7f,42,2.3));
   spec=.061f;
  }else if(metal||mat.k==DECAL||mat.k==PLATE||mat.k==SIGN){
   float q=value(sk*V(39,1.66,39));float blemish=value(sk*12.41f);
   A*=.68f+.193f*grain+.18f*q+.143f*patch+.112f*blemish;
   if(mat.k!=RAIL&&mat.k!=SIGN){
    float corrosion=S(.655,.86,.441*grain+.336f*blemish+.285f*q);
    A=mix(A,rgb(0x713312),.56f*corrosion);
   }
   if(mat.k==RAIL&&N.y>.71){wet=.96f;A=V(.28,.38,.43)*(.68f+.37f*grain);}
   if(mat.k==TRAIN)spec=.136;
   if(mat.k==COPPER)wet=.263f;
  }else if(mat.k==CLOTH){A*=.718f+.288f*grain+.117f*patch;}
 }
 if(mat.k==TRAIN&&fabsf(N.x)>.899f&&p.y>1.15f&&close)wet=.243;
 if(mat.k==GLASS){wet=.737;spec=.17;}
 if(mat.k==WINDOW){wet=.168;spec=.063;}
 float skyVis=(.453f+.375f*N.y+.065f*N.x+.062f*N.z);
 if(p.x>3&&p.x<9.8&&p.y<4.5)skyVis*=.47f;
 float occlusion=1;
 if(car)occlusion=S(.07,1.44,p.y)*.68f+.32f;
 if(!car&&p.y<.34f)occlusion*=.44f+.54f*S(.03,.87,fabsf(p.x)-1.11f);
 if(car&&p.y<1.07)occlusion*=.67;
 V ir=V(.103,.205,.314)*(skyVis*occlusion);
 float qz=roundf((p.z-startLit)/canopy)*canopy+startLit;
 V bulb(3.408,4.212,qz);
 bool casts=mat.k!=ENAMEL&&close&&(h.t<32&&spec<.14&&p.y<3.99f&&p.x<6.9f&&p.x>-.7f);
 V moon=V(.31,.733,.631);
 V H=unit(moon+E);
 float gloss=sat(dot(H,N)),g=.016f/(1.016f-gloss*gloss);
 V glint=deep*(spec*g*g*3.2f+.031f*sat(dot(moon,N)));
 ir+=softlamp(N,p,E,bulb,warm,9.97,0,.02f,casts&&p.z>-3.5f,.369f);
 ir+=softlamp(N,p,E,V(6.91,3.88,qz-2.41),V(.59,1,.972),3.483,0);
 ir+=softlamp(N,p,E,V(-5.21,6.34,qz+1.866),cool,19.335,0);
 ir+=softlamp(N,p,E,V(3.41,4.211,qz+(p.z>qz?canopy:-canopy)),warm,5.156,0);
 if(fabsf(p.z-2.34)<13.f)ir+=softlamp(N,p,E,{4.624,3.356,2.826},V(.941,.998,.822),3.113,0);
 if(fabsf(p.z-12)<11.8f){
  ir+=softlamp(N,p,E,{5.73,2.647,11.54},V(1,.441,.125),10.68*stallLight(),0);
  ir+=softlamp(N,p,E,{7.63,3.18,11.92},V(.692,.973,.844),8.7*stallLight(),0);
 }
 float along=p.z-carZ;
 if(!car&&along>.06f&&along<54&&p.x<5.11){
  V u=V(0,3.312,carZ)-p;
  float cone=1/(1+(u.x*u.x+u.y*u.y)/(.21f+.104f*along*along));
  ir+=sunlight*(254.f*sat(dot(N,unit(u)))*cone/(1+dot(u,u)*.248));
  if(p.y<2.33f&&along>0)ir+=softlamp(N,p,E,V(.887,1.47,carZ),fire,7.92,0);
 }
 bool nextTrain=along<-engineLen&&p.z>tailZ&&p.x<6.3&&p.x>-2.3;
 if(nextTrain&&!car){
  float pos=-along-engineLen;
  V wlt(1.663,2.584,p.z+.443f*sinf(pos*4.842));
  float v=S(.18f,1.75f,min(fmodf(pos,coachLen),coachLen-fmodf(pos,coachLen)));
  float aperture=.5f+.5f*cosf(3.95167f*(pos-9.185f));
  float clear=S(.21f,.86f,aperture);
  ir+=softlamp(N,p,E,wlt,fire,(1.84f+2.06f*clear)*v,0);
  if(mat.k==WET&&p.y>.68f&&p.x>1.64f){
    float da=p.x-1.58f,caustic=.38f+.61f*clear;
    glint+=V(.205f,.079f,.019f)*expf(-1.63f*da)*v*caustic*wet;
  }
  if(p.y<.826&&p.x<1.372&&!car)ir*=.193;
 }
 if(car&&mat.k==TRAIN&&close){
   float black=S(2.061,1.01,p.y);
   float spots=noise(sk*V(43,1.43,26))*.71+value(sk*V(18,8.7,19))*.29;
   A=mix(A,rgb(0x3c2718),S(.446,.85,spots)*(.27f+.58f*black));
   A*=.812+.21f*value(sk*V(67,1.4,67))-.31f*black;
   spec=.214;
 }
 if(!car&&p.y>.65f&&p.y<.845&&p.x<5.76){
  float y=sq(p.x-womanAt.x)+sq(p.z-womanAt.z);
  if(sec>=16&&y<1.5f){
   ir*=1.f-.718f*expf(-y*8.5f);
   for(auto u:shoeAt)ir*=1.f-.655f*expf(-68*sq(p.z-u.z)-153*sq(p.x-u.x)-53*sq(p.y-u.y));
  }
   ir*=.421f+.126f*value(p*.93f);
   if(p.x<4.2f && abs(p.z)<34.f && playhead<22.8f)
    ir+=V(.318,.172,.059)*windowSpill(p)*S(4.29f,1.69f,p.x);
   if(nextTrain)ir*=.58f+.42f*S(1.5,3.51,p.x);

 }
 if(!car&&p.z< -4&&p.y>.65f&&p.y<.845f){
   ir*=1-.645f*expf(-sq((p.x-5.42f)*1.91f)-sq((p.z+10.435f)*.85f));
   for(int k:{-1,1}){
     ir*=1-.647f*expf(-22*sq(p.x-5.787f-k*1.545f)-22*sq(p.z+6.33f));
     for(int l:{-1,1})ir*=1-.66f*expf(-144*sq(p.x-5.42f-k*.244)-144*sq(p.z+10.435f-l*.741f));
   }
 }
 if(!car&&fabsf(p.z-tailZ)<8&&p.y<1.91){
  for(float a:{-1.f,1.f})ir+=softlamp(N,p,E,{a*.989f,1.843f,tailZ-.2f},crimson,14.36,0);
 }
 if(h.s==&live&&shotid>=6){
  if(p.x>1.742&&p.x<3.8){
   ir+=softlamp(N,p,E,V(3.68,3.776,1.83),V(1,.55,.23),2.744,0);
   float rim=powf(sat(1.f-fabsf(dot(N,E))),3.19f);
   glint+=rim*(V(.054,.032,.019)*sat(N.y+.38f)+V(.024,.042,.054)*sat(-N.x));
   if(mat.k==SKIN)ir+=V(.552,.438,.327)+V(.65,.402,.248)*sat(dot(N,unit(V(-.997,.56,.29))));
   if(shotid==10){
      ir+=softlamp(N,p,E,{4.38,2.932,2.912},V(1,.576,.28),2.425,.08);
      glint+=rim*V(.071,.055,.042)*sat(.29f+N.y);
   }
  }else if(p.x<1.54&&p.y>2.13){
   ir=V(.368,.331,.266)+softlamp(N,p,E,V(1.91,2.972,carZ-engineLen-coachLen*5-9.11),sunlight,1.117f,0);
   ir+=softlamp(N,p,E,V(.74,2.921,carZ-engineLen-coachLen*5-8.91),fire,3.414,0);
   if(mat.k==SKIN)ir+=V(.348,.253,.213)+V(.553,.326,.199)*sat(dot(N,unit(V(.54f,.401f,.68f))))+V(.366,.259,.167)*sat(dot(N,unit(V(.844f,.337f,-.459f))));
   glint+=V(.12,.073,.021)*powf(sat(1.f-fabsf(dot(N,E))),3.512f);
  }
 }
 if(mat.k==WET){
   ir*=.54f;
   glint*=.59;
 
 }
 if(close&&spec>.005f){
  auto shine=[&](V l,V c,float power,float wide){
   V k=l-p;float f=dot(k,k)+.003f;V H=unit(E+k/sqrtf(f));float e=sat(dot(H,N));float t=wide/(wide+1-e*e);
   glint+=c*(power*spec*t*t/(f+.6));
  };
  shine(bulb,warm,23.6,spec>.08?.007:.087);
  shine({-5.21,6.34,qz+1.866},cool,27.4,.018);
  if(along>0&&along<54)shine({0,3.3,carZ},sunlight,242,.0056);
  if(fabsf(p.z-12)<9)shine({5.73,2.647,11.54},fire,27*stallLight(),.0097);
 }
 if(mat.k==CLOTH||mat.k==SKIN){ir*=.54f;glint*=h.s==&live?.691f:.107f;}
 if(car&&along>-3.76f&&N.z>.6f){ir+=V(.5,.78,.94)*.307f;}
 if(shotid==3&&car){
   ir+=softlamp(N,p,E,{-2.24f,1.018f,1.146f},V(.564,.813,1),4.326,.58);
   ir+=softlamp(N,p,E,{-2.77f,.396f,4.831f},fire,7.849,.67);
 }
 if(shotid==4&&p.x>5.3&&p.x<7.4){
   float y=p.y-1.735f;
   float d1=sq(p.x-5.721)+sq(p.z-11.686),d2=sq(p.x-6.062)+sq(p.z-11.323);
   ir*=.291f;
   if(y<.007f){
    ir*=1-.83*expf(-237.f*d1);
    ir*=1-.89*expf(-49.f*d2);
    ir*=1-.89*expf(-132.f*(sq(p.x-5.837)+sq(p.z-11.463)));
   }
   ir+=softlamp(N,p,E,{5.998,2.14,11.736},fire,.571,.048f);
   if(mat.k==COPPER||mat.k==GLASS)glint+=softlamp(N,p,E,{5.468,2.104,11.382},tube,.064,20.129f,.0035);
   if(y<.009){glint*=.014;ir*=.638f*(1.f-.88f*expf(-666.f*d1)-.52f*expf(-411.f*sq(p.z-11.669)-142.f*sq(p.x-5.661f)));}
   if(mat.k==COPPER)glint*=.61f;
 }
#include "enamel.h"
#include "textilelight.h"
 if(!car&&p.x<-6.5){
    float lz=roundf((p.z-7.6f)/6.4f)*6.4f+7.6f;
    ir+=softlamp(N,p,E,V(-8.35f,4.37f,lz),V(.94,.711,.489),12.56,0);
    ir+=softlamp(N,p,E,V(-10.65,7.11,3.53),V(1,.494,.233),7.85,0);
    ir+=softlamp(N,p,E,V(-8.74,8.41,9.11),V(.617,.779,1.02),11.7,0);
    if(p.y>5.21)ir+=V(.241,.31,.403)*sat(dot(N,unit(V(.2,.612,-.82))));
  }
  if(!car&&p.x>2.33f&&p.z<-3.35f){
   ir+=softlamp(N,p,E,{4.221,5.434,-7.38},V(.68,.821,1),16.37,0,.03,false,.46);
  }
  if(!car&&mat.k==WET&&N.y>.8f){
   float dew=.13+.52*wetFace(p);
   V N1=unit(N+V(.048f*(value(p*19)-.5f),0,.05f*(value(p*81)-.5f)));
   V L=bulb-p;
   glint+=study::specularGGX(N1,E,unit(L),.403f,W*.037f)*warm*(.65f*dew/(1.f+.19f*dot(L,L)));
   float gl=expf(-sq((p.x-3.452)*1.5f));
   glint+=V(.033,.038,.045)*gl*dew*sat(1-dot(N,E));
   if(nextTrain)glint+=V(.068,.031,.009)*dew*windowSpill(p);
   glint*=.49f;
  }
  V out=A*ir+glint;
 if(shotid==10&&p.x>3.28)out*=1.f-.658f*S(3.28f,7.4f,p.x);
 if((shotid==6||shotid==8)&&mat.k==SIGN&&mat.tex==0)out*=.53f;
 if((shotid==15||shotid==16)&&mat.k==SIGN&&mat.tex==0)out*=.575f;
 if(shotid==10&&mat.k==SIGN&&mat.tex==0)out*=.146f;
 if(shotid==13&&mat.k==SIGN&&mat.tex==0){
   float side=sat(.5f+.64f*(p.x-4.2f));
   float lamp=expf(-sq((p.x-4.623f)*1.06f)-sq((p.y-3.253f)*1.51f));
   float streak=.934f+.077f*value(V(p.x*83.f,p.y*1.63f,73.9f));
   out=out*V(.863f,.944f,1.019f)*(.311f+.149f*side+.216f*lamp)*streak;
   out+=V(.017f,.028f,.041f)*study::fresnelDielectric(dot(E,N),1.f,1.51f);
  }
 if(h.s==&live&&p.x>1.63&&mat.k==CLOTH&&p.y<1.88f)out*=.847f;
 if(shotid==4&&mat.k==COPPER&&fabsf(p.x-5.721f)<.047f&&fabsf(p.z-11.686f)<.047f)out+=V(.212,.042,.004)*S(1.737,1.872,p.y);
 if(shotid>=6&&p.x>2&&p.x<3.99&&mat.k==CLOTH){
    out+=A*V(.052,.196,.257);
 }
 if(shotid==16&&!car&&p.z< -9.f&&p.y>.751f&&p.y<.777f&&p.z> -13.f){
   float z=p.z-dryCentre.z,x=p.x-dryCentre.x;
   out*=1-.48f*expf(-43.f*max(0.f,dryCentre.y-.811f)-sq(x*7.5f)-sq(z*11.f));
 }
 if(mat.k==WINDOW)out+=A*.48;
 if(mat.k==SIGN)out+=A*(shotid==10?.061f:.14f);
 if(mat.k==SHADOW)out*=.18;
 if(mat.k==WAX)out+=A*.21;
 if(mat.k==SKIN)out+=A*.059;
 if(!bounce&&wet>.018f&&depth<58){
  V norm=N;
  if(mat.k==GLASS||mat.k==WINDOW)norm=unit(N+V(.0018f,.0067*(value(sk*V(28,7,31))-.5),.0034f*value(sk*23)));
  V refl=reflect(d,norm);Hit secondary;
  V origin=p+N*.006f;
  V mirrored=hit(origin,refl,secondary,.003,137)?shade(origin,refl,secondary,true):sky(p,refl);
  float F=1.f-sat(dot(N,E));
  float strength=mat.k==WINDOW?.09f+.33f*F:mat.k==GLASS?.53f+.44f*F:mat.k==COPPER?.313f:mat.k==RAIL?.79f:.156f+.782f*F*F;
out=mix(out,mirrored*(mat.k==RAIL?1.58f:1.031f),strength*wet);
 }
 return atmosphere(o,d,h.t,bounce?out:applyGlassesLens(o,d,h.t,out));
}
