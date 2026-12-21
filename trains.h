#pragma once
#include "cinema.h"
const M navy(0x1a4a70,TRAIN),lemon(0xfbb634,TRAIN),coach(0x116343,TRAIN),cream(0xe2dec3,TRAIN),ruby(0xb5261a,TRAIN),iron(0x333234,IRON),smoke(0x181b1e,IRON),rust(0x603e29,IRON),glass(0x1f4049,GLASS),rim(0x8c9698,RAIL);
constexpr float hero=-engineLen-coachLen*(coaches-1.5f),park=2-hero;
void barTube(V p,V q,float r,M m){rod(p,q,r,m,8);}
void bogie(float z,bool loco,bool fine){
 int n=loco?3:2;
 cube(0,.638,z,1.463,.319,2.3,smoke);
 for(int j=0;j<n;j++){
  float h=z+(j-(n-1)*.5f)*(loco?1.379f:1.968f);
  rod({-.866,.414,h},{.866,.414,h},.11,iron,12);
  for(float a:{-1.f,1.f}){
   auto p=[&](float u,float y,float v=0){return V(a*u,.414+y,h+v);};
   rod(p(.442,0),p(.567,0),.414,rust*.417,28);
   if(fine){
    ring(p(.564,0),Y,Z,.39,.019,rim,32);
    ring(p(.543,0),Y,Z,.227,.017,iron,23);
    rod(p(.443,0),p(.457,0),.435,iron,24);
    for(float w:{-.396f,.396f}){
     rod(p(.697,.166,w),p(.697,.382,w),.092,smoke,9);
     for(int i=0;i<6;i++)ring(p(.7,.183+i*.033,w),X,Z,.099,.016,iron*1.9,9,4);
     rod(p(.877,.209,w),p(.825,.523,w*.815),.041,rust,8,.034);
    }
    cube(a*.863,.403,h,.078,.271,.317,iron);
    rod(p(.864,0),p(.956,0),.133,wrought,16);
    rod(p(.966,0),p(.987,0),.082,M(0x696051,IRON),12);
    for(int i=0;i<6;i++){
     V u=(Y*cosf(i*pi/3)+Z*sinf(i*pi/3))*.097;
     rod(p(.95,0)+u,p(.98,0)+u,.012,rim,6);
    }
   }
   box(p(.74,.015),{.222,.307,.393},iron);
   box(p(.72,.151),{.226,.082,1.033},wrought);
  }
 }
 for(float a:{-1.f,1.f}){
  float L=loco?3.82:3.01;
  cube(.687*a,.856,z,.219,.246,L,smoke);cube(.773*a,.97,z,.217,.058,L,iron);
  if(fine)for(int j=0;j<12;j++)rod({a*.806,.876,z+(j-5.5f)*L/12},{a*.829,.876,z+(j-5.5f)*L/12},.025,iron*1.66,6);
 }
}
void buffer(float z,float f,bool power){
 cube(0,1.014,z,2.598,.364,.182,ruby);
 for(int s:{-1,1}){
  V a(s*.832,1.023,z);
  rod(a,a+Z*(.316*f),.153,smoke,20,.121);
  rod(a+Z*(.331*f),a+Z*(.372*f),.211,iron,20);
  for(int j=0;j<4;j++){
   V b=a+X*(j%2?.176:-.176)+Y*(j>1?.142:-.142);
   rod(b+Z*(.072*f),b+Z*(.116*f),.024,zinc,6);
  }
  V k(.471*s,.932,z+.093*f),e(.239*s,.562,z+.314*f);
  cable(k,e,.152,.032,rubber);
  rod(k,k+Z*(.084*f),.062,bronze,8);
  rod(e,e+Z*(.109*f),.052,steel,8);
  if(power)for(float q:{.4f,1.18f})rod({q*s,1.19,z+.097*f},{q*s,1.216,z+.104*f},.021,zinc,6);
 }
 cube(0,.92,z+f*.297,.293,.262,.434,smoke);
 cube(-.062,.892,z+f*.506,.319,.211,.129,iron);
 rod({.066,.788,z+.571*f},{.066,1.034,z+.571*f},.105,wrought,10);
 if(power){
  for(int i=-10;i<=10;i++){
   float h=i*.118;
   rod({h,.837,z+.016},{h,.201,z+.379f-.18f*abs(h)},.031f,i%3?iron:rust,6);
  }
  for(int s:{-1,1})rod({0,.18,z+.379},{1.25f*s,.18,z+.154},.067,ruby*.59,6);
  cube(0,.79,z+.012,2.417,.134,.139,iron);
 }
}
void head(){
 // Short hood and cab. Handrails, windshield, grilles and high intensity twin lamps.
 cube(0,1.328,-7.842,2.618,.247,15.43,navy);
 cube(0,1.405,-7.842,2.63,.066,15.45,lemon);
 cube(0,1.652,-7.857,2.226,.536,15.147,navy);
 cube(0,2.606,-2.441,2.596,2.405,3.05,navy);
 cube(0,3.824,-2.373,2.728,.126,3.328,tin);
 cube(0,3.764,-2.325,2.687,.079,3.402,lemon);
 cube(0,2.62,-.756,2.352,2.174,.439,navy);
 cube(0,2.307,-.571,1.994,1.616,.386,navy);
 cube(0,2.927,-.641,2.116,.113,.481,lemon);
 cube(0,3.278,-.421,.404,.737,.265,navy);
 cube(0,2.488,-.369,.429,.253,.043,navy);
 for(int a:{1,-1}){
  auto p=[&](float x,float y){return V(a*x,y,-.365);};
  for(int j=0;j<2;j++){
   float y=2.774-j*.034f;
   quad(p(0,y-.484),p(1.001,y),p(1.001,y-(j?.516:.592)),p(0,y-(j?1.000:1.076)),j?lemon:cream);
   if(!j)for(int i=(int)b->pt.size()-4;i<(int)b->pt.size();i++)b->pt[i].p.z-=.004;
  }
  cube(a*1.076,2.389,-.541,.16,1.099,.116,navy);
  cube(a*.711,3.353,-.528,.883,.699,.044,rubber);
  panel({a*.711,3.36,-.492},X*.809,Y*.581,M(V(.039,.158,.164),WINDOW));
  for(int j=0;j<3;j++)cube(a*.707,3.069+j*.234,-.478,.821,.016,.023,tin);
  rod({a*.412,3.079,-.45},{a*.733,3.41,-.45},.014,ebony);
  rod({a*.659,3.151,-.445},{a*.843,3.575,-.445},.019,rubber);
  cube(a*.739,3.68,-.498,.966,.056,.267,navy);
  cube(a*.623,2.829,-.306,.615,.256,.099,iron);
  panel({a*.623,2.831,-.247},X*.582,Y*.214,M(W,SIGN,a<0?11:12));
  for(float y:{1.71f,2.526f}){
   V l(a*(y<2?.947:.871),y,-.342);
   rod(l,l+Z*.077,.086,smoke,12);
   rod(l+Z*.073,l+Z*.091,.065,M((y<2?fire*3.74:crimson*.72),EMIT),12);
   if(y<2)lit(l+Z*.096,fire*1.31,.059);
  }
  for(float x:{.293f,1.243f})rod({a*x,1.294,-.135},{a*x,2.088,-.135},.021,ivory);
  rod({a*.295,2.088,-.133},{a*1.239,2.088,-.133},.022,ivory);
  rod({a*1.243,2.09,-.129},{a*1.247,2.117,-.93},.022,ivory);
  for(int j=0;j<5;j++)cube(a*1.239,.419+j*.198,-.615,.188,.045,.581,j%2?iron:tin);
  for(int f=0;f<2;f++){
   cube(a*1.294,3.227,-1.631-f*.998,.093,.864,.872,rubber);
   cube(a*1.348,3.228,-1.631-f*.998,.029,.79,.794,M(f?V(.126,.083,.031):V(.108,.17,.175),WINDOW));
  }
  panel({a*1.303,2.219,-2.231},-Z*(a*1.687),Y*.311,M(W,DECAL,17));
  for(float z:{-3.86f,-3.156f})barTube({1.331f*a,1.16,z},{1.331f*a,2.933,z},.021,steel);
  rod({a*.43,3.98,-2.41},{a*.43,3.98,-1.738},.049,iron,9,.134);
  rod({a*.43,3.978,-1.743},{a*.43,3.978,-1.721},.115,ebony,10);
  rod({a*.43,3.845,-2.36},{a*.43,3.979,-2.36},.052,iron);
 }
 panel({0,2.58,-.322},X*.435,Y*.249,M(W,SIGN,13));
 for(float y:{3.172f,3.456f}){
  V l(0,y,-.263);rod(l-Z*.033,l+Z*.039,.149,iron,24);
  ring(l+Z*.042,X,Y,.128,.012,steel,24);
  rod(l+Z*.04,l+Z*.061,.116,M(sunlight*39,EMIT),24);lit(l+Z*.066,sunlight*2.24,.094,1.271);
 }
 cube(0,2.467,-9.656,1.893,2.247,11.403,navy);
 cube(0,2.924,-9.624,1.912,.471,11.405,lemon);
 cube(0,3.553,-9.653,2.043,.146,11.445,tin);
 for(int a:{-1,1}){
  for(int j=0;j<19;j++){
   float z=-4.31-j*.582;
   cube(.967*a,2.354,z,.028,1.729,.031,navy*.574);
   cube(.995*a,2.279,z,.072,.051,.135,iron);
   if(j%6<4){
    cube(.963*a,3.139,z-.267,.046,.653,.441,smoke);
    for(int k=0;k<10;k++)cube(.998*a,2.844+k*.062,z-.267,.048,.021,.451,navy);
   }
   if(j%2==0)rod({a*1.269,1.43,z},{a*1.269,2.469,z},.022,cream);
  }
  for(float y:{1.946f,2.469f})rod({a*1.268,y,-4.09},{a*1.268,y,-15.249},.021,cream);
 }
 for(float y:{-6.f,-8.f,-10.f,-12.f})rod({0,3.6,y},{0,3.727,y},.701,iron,24);
 cube(0,3.742,-5.467,.552,.427,.537,smoke);
 cube(0,3.957,-5.467,.657,.114,.63,wrought);
 cube(0,.679,-7.828,1.856,.903,5.731,iron);
 for(int k=0;k<7;k++)cube(0,.654,-5.34-k*.81,1.881,.923,.05,wrought);
 buffer(-.146,1,true);bogie(-2.871,true,true);bogie(-12.433,true,true);
}
#include "carriage.h"
void consist(){b=&train;state=124316;head();for(int j=0;j<coaches;j++)coachBody(j);train.commit();}
