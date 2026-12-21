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
 for(int j:{1,-1})rod(p+V(j*.206,.34,0),p+V(j*.206,1.161,0),.016,iron,6);
 rod(p-Z*.158,p+Z*.059,.462,wrought,48);
 ring(p+Z*.048,X,Y,.422,.042,bronze*.56,56,7);
 ring(p+Z*.077,X,Y,.399,.013,smoke,50,6);
 int idx=sec<24?23:24;
 for(int i=0;i<60;i++){
  V v=rot(X,tau*i/60),w=rot(X,tau*(i+1)/60);v.y=v.z;v.z=0;w.y=w.z;w.z=0;
  uint k=b->point({p+Z*.076,O,.5,.5});
  for(V a:{v,w})b->point({p+a*.399+Z*.076,O,.5f+.5f*a.x,.5f-.5f*a.y});
  b->tri(k,k+1,k+2,M(W*1.076,SIGN,idx));
 }
 float a=(playhead+1.72f)*tau/60;
 V ax=Y*cosf(a)+X*sinf(a);
 rod(p+Z*.089-ax*.076,p+Z*.089+ax*.352,.005,ruby,7);
 rod(p+Z*.084,p+Z*.11,.021,smoke,15);
}
#include "leaf.h"
void people(){clockface();winterLeaf();}
