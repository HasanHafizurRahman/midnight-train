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
// Solitary low-poly seated traveller on far Platform 1 bench j=2 (5.47, 13.328),
// 12.4 m south of mother, facing away down-track with a cloth bundle on the floor.
void distantTraveller(){
 V hip(5.41f,pl+.54f,13.70f);
 V fwd=unit(V(-.92f,0,.39f)),rt=unit(cross(fwd,Y));
 M shawl(0x1b2534,CLOTH),coat(0x26201c,CLOTH),trouser(0x181a20,CLOTH),hood(0x241f22,CLOTH),bundleCol(0x3a3228,CLOTH),knotCol(0x2c251d,CLOTH),bootCol(0x121216,CLOTH);
 oval(hip,{.155f,.075f,.165f},trouser,7,4);
 for(int s:{-1,1}){
  V h=hip+rt*(.088f*s)-Y*.01f;
  V knee=hip+fwd*.35f+rt*(.105f*s)-Y*.045f;
  V ankle(knee.x-.06f,pl+.058f,knee.z-.01f);
  rod(h,knee,.072f,trouser,6,.060f,false);
  rod(knee,ankle,.058f,trouser,6,.042f,false);
  block(V(ankle.x-.045f,pl+.030f,ankle.z),fwd*.21f,Y*.060f,rt*.086f,bootCol);
 }
 float breathe=.004f*sinf(playhead*1.15f);
 V chest=hip+fwd*.085f+Y*(.27f+breathe);
 V shoulders=hip+fwd*.125f+Y*(.43f+breathe);
 oval(chest,{.16f,.22f,.17f},shawl,7,4);
 oval(shoulders,{.195f,.115f,.175f},coat*.92f,7,4);
 oval(hip+fwd*.06f+Y*.04f,{.170f,.095f,.175f},shawl*.88f,7,3);
 for(int s:{-1,1}){
  V sh=shoulders+rt*(.155f*s)-Y*.05f;
  V lap=hip+fwd*.22f+rt*(.065f*s)+Y*.085f;
  rod(sh,lap,.046f,shawl*.95f,5,.038f,false);
 }
 V headPos=shoulders+fwd*.095f+Y*.145f;
 oval(headPos,{.092f,.108f,.098f},M(0x2d1b15,CLOTH),7,4);
 oval(headPos-fwd*.018f+Y*.015f,{.108f,.112f,.114f},hood,7,3);
 // Modest cloth travel bundle grounded on Platform 1 beside the traveller's right foot.
 V bag(5.06f,pl,13.44f);
 oval(bag+Y*.12f,{.155f,.122f,.138f},bundleCol,7,4);
 oval(bag+Y*.245f,{.048f,.038f,.046f},knotCol,6,3);
}
// Solitary low-poly railway guard / porter standing down-platform at (3.35, pl, 20.80),
// 19.2 m south of mother and 7.4 m from the seated traveller, holding a dim green lantern.
void distantGuard(){
 V foot(3.35f,pl,20.80f);
 V fwd=unit(V(-.58f,0,.815f)),rt=unit(cross(fwd,Y));
 M coat(0x161c26,CLOTH),muffler(0x2e2420,CLOTH),capCol(0x11151d,CLOTH),bootCol(0x111115,CLOTH);
 for(int s:{-1,1}){
  V st=foot+rt*(.088f*s)+fwd*(.025f*s);
  block(st+fwd*.04f+Y*.032f,fwd*.22f,Y*.064f,rt*.086f,bootCol);
  rod(st+Y*.058f,st+Y*.52f,.060f,coat*.80f,5,.072f,false);
 }
 // Softly tapered greatcoat drape + sloped winter shawl shoulders (avoids hard flat hem/chess-piece silhouette).
 float breathe=.0035f*sinf(playhead*.95f+1.7f);
 V torso=foot+Y*(1.16f+breathe);
 V neck=foot+Y*(1.40f+breathe);
 oval(foot+Y*.72f,{.178f,.325f,.152f},coat*.94f,7,4);
 oval(torso,{.182f,.22f,.152f},coat,8,4);
 oval(torso+Y*.10f,{.215f,.135f,.162f},coat*.90f,8,4);
 oval(neck,{.142f,.078f,.136f},muffler,7,3);
 V headPos=neck+fwd*.018f+Y*.125f;
 oval(headPos,{.094f,.106f,.100f},M(0x2f1d16,CLOTH),7,4);
 // Low rounded peaked railway cap facing down-track.
 oval(headPos+Y*.062f,{.110f,.062f,.114f},capCol,7,3);
 block(headPos+fwd*.098f+Y*.038f,fwd*.078f,Y*.014f,rt*.145f,capCol);
 // Left arm relaxed along coat hip.
 rod(torso-rt*.175f+Y*.10f,foot-rt*.195f+Y*.82f,.050f,coat*.92f,5,.040f,false);
 // Right arm holding small iron-caged green railway lantern with subtle wind sway.
 V shR=torso+rt*.185f+Y*.10f;
 V handR=foot+rt*.235f+fwd*.09f+Y*.80f;
 rod(shR,handR,.050f,coat*.92f,5,.040f,false);
 oval(handR,{.038f,.042f,.038f},muffler*.8f,5,3);
 float sway=.018f*sinf(playhead*1.85f);
 V lampP=handR-Y*.135f+fwd*sway;
 V lampTop=lampP+Y*.052f,lampBot=lampP-Y*.052f;
 rod(handR-Y*.02f,lampTop,.005f,wrought,4,-1,false);
 box(lampTop,{.076f,.018f,.076f},wrought);
 box(lampBot,{.072f,.016f,.072f},wrought);
 V lampCol(.08f,.56f,.22f);
 oval(lampP,{.024f,.034f,.024f},M(lampCol*1.9f,EMIT),6,4);
 lit(lampP,lampCol*.65f,.026f,.72f);
}
#include "leaf.h"
void people(){clockface();distantTraveller();distantGuard();winterLeaf();}
