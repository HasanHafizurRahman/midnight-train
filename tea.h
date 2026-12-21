#pragma once
#include "life.h"
const M satin(0x8b8575,COPPER),enamel(0xe0ce93,PLATE),porcelain(0xede5c5,PLATE);
const float slab=1.735f;
void arcTube(V a,V c,V d,float start,float end,M m){
 V p=a;
 for(int i=1;i<=21;i++){
  float t=i/21.f;V q=mix(mix(a,c,t),mix(c,d,t),t);
  rod(p,q,mix(start,end,t),m,12);p=q;
 }
}
void kettle(V p){
 rod(p,p+Y*.033,.113,iron,48,.126);
 ring(p+Y*.029,X,Z,.123,.005,satin,48);
 rod(p+Y*.031,p+Y*.134,.124,satin,48,.137);
 oval(p+Y*.134,{.137,.071,.137},satin*.741,40,13);
 for(int i=0;i<4;i++)ring(p+Y*(.059+i*.008),X,Z,.128f+i*.0011,.00176,wrought,40,5);
 rod(p+Y*.161,p+Y*.196,.112,satin,44,.09);
 ring(p+Y*.186,X,Z,.096,.008,satin,48);
 oval(p+Y*.196,{.091,.017,.091},satin*.765,40,9);
 rod(p+Y*.202,p+Y*.226,.017,wrought,19,.012);
 oval(p+Y*.226,{.029,.013,.029},ink,16,6);
 V dir=unit(V(-.51,0,.916));
 V mouth=p+dir*.252+Y*.207;
 arcTube(p+Y*.071+dir*.103,p+dir*.199+Y*.078,mouth,.039,.014,satin);
 rod(mouth,mouth+Y*.005,.014,ink,24);
 ring(mouth+Y*.008,X,Z,.015,.0027,satin,24);
 steamPot=mouth+Y*.014;
 V D=unit(V(.38,0,.882));
 for(int i:{-1,1}){
  V a=p+Y*.136+D*(i*.143);
  arcTube(a,p+D*(i*.197)+Y*.351,p+Y*.364+D*(i*.059),.009,.01,satin*.73);
  oval(a,{.017,.017,.019},iron);
 }
 rod(p+Y*.364-D*.08,p+Y*.364+D*.08,.019,ebony,15);
}
void cha(V p,bool full){
 M cup(0x8e906c,GLASS),edge(0xcfbf89,COPPER);
 float h=.129f;
 rod(p,p+Y*.008,.033,glass,42,.035);
 ring(p+Y*.009,X,Z,.033,.0031,edge,48);
 for(int i=0;i<16;i++){
  float a=tau*i/16;
  auto point=[&](float v,float r,float j){return p+rot(X,j)*r+Y*v;};
  float q=a+tau/16;
  V v=point(.009,.032,a),k=point(.009,.032,q),s=point(.093,.041,a),t=point(.093,.041,q);
  quad(v,k,t,s,full?M(0x993b08,COPPER)*R(.54,.84):cup);
  rod(v,s,.00143,full?M(0xe6a340,COPPER):edge,5,.00087);
 }
 rod(p+Y*.093,p+Y*.115,.0416,full?M(0xb15b17,COPPER):cup,64,.0432,false);
 rod(p+Y*.116,p+Y*h,.0437,full?M(0xc99148,GLASS):glass,64,.0445,false);
 ring(p+Y*.116,X,Z,.043,.00094,edge,56);
 ring(p+Y*h,X,Z,.043,.00177,edge,64,9);
 ring(p+Y*(h+.0009),X,Z,.043,.00044,M(V(2.81,1.847,.924),EMIT),64,6);
 if(full){
  M brew(0xca782b,PLATE);
  rod(p+Y*.113,p+Y*.122,.042,brew,64);
  oval(p+Y*.122,{.042,.00069,.042},M(0xa96328,PLATE),64,6);
  for(int i=0;i<173;i++){
   float a=R(0,tau),r=R(.035f,.0418f),w=R(.00023f,.00114f);
   oval(p+Y*.123+rot(X,a)*r,{w,.00049,w},R()<.676?M(0xeaba72,PLATE):satin,6,4);
  }
  teaGlass=p+Y*.126;
 }
}
void shop(){
 b=&station;state=363196;
 for(int i=0;i<12;i++)cube(5.486+.097*i,slab-.027,11.608,.096,.054,2.843,wood*R(.34,.684));
 for(int i:{-1,1}){
  float z=11.608+i*1.348f;
  cube(5.618,2.169,z,.099,2.736,.097,wood);
  cube(7.756,2.169,z,.101,2.736,.102,wood);
  cube(6.679,2.107,z,2.234,.064,.071,wood);
 }
 cube(5.839,1.244,11.608,.71,.901,2.783,M(0x24504a,TIMBER));
 for(int i=0;i<=17;i++)cube(5.466,1.222,10.31+i*.154,.052,.89,.147,green*R(.57,.904));
 cube(6.644,3.595,11.608,2.561,.136,3.251,M(0x672020,TRAIN));
 cube(5.449,3.233,11.608,.166,.672,2.978,M(0x4f1d15,TIMBER));
 panel({5.361,3.235,11.608},Z*2.813,Y*.654,M(W*1.462,SIGN,3));
 panel({5.397,1.352,11.608},Z*1.348,Y*.409,M(W,SIGN,7));
 for(int j=-1;j<2;j++){
  float z=11.61+j*.91;
  rod({5.715,3.129,z},{5.715,2.73,z},.012,rubber,6);
  rod({5.715,2.723,z},{5.715,2.671,z},.027,iron,10,.048);
  oval({5.715,2.623,z},{.048,.073,.048},M(fire*7.454,EMIT),14,8);
  lit({5.715,2.618,z},fire*1.83,.056f);
  rod({5.715,2.761,z},{5.715,2.677,z},.033,ruby,16,.148);
 }
 for(int j=0;j<4;j++){
  float y=1.328+.419*j;
  cube(7.56,y,11.631,.561,.063,2.62,wood);
  for(int k=0;k<12;k++){
   float z=10.513+k*.206, h=R(.166,.287);
   M m=k%3==2?M(0x7d2813):jute;
   rod({7.463,y+.029,z},{7.463,y+h,z},.085,m*R(.513,.996),10,.089);
   rod({7.463,y+h,z},{7.463,y+h+.037,z},.091,j%2?ruby:tin,12);
   rod({7.463,y+h-.079,z},{7.463,y+h-.026,z},.091,j%2?ivory:lemon,12);
  }
 }
 for(int i=-4;i<=4;i++){
  float z=11.623+i*.266;if(!i)continue;
  for(int j=0;j<=3;j++){
   float y=3.252-.18*j;
   cube(6.672,y,z,.059,.199,.164,wood);
   panel({6.639,y,z},Z*.164,Y*.192,M(W,DECAL,27+abs(i)%4));
  }
 }
 for(int i=-5;i<=5;i++){
  float z=11.66+.204*i;if(abs(i)<3)continue;
  V p(5.863,slab,z);
  rod(p,p+Y*.309,.079,satin,24,.091);
  for(int j=0;j<17;j++)rod(p+Y*(.021+j*.016f),p+Y*(.034+j*.016f),.088,jute*R(.49,.96),15);
  rod(p+Y*.301,p+Y*.332,.097,i%2?ruby:jade,18);
 }
 kettle({6.062,slab,11.323});
 cha({5.721,slab,11.686},true);cha({5.95,slab,11.93},false);
 V p(5.61,slab+.0026,11.682);V a=rot(Z,.173),d=rot(X,.173);
 block(p-Y*.0009,a*.149,Y*.00088,d*.079,ivory);
 panel(p+Y*.0004,a*.149,d*.079,M(W,DECAL,25));
 V tray(5.837,slab,11.463);
 rod(tray,tray+Y*.008,.097,porcelain,46,.104);
 ring(tray+Y*.013,X,Z,.101,.004,porcelain,42);
 for(int j=0;j<4;j++){
  V c=tray+Y*(.015+j*.013)+V(R(-.024,.026),0,R(-.022,.022));
  rod(c,c+Y*.014,.045,jute*.94,23);
  for(int k=0;k<17;k++)oval(c+V(R(-.031,.031),.0141,R(-.03,.031)),{.0015,.001,.0015},wood*.7f,5,4);
 }
 for(int i=0;i<266;i++){
  V l(R(5.439,6.111),slab+.00056,R(11.22,11.979));
  if(fabs(l.x-p.x)<.069&&fabs(l.z-p.z)<.096)continue;
  float k=R(.0007,.0046);oval(l,{k,k*.387f,k},glass,6,4);
 }
 for(float x:{5.591f,7.58f}){
  for(int i=0;i<8;i++)cube(x,2.666,10.265+i*.032,.011,.61,.015,wood);
 }
}
void wheelAction(){
 if(shotid!=3)return;
 // Wheels turn by the exact travelled distance while braking
 for(int j=-1;j<1;j++)for(int f:{-1,1}){
  int count=j<0?3:2;
  float s=j<0?(f==1?-2.871:-12.433):hero+f*6.11f;
  for(int q=0;q<count;q++){
   float z=carZ+s+(q-(count-1)*.5)*(count==3?1.379:1.968);
   if(z<-10||z>13)continue;
   for(int m=0;m<8;m++){
    float r=carZ/.414f+m*pi*.25f;
    V k=V(-.569,.414,z)+(Y*cosf(r)+Z*sinf(r))*.312f;
    rod(k,k-X*.016,.026,m==0?rust:iron*1.36,6);
   }
   V lamp(-.732,.134,z-.27);
   if(z>-.83&&z<6.2)lit(lamp,fire*.575,.024,.246);
  }
 }
}
