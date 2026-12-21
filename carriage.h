#pragma once
// Units in metres. Each aperture is cut through the coach skin so that the light, chairs
// and passenger behind the rubber and aluminium reveals have their own parallax.
constexpr float pitchBR=1.590f,winY=2.492f,bodyX=1.371f;
const M livery(0x105e39,ENAMEL),flash(0xb93122,ENAMEL),lining(0xe6ddc7,ENAMEL),alloy(0xc6c0aa,BRUSH),soot(0x141513,IRON),strap(0x5d554e,BRUSH);
struct Extrusion{float x,w,h,r;};
void trimBR(int dir,float z,float y,Extrusion old,Extrusion next,M mat,int steps){
 auto F=[&](Extrusion a,int b,float t){
   float u=(b+t)*pi*.5f;
   float dx=(b==0||b==3)?1:-1,dy=(b<2)?1:-1;
   return V(dir*a.x,y+dy*(a.h-a.r)+a.r*sinf(u),z+dx*(a.w-a.r)+a.r*cosf(u));
 };
 for(int k=0;k<4;k++){
   V a=F(old,k,0),b=F(next,k,0);
   for(int j=1;j<=steps+1;j++){
    int ix=j<=steps?k:(k+1)%4;
    float u=j<=steps?j/float(steps):0;
    V c=F(old,ix,u),d=F(next,ix,u);
    if(j>steps||old.r>.0005f||next.r>.0005f)quad(a,b,d,c,mat);
    a=c;b=d;
   }
 }
}
void paintedPanel(int side,float z,float c,float u,float y,float w,float h,M mat){
 panel({side*u,y,z+c},-Z*(side*w),Y*h,mat);
}
void passengerWindow(int n,int a,float z,int j){
 bool front=n==coaches-2 && j==0 && a==1;
 bool near=n==coaches-2 && a==1;
 bool fine=n==coaches-2 || n==coaches-1;
 int seg=near?12:(fine?7:4);
 float gy=winY;
 const float extent=front?1.198f:1.116f;
 auto line=[&](Extrusion b,Extrusion s,M m){
   if(b.r>0){ b.w*=extent; b.r*=1.12f; }
   if(s.r>0){ s.w*=extent; s.r*=1.12f; }
   trimBR(a,z,gy,b,s,m,seg);
 };
 // A continuous quarter-round cutaway in the surrounding bodywork.
 Extrusion cut={bodyX,.554f,.466f,.115f};
 line({bodyX,pitchBR*.5f,.532f,0},cut,livery);
 line(cut,{1.382,.56,.475,.128},soot);
 line({1.382,.56,.475,.128},{1.395,.554,.467,.124},alloy*1.24f);
 line({1.395,.554,.467,.124},{1.396,.503,.416,.076},alloy);
 line({1.396,.503,.416,.076},{1.389,.498,.409,.074},alloy*.45f);
 line({1.389,.498,.409,.074},{1.37,.498,.409,.074},strap);
 line({1.37,.498,.409,.074},{1.363,.479,.393,.069},soot);
 line({1.363,.479,.393,.069},{1.349,.475,.389,.064},strap);
 line({1.349,.475,.389,.064},{1.282,.475,.389,.064},soot);
 line({1.282,.475,.389,.064},{1.269,.466,.38,.064},alloy*.574f);
 line({1.269,.466,.38,.064},{1.212,.466,.38,.064},M(0x6e5743,CABIN));
 if(near){
   auto rivet=[&](float t,float k){
    V r(1.3976f,gy+k,z+t*extent);
    oval(r,V(.0032,.0064,.0064),strap*.77f,7,4);
    oval(r+Y*.0013f+X*.0021f,V(.0018,.0045,.0045),alloy*1.4,6,3);
   };
   for(int side:{1,-1}){
    for(int k=-2;k<=2;k++)rivet(k*.18f,side*.443f);
    for(int k=-1;k<=1;k++)rivet(side*.531f,k*.248f);
    for(int k:{-1,1})rivet(side*.498,k*.411);
   }
 }
 auto boxat=[&](float x,float y,float u,float w,float h,float d,M m){
   cube(a*x,gy+y,z+(x>1.18f?u*extent:u),d,h,x>1.18f?w*extent:w,m);
 };
 // Deep vestibule walls, cream bulkheads and leather headrests beneath warm strip lights.
 float q=front?1.13f:(.571f+.506f*rnm(987*n+114*j+73*a));
 if(!front&&(n*7+j*53)%5==0)q*=.439;
 auto interior=[&](int color,float l=1.f){return M(rgb(color)*(q*l),CABIN);};
 boxat(.273,0,0,1.602,1.192,.055,interior(0xfcd7a3));
 for(int k:{1,-1}){
   boxat(.772,0,k*.788,.028,1.19,1.10,interior(0xd4ae84,.85));
   boxat(1.227,.498*k,0,1.6,.221,.08,interior(0x795338,.82));
   boxat(1.219,0,k*.66,.38,1.14,.021,interior(0xb38c67,.63));
 }
 boxat(.75,.479,0,1.524,.058,1.057,interior(0xffdfb5));
 boxat(.88,.429,0,1.32,.029,.118,M(V(2.37,1.654,.914)*q,EMIT));
 boxat(.31,.088,.356,.016,.746,.021,interior(0xaa8060));
 boxat(.315,.118,.338,.012,.786,.021,interior(0xffe0be));
 boxat(.324,.067,.267,.054,.114,.033,interior(0x604438));
 boxat(.34,.103,.267,.031,.026,.017,interior(0xc24622));
 boxat(.495,.205,-.474,.482,.029,.438,interior(0xa98d6e));
 boxat(.516,.274,-.41,.279,.104,.251,interior(0x774238));
 boxat(.512,.273,-.494,.023,.109,.256,interior(0xb48755));
 boxat(.729,.24,-.479,.471,.014,.018,interior(0xe8ddb5));
 boxat(.63,-.222,-.169,.433,.416,.094,interior(0x776555));
 if(fine){
  boxat(.738,-.224,-.15,.392,.357,.204,interior(0x605248));
  oval({.74f*a,gy-.077f,z-.153f},{.113,.065,.197},interior(0x75675a),12,6);
  boxat(.804,-.14,-.151,.331,.161,.103,interior(0x9b8467));
  boxat(.93,-.306,.458,.266,.368,.089,interior(0x4b423b));
  for(int k=0;k<3;k++)boxat(.356,.265,.031,.208,.011,.035,interior(0x91674c));
  for(int k:{-1,1}){
   boxat(1.302,.001,k*.462,.012,.672,.02,strap*.84);
   boxat(1.276,-.363,0,.857,.011,.037,alloy*.69);
  }
 }
 if(!front&&fine){
   int sign=(j+5)%2?1:-1;
   float rr=rnm(327+j*53+317*n);
   float x=1.043+.051*rr, zz=-.386+.14*rr, y=-.184-.034*rr;
   if(sign<0)zz-=.136;
   M leather=interior(j%2?0x63615a:0x73624c,.926);
   boxat(x,y-.112f,zz,.101,.325,.328,leather);
   oval({a*x,gy+y+.013f,z+zz},{.166,.094,.059},leather,18,9);
   boxat(x,y+.001f,zz+.048,.011,.089,.256,interior(0x968775,.71));
   boxat(x,y+.033f,zz+.056,.005,.005,.27,interior(0xbea988,.96));
   boxat(.991,.182,-.727,.022,.121,.071,interior(0x9e8368));
   boxat(1.009,.183,-.709,.021,.056,.047,interior(0x4c3023));
   boxat(1.083,.018,-.753,.024,.791,.025,interior(0x916c52));
   boxat(1.103,.019,-.746,.016,.791,.013,interior(0xffdfaf));
   for(int i=0;i<4;i++)boxat(.942f,.284f+i*.015f,-.73,.033,.009,.29,interior(0x705143));
   boxat(.96,.066,-.734,.014,.015,.382,interior(0xe8bf91));
   boxat(.968,.08,-.712,.015,.011,.35,interior(0xfed99c,1.48));
   if(j%2==1||j==-1){
    boxat(1.055,.131,-.664,.118,.093,.274,interior(0x9e5943));
    boxat(1.062,.137,-.602,.011,.083,.261,interior(0xbb6545));
    boxat(1.152,.136,-.601,.017,.109,.018,interior(0x6b3521));
   }
 }
 if(front){
   // Top of the window-side seat. Curved upholstery with a separate edge seam.
   auto seatSide=[&](float u,float v){
     float t=u*tau, r=1.f-.32f*S(.79f,1.f,v);
     return V(1.278f+.081f*r*cosf(t),
        gy-.443f+.321f*v-.018f*sq(sinf(t)),z-.469f+.267f*r*sinf(t));
   };
   for(int k=0;k<30;k++){
     float u=k/30.f, v=(k+1)/30.f;
     for(int f=0;f<7;f++){
       float t=f/7.f;
       quad(seatSide(u,t),seatSide(v,t),seatSide(v,t+.142857f),seatSide(u,t+.142857f),interior(0x615a51,.89f));
     }
     tri(seatSide(u,1.f),seatSide(v,1.f),V(1.278f,gy-.119f,z-.469f),interior(0x777268,.823f));
     rod(seatSide(u,.91f),seatSide(v,.91f),.00225,interior(0x8d8071,1.f),4);
   }
   boxat(1.013,-.272,-.345,.156,.272,.283,interior(0x44382e));
   oval({1.013,gy-.137f,z-.345f},{.139,.067,.078},interior(0x504237),14,6);
   boxat(1.033,.171,-.727,.022,.679,.034,interior(0x967852));
   boxat(1.011,.117,-.704,.024,.774,.014,interior(0xfbe9ba,1.49));
 }
 if(!front){
  float f=(rnm(j+16*n)*.167f+.211f);
  boxat(1.325,f,0,.938,.057,.043,alloy*.86f);
  boxat(1.35,f-.035,0,.925,.011,.017,soot);
  boxat(1.316,(f+.383f)/2,0,.018,.38f-f,.036,strap);
  boxat(1.31,(f+.383f)/2,0,.933,.38f-f,.002,M(0x282a2e,SASH));
  int l=1+int(rnm(53+j*29+n)*3);
  for(int k=0;k<l;k++)boxat(1.191-.006f*k,0,.456f-.023f*k,.034,.809,.022,interior(k%2?0x6d4b3c:0x8d6448));
 }else{
  boxat(1.32,.36,0,.891,.028,.033,alloy*.78f);
  boxat(1.282,-.387,0,.92,.023,.170,alloy);
  boxat(1.363,-.421,0,.88,.061,.059,alloy*.885f);
  boxat(1.382,-.398,0,.853,.009,.022,strap);
 }
}
void brBoards(int a,float c,int n){
 auto billboard=[&](float x,float y,float z,float w,float h,int id){
   cube(a*(x-.029),y,c+z,.071,h+.03,w+.037,strap);
   cube(a*(x+.007),y,c+z,.016,h+.010,w+.018,soot);
   paintedPanel(a,c,z,x+.017f,y,w,h,id==33?M(W,LED,33):M(W,DECAL,id));
   for(float s:{-1.f,1.f}){
    cube(a*(x+.019),y+h*.5f*s,c+z,.025,.014,w+.025,alloy*.77f);
    cube(a*(x+.019),y,c+z+w*.5f*s,.025,h,.018,alloy*.79f);
   }
 };
 billboard(1.43,3.208,.016,1.27,.279,33);
 billboard(1.417,3.578,-.095,1.59,.195,31);
 billboard(1.417,3.578,1.557,1.603,.195,32);
 for(float u:{-.63f,.58f,1.00f,2.18f})cube(a*1.347,3.51,c+u,.141,.248,.035,iron);
}
void coachBody(int n){
 float c=-engineLen-coachLen*(n+.5f),L=17.886;
 float eps=.00025;
 auto band=[&](float l,float h,M col){cube(0,.5f*(l+h),c,2*bodyX,h-l,L,col);};
 band(.974,1.208,livery);
 band(1.208,1.257,flash);
 band(1.257,1.555,lining);
 band(1.555,1.611,flash);
 band(1.611,winY-.532,livery);
 band(winY+.532,3.293,livery);
 band(3.293,3.425,flash);
 band(3.425,3.463,lining);
 const float cover=4.5f*pitchBR;
 for(float k:{-1.f,1.f})cube(0,winY,c+k*(cover+(L*.5f-cover)*.5f),2*bodyX,1.064,L*.5f-cover,livery);
 cube(0,.974,c,2.628,.174,L,smoke);
 for(int j=0;j<20;j++){
  auto pt=[](float t){return V(1.399f*sinf(t),3.429f+.397f*cosf(t),0);};
  V l=pt(pi*(j/20.f-.5)),r=pt(pi*((j+1)/20.f-.5));
  quad(l+Z*(c-.5f*L),r+Z*(c-.5f*L),r+Z*(c+.5f*L),l+Z*(c+.5f*L),zinc*R(.86,1.08));
  for(int a:{-1,1})tri(l+Z*(c+.5*a*L),r+Z*(c+.5*a*L),V(0,3.426,c+.5*a*L),tin);
 }
 for(int j=0;j<6;j++)cube(0,3.83,c+2.78*(j-2.5f),1.183,.174,1.179,tin);
 for(int a:{-1,1}){
  for(int j=-4;j<=4;j++)passengerWindow(n,a,c+j*pitchBR,j);
  brBoards(a,c,n);
  float x=a*1.379;
  for(int f:{-1,1}){
   float z=c+8.098f*f;
   cube(x,2.159,z,.063,2.291,1.092,smoke);
   cube(x+a*.029,2.17,z,.028,2.193,1.011,livery);
   cube(x+a*.053,2.506,z,.035,.756,.598,alloy);
   cube(x+a*.067,2.506,z,.024,.692,.529,soot);
   cube(x+a*.081,2.506,z,.013,.653,.477,M(fire*.58f,WINDOW));
   for(int i:{-1,1}){
    rod({x+.069f*a,1.31,z+i*.506},{x+.069f*a,2.782,z+i*.506},.017,alloy,9);
    for(float v:{1.32f,2.778f})cube(x+a*.047,v,z+i*.506,.074,.029,.037,alloy);
   }
   for(int k=0;k<3;k++)cube(x-a*.104,.484+k*.233,z,.319,.047,.981,wrought);
   paintedPanel(a,c,7.318f*f,1.393,2.58,.266,.263,M(W,DECAL,20));
   for(int k=0;k<4;k++)cube(x,1.876f+.044f*k,c+7.285*f,.013,.021,.246,soot);
   quad({1.373f*a,1.257f,c+7.052f*f},{1.373f*a,1.554f,c+7.052f*f},{1.373f*a,1.89f,c+7.544f*f},{1.373f*a,1.257f,c+7.544f*f},lining);
  }
  paintedPanel(a,c,-3.444,1.376,1.799,1.776,.172,M(W,DECAL,a>0?14:18));
  paintedPanel(a,c,4.72,1.376,1.801,1.097,.18,M(W,DECAL,15));
  paintedPanel(a,c,-2.04,1.376,1.744,.582,.106,M(W,DECAL,34));
  paintedPanel(a,c,5.372,1.376,3.153,.487,.142,M(W,DECAL,19));
 }
 for(float z:{-6.11f,6.11f})bogie(c+z,false,n==coaches-2||n==coaches-1);
 cube(0,.659,c,1.7,.644,4.586,smoke);
 for(float a:{-1.f,1.f})rod({.91f*a,.611,c-2.713},{.91f*a,.611,c+2.713},.192,wrought,12);
 float z=c-L/2;
 cube(0,2.237,z-.205,1.219,2.308,.453,smoke);
 for(int k=0;k<5;k++)cube(0,2.237,z-k*.089,1.291,2.382,.053,iron);
 if(n!=coaches-1)return;
 cube(0,2.199,z-.398,.975,2.118,.09,coach*.62);
 cube(0,2.634,z-.451,.574,.681,.051,iron);
 panel({0,2.635,z-.481},-X*.52,Y*.61,M(fire*.713f,WINDOW));
 panel({0,1.738,z-.47},-X*.686,Y*.271,M(W,SIGN,22));
 for(int a:{-1,1}){
  V l(a*.989,1.84,z-.117);
  rod(l+Z*.122,l,.164,iron,18);
  rod(l,l-Z*.03,.122,M(crimson*9,EMIT),24);
  lit(l-Z*.049,crimson*2.29,.106,1.86f);
  for(int j=0;j<6;j++)cube(.979*a,2.49+j*.065,z-.054,.403,.031,.114,wrought);
  rod({.735f*a,1.162,z-.109},{.735f*a,2.68,z-.109},.021,steel,8);
 }
 buffer(z-.116,-1,false);
}
