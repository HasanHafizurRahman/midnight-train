#pragma once
#include "lens.h"
const M tin(0x405764,IRON),zinc(0x7f928c,IRON),wrought(0x272c29,IRON),steel(0xb2bdbe,IRON),green(0x164b42,CRUST),chip(0x995f35,CRUST),ivory(0xdbd6b8,CRUST),ebony(0x111218),rubber(0x101019),wood(0x6f391a,TIMBER),bronze(0xca8b4a,COPPER);
const float pl=.773f;
void tracks(float x){
 for(int i:{-1,1}){
  float s=x+i*.531;
  cube(s,-.078,0,.019,.124,338,M(0x8d5534,CRUST));
  cube(s,-.013,0,.063,.03,338,M(0xb1aaa0,RAIL));
  for(int j:{-1,1})
   rod({s+.023*j,-.009,-169},{s+.023*j,-.009,169},.009,M(0xbdc1c2,RAIL),6,-1,false);
  cube(s,-.138,0,.128,.019,338,M(0x79553e,IRON));
 }
 cube(x,-.294,0,3.977,.114,328,M(0x494d4a,SOIL));
 for(int i=-175;i<227;i++){
  float z=i*.643;
  M k=mix(rgb(0x352b22),rgb(0x8f8672),R());
  k.k=CRUST;
  block({x,-.203,z},X*2.028,Y*.104,Z*.209+X*R(-.01,.01),k);
  if(fabs(z)>64)continue;
  for(int j:{-1,1}){
   float a=x+j*.531;
   cube(a,-.145,z,.234,.028,.154,wrought);
   for(int l:{-1,1}){
    cube(a+l*.092,-.118,z,.031,.046,.048,M(0x5b3f2d,CRUST));
    rod({a+l*.097,-.101,z},{a+l*.074,-.101,z+.028},.016f,M(0x884d25,IRON),5);
   }
  }
 }
 for(int j=0;j<(x==0?14567:3814);j++){
  float u=R(-1.84,1.86),z=R(-36,36);
  if(j<3800)z=R(-7,14);
  float w=R(.011,.069),y=R(-.249,-.218);
  if(fabs(fract(z/.643f+.5)-.5)<.17&&fabs(u)<1.121)y-=.044;
  M v(mix(rgb(0x1e2326),rgb(0x827768),R()),STONE);
  if(x==0&&abs(z)<12&&j%5==0)oval({x+u,y,z},{w,w*.66f,w*.79f},v,5,3,.35f);
  else{
   V p(x+u,y,z),a=p+X*w,b1=p-X*w,c=p+Z*w,d=p-Z*w,h=p+Y*(w*.68)+rnd()*(w*.23);
   tri(a,h,c,v);tri(c,h,b1,v);tri(b1,h,d,v);tri(d,h,a,v);
  }
 }
}
void bench(float x,float z,float a=0){
 V side=rot(Z,a),back=rot(X,a);
 auto pt=[&](float i,float j,float k){return V(x,pl,z)+back*i+Y*j+side*k;};
 for(int s:{-1,1}){
  float h=s*.741;
  for(int r:{-1,1})rod(pt(r*.244,0,h),pt(r*.168,.45,h),.039,wrought);
  rod(pt(-.247,.391,h),pt(.259,.391,h),.043,wrought);
  rod(pt(.204,.396,h),pt(.355,.972,h),.039,wrought);
  rod(pt(-.147,.431,h),pt(-.156,.674,h),.021,wrought);
  rod(pt(-.187,.666,h),pt(.26,.664,h),.021,wrought);
 }
 for(int i=0;i<6;i++)block(pt(-.24f+i*.093,.453,0),back*.083,Y*.048,side*2.114,wood*R(.81,1.42));
 for(int i=0;i<4;i++)block(pt(.224f+i*.024,.623+i*.099,0),Y*.087+back*.024,back*.046,side*2.148,wood*R(.654,1.29));
}
const M redIron(0x9a3e32,CRUST),blueTin(0x3a759c,IRON);
void roof(){
 cube(5.856,pl-.088,0,8.473,.176,245,M(0x898477,WET));
 cube(5.88,.224,0,8.405,.981,245,M(0x895044,BRICK));
 for(int i=-103;i<103;i++){
  float u=i*1.15f+.575f;
  cube(1.618,.68,u,.12,.163,1.147,M(0xab715a,CRUST));
  cube(1.641,.445,u,.072,.335,1.13,M(0x856856,CRUST));
 }
 for(int j=0;j<14;j++){
  float z=j*canopy+startLit;
  cube(6.371,5.312,z,6.85,.087,canopy-.003,tin);
  for(int i=0;i<29;i++)cube(6.391,5.256,z+(i-14)*.2344,6.8,.08,.069,tin*.83);
  for(float x:{4.632f,8.673f}){if((j==1||j==-1||j==-2||j==0)&&x<5)x=(j==0?7.99f:5.183f);
   cube(x,1.113,z,.417,.686,.447,redIron);
   cube(x,1.428,z,.36,.081,.359,ivory);
   rod({x,1.46,z},{x,4.838,z},.109f,redIron,10,.084f);
   for(float y:{1.528f,1.661f,3.72f,4.019f,4.21f,4.719f}){
    rod({x,y-.033,z},{x,y+.035,z},y<2?.14:.11,ivory,12);
   }
   for(int l:{-1,1}){
    rod({x,3.942,z},{x,4.828,z+l*1.49},.049,redIron,6);
    for(int i=0;i<6;i++){
     float s=i*.186+.18;
     rod({x,3.942+s*.59,z+s*l},{x,4.824,z+s*l},.019,redIron,5);
    }
   }
   rod({x,3.959,z},{x+(x<5?1.43:-1.43),4.939,z},.071,redIron,6);
   cube(x,4.912,z,.17,.279,canopy,redIron);
   cube(x,5.028,z,.217,.032,canopy,ivory);
  }
  for(float x:{3.f,4.44f,6.f,8.256f,9.8f})cube(x,5.188,z,.129,.197,canopy,tin);
  for(float y:{4.786f,5.154f})cube(6.28,y,z,6.88,.081,.113,redIron);
  for(int j=0;j<17;j++){
   float x=3.154+j*.384;
   rod({x,4.786,z},{x+.208,5.14,z},.029,redIron,4);rod({x+.208,5.14,z},{x+.384,4.786,z},.029,redIron,4);
  }

  rod({3.405,4.967,z},{3.405,4.451,z},.022,wrought);
  rod({3.405,4.52,z},{3.405,4.369,z},.062f,redIron,18,.254f);
  ring({3.405,4.368,z},X,Z,.254f,.012f,wrought);
  oval({3.406,4.332,z},{.144,.093,.144},M(warm*8.24f,EMIT),12,7);
  lit({3.406,4.313,z},warm*1.47f,.145f,1.39f);
  cube(6.873,4.53,z-2.373,.239,.131,1.479,tin);
  for(int i:{-1,1}){
   rod({6.878+i*.065,4.433,z-3.082},{6.878+i*.065,4.433,z-1.66},.026,M(tube*2.876f,EMIT),8);
   rod({6.871,4.48,z-2.37+i*.574},{6.871,5.149,z-2.37+i*.574},.012,wrought,6);
  }
  lit({6.875,4.41,z-2.361},tube*.596f,.184,.8);
  cable({3.539,4.876,z},{3.531,4.827,z+canopy},R(.114,.477),.009,ebony);
  if(j%3==0){
   float h=z-.62f;
   float loc=4.87;
   for(int k:{-1,1}){
    rod({loc+.67*k,4.037,h},{loc+.67*k,5.261,h},.015,wrought);
    panel({loc,4.012,h+k*.051},X*(k*1.892f),Y*.504,M(W*1.91f,SIGN,35));
    panel({loc+k*1.147f,4.012,h+k*.051},X*(k*.384f),Y*.504,M(W*1.51f,POSTER,27+(k>0)));
   }
   cube(loc,4.012,h,2.707,.539,.092,wrought);
  }
  if(j%2==0)bench(5.47,z-1.732);
 }
 rod({2.952,5.29,-1.94},{2.952,5.29,92},.088,redIron,12);
 for(int i=0;i<=7;i++){
  float z=12.08*i+4;
  cube(9.447,2.783,z,.493,4.031,12.076,M(0xa4573e,BRICK));
  cube(9.108,1.041,z,.184,.541,12.071,M(0x67473a,BRICK));
  for(int k=-2;k<=2;k++){
   float u=z+k*2.343;
   cube(9.097,2.224,u,.179,2.844,1.664,ivory);
   cube(8.982,2.193,u,.086,2.711,1.466,redIron);
   if(k){
    panel({8.931,2.389,u},Z*1.317,Y*1.986,M(warm*(R()<.64?R(.008,.032):R(.27,.8)),EMIT));
    for(int l=-4;l<=4;l++)cube(8.889,2.4,u+l*.142,.029,2.055,.018,wrought);
    for(int l=-2;l<=2;l++)cube(8.856,2.373+l*.445,u,.044,.034,1.355,wrought);
   }else{
    for(int j=-1;j<=1;j++)cube(8.91,2.115,u+j*.538,.071,2.527,.051,redIron*1.6);
    panel({8.828,3.743,u},Z*1.567,Y*.404,M(W,SIGN,4+abs(i%3)));
   }
   if(R()<.48)panel({8.872,2.035,u-.51},Z*.438,Y*.733,M(W,POSTER,27+abs((i+k)%4)));
  }
 }
}
void trees(){
 for(int i=0;i<148;i++){
  V p(R(-27,-17.59),-.39,R(-102,104));
  float h=R(4.17,11.826);
  V a=p+V(R(-1.351,.43),h,.32);
  rod(p,a,.155,wood,7,.095);
  if(i%5==0){
   for(int j=0;j<15;j++){
    float s=j*2.4f;
    V base=a,out(cosf(s),0,sinf(s)),v=unit(cross(out,Y));
    float H=R(.4,3.5),B=R(.82,3.9);
    for(int m=1;m<=13;m++){
     float t=m/13.f;
     V q=a+out*(t*B)+Y*(t*H-3.7f*t*t);
     float w=.343f*sinf(pi*t);
     rod(base,q,.024f,green*.041f,4,.018,false);
     for(int k:{-1,1})tri(base,q,base+out*.52+v*(k*w)-Y*(.119+.202*t),M(0x10271c));
     base=q;
    }
   }
  }else for(int j=0;j<7;j++){
   V v=a+V(R(-2,2),R(-1.8,2.2),R(-1.6,1.6));
   rod(a-Y*1.806,v,.093,wood*.43,5,.036);
   oval(v,{R(1.035,2.623),R(1.017,2.96),R(1.021,2.655)},M(0x122a1f)*R(.13,.83),9,5,.38);
   for(int k=0;k<47;k++){V l=v+rnd()*1.769;tri(l,l+rnd()*.669f,l+rnd()*.518f,M(0x3a5129)*R(.05,.36));}
  }
 }
 for(int i=-13;i<14;i++){
  float z=i*canopy+startLit+1.866f;if(i==0)continue;
  if(i%2==0){
   rod({-6.741,-.341,z},{-6.741,7.683,z},.114f,M(0x867965,CRUST),8,.066f);
   cube(-6.741,6.812,z,1.918,.082,.108,wrought);
   for(int k=-1;k<=1;k++){
    float x=-6.741+k*.691f;
    cable({x,6.951,z},{x,6.951,z+canopy*2},.611f,.013f,ebony);
    rod({x,6.81,z},{x,6.985,z},.065f,ivory,8);
   }
  }
  rod({-6.26,-.56,z},{-6.26,5.796,z},.071f,tin,8,.042f);
  rod({-6.26,5.75,z},{-5.21,6.39,z},.046f,tin,6);
  cube(-5.16,6.424,z,.618,.088,.246,tin);
  cube(-5.17,6.362,z,.584,.036,.234,M(V(.575,1.659,2.466),EMIT));
  lit({-5.164,6.347,z},cool*1.455f,.219,1.51);
  if(abs(i)%3==0 && z<-21){
   cube(-9.151,1.82,z,3.004,3.83,5.71,M(0x6f4d34,BRICK));
   for(int l=-1;l<3;l++)cube(-7.617,2.074,z+l*1.12,.116,1.25,.679,M(warm*R(.031,.48),EMIT));
  }
 }
}
void nameboard(){
 float x=5.787,z=-6.33;
 M paint(0xd3d0c5,CRUST);
 for(int i:{-1,1}){
  float xx=x+1.545f*i;
  cube(xx,1.889f,z,.232,2.213,.232,paint);
  cube(xx,1.017f,z,.236,.491,.237,M(0x131a21,CRUST));
  cube(xx,3.006f,z,.229,.05,.229,paint);
 }
 cube(x,2.398,z,2.88,1.094,.139,paint);
 for(int k:{-1,1})panel({x,2.398,z+k*.071},X*(k*2.863),Y*1.087,M(W,SIGN,0));
 float z0=-5.476;
 cube(7.09,.985,z0,.364,.468,.351,wrought);
 rod({7.09,1.128,z0},{7.09,5.694,z0},.087,steel,16,.056);
 rod({7.09,5.49,z0},{4.57,5.9,z0},.049,steel,9);
 cube(4.429,5.9,z0,.53,.124,.217,steel);
 cube(4.429,5.817,z0,.462,.042,.188,M(V(5.1,6.24,7.52),EMIT));
 lit({4.426,5.793,z0},V(1.61,1.871,2.27),.142,2.8f);
 cube(3.704f,3.737,-1.988,1.317,.55,.086,M(0x112046,IRON));
 for(int k:{-1,1}){
  rod({3.704f+k*.484f,4.f,-1.983},{3.704f+k*.484f,5.191,-1.983},.011,wrought);
  panel({3.704f,3.737,-1.988+k*.044},X*(k*1.298f),Y*.54,M(W*2.17f,SIGN,36));
 }
}
void signal(float x,float z,bool red){
 rod({x,-.24,z},{x,5.58,z},.092,ivory,10);
 for(int j=0;j<3;j++)rod({x,.181f+j*.84f,z},{x,.601f+j*.84f,z},.095,ebony,12);
 cube(x,4.69,z,.573,1.93,.371,ebony);
 for(int j=0;j<3;j++){
  float y=5.245f-j*.547f;
  for(int f:{-1,1}){
   rod({x,y,z},{x,y,z+.264f*f},.205,wrought,12);
   V col=(red&&j==0)?V(2.17,.016,.002):(!red&&j==2)?V(.041,3.15,.881):O;
   rod({x,y,z+.266f*f},{x,y,z+.278f*f},.137,M(col,EMIT),20);
   if(len(col)>0)lit({x,y,z+.28f*f},col,.107,2.74);
  }
 }
}
#include "junction.h"
void scenery(){
 state=9245;b=&station;
 cube(0,-.471,0,85,.21,410,M(0x253127,SOIL));
 tracks(0);tracks(-4.228);roof();trees();nameboard();bench(5.426f,-10.435f,.036f);junction();signal(-2.313,-33.25,true);
}
