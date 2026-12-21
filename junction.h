#pragma once
// Opposite platform. Two distinct brick volumes, recessed pointed arches, the projecting
// lookout bay, the corrugated blue butterfly canopy and the small cream prayer room.
const M oldBrick(0xb45a40,BRICK),highBrick(0xd68057,BRICK),lowBrick(0x612f2c,BRICK),moss(0x262e1d,CRUST),chalkwash(0xdac8a8,CRUST),bluePaint(0x4378a4,CRUST);
void archBay(V o,V right,float w,float h,bool open){
 V face=unit(cross(right,Y));
 block(o+Y*(h*.37f),right*(w+.08),face*.055,Y*(h*.74),lowBrick);
 block(o+Y*(h*.37f)+face*.026,right*(w-.12),face*.042,Y*(h*.74),oldBrick*.68);
 for(int f:{-1,1}){
  V p=o+right*(.5*w*f);
  block(p+Y*(h*.377),right*.133,face*.143,Y*(h*.754),highBrick*.739);
  for(int i=0;i<20;i++){
   auto path=[&](float v){
    return p+Y*(h*(.75f+.25f*v))+right*(-.5f*f*w*powf(v,1.81f));
   };
   V a=path(i*.05f),c=path((i+1)*.05f),k=unit(cross(c-a,face));
   block((a+c)*.5f,(c-a)*.991,k*.167,face*.178,R()<.19f?highBrick:lowBrick);
   quad(a+face*.035,c+face*.035,o+Y*(c.y-o.y)+face*.035,o+Y*(a.y-o.y)+face*.035,oldBrick*.47f);
  }
 }
 if(open){
  block(o+Y*.22*h+face*.079f,right*(w*.59f),Y*h*.478,face*.043,wrought);
  block(o+Y*.223*h+face*.107f,right*(w*.502f),Y*h*.415,face*.041,ebony);
  for(int k:{-1,1})block(o+Y*.222*h+face*.132+right*(k*.126*w),right*(w*.213),Y*h*.399,face*.021,green*.42);
 }
}
void towers(){
 M roofIron(0x303c47,IRON);
 cube(-13.77,5.136,10.28,4.46,9.094,4.541,oldBrick);
 cube(-13.77,5.215,5.603,4.67,9.132,4.297,oldBrick*.85);
 // corbelled courses and parapet
 for(int i=0;i<5;i++){
  float width=4.51f+.061f*i;
  cube(-13.77,9.584+i*.11f,10.28,width,.105,width+.096,i%2?lowBrick:oldBrick);
 }
 cube(-13.77,10.313,10.28,4.674,.489,4.74,oldBrick);
 cube(-13.77,10.586,10.28,4.833,.117,4.916,M(0x514337,CRUST));
 for(int i:{-1,1}){
  archBay({-11.519,5.41f,10.28f+i*1.018f},-Z,1.514f,3.914f,true);
  archBay({-13.77f+i*1.02f,5.49f,7.994},-X,1.53f,3.89f,false);
  cube(-11.535,7.414,10.28+i*2.164,.237,4.314,.246,oldBrick);
  // sloping roof over the lookout
  V ridge(-13.75,11.16,5.59),v(0,-1.602,2.681*i);
  block(ridge+v*.5,X*5.642,v,Y*.124,roofIron);
  tri({-11.433,11.16,5.595},{-11.433,9.52,5.595},{-11.433,9.52,5.595+i*2.402},oldBrick);
  for(int j=0;j<36;j++){
    V p=ridge+X*((j-17.5f)*.154f);
    rod(p,p+v,.028,tin*.68,4);
  }
  cube(-11.35,7.683,5.605+i*1.913,.232,4.338,.246,highBrick*.67);
 }
 cube(-11.385,8.414,5.58,.132,1.821,3.415,wrought);
 cube(-11.296,8.414,5.58,.072,1.656,3.201,M(V(.034,.042,.041),EMIT));
 for(int i=-2;i<=2;i++)cube(-11.213,8.44,5.58+i*.67,.148,1.76,.066,wood*.56);
 for(int i=0;i<8;i++){
  float l=-1.566f+3.132f*i/8,r=l+.3915f;
  V a=V(-11.382,7.242,5.58)+V(1.133*cosf(l),0,1.287*sinf(l));
  V c=V(-11.382,7.242,5.58)+V(1.133*cosf(r),0,1.287*sinf(r));
  V wall=(a+c)*.5f;
  block(wall+Y*.453,unit(cross(Y,c-a))*.091,Y*.91,c-a,chalkwash*.694);
  rod(a+Y*.921,c+Y*.921,.072,ivory,7);
  if(i%2==0)rod(a+Y*.91,a+Y*1.943,.033,wrought,6);
  if(i%3==1)rod(wall,wall-X*.81-Y*.575,.09,ivory,5,.126);
  tri(a+Y*1.909+X*.09,c+Y*1.909+X*.09,{-11.16,9.846,5.58},M(0x917860,IRON)*R(.744,1.11));
 }
 cube(-11.04,9.085,5.731,.249,.056,1.13,M(fire*.29,EMIT));
 // Moss, soot and silhouetted growth above the old parapet
 for(int i=0;i<74;i++){
  V p(-13.02+RN()*1.234,10.57,10.21+RN()*1.766);
  V a=p+rnd()*.392+Y*.387;
  rod(p,a,.019,moss,5,.004);for(int j=0;j<14;j++)tri(a,a+rnd()*.164,a+rnd()*.157,moss);
 }
 for(int i=0;i<403;i++){
  float z=R(3.54,12.52);
  cube(z<7.892?-11.421:-11.521,R(5.23,9.53),z,.019,R(.044,.115),R(.112,.286),R()<.84?lowBrick:highBrick);
 }
}
void opposing(){
 cube(-11.41,.202,12,10.34,1.103,176,M(0x92847b,CRUST));
 cube(-11.37,.714,12,10.421,.103,176,M(0x94887a,WET));
 cube(-6.632,.771,12,.944,.024,176,M(0xa75636,CRUST));
 cube(-7.104,.779,12,.186,.018,176,M(0xffcb71,CRUST));
 for(int k=-26;k<50;k++){
   cube(-6.228,.292,1.6*k,.041,.821,1.584,M(0x877969,CRUST)*R(.541,1.03));
   cube(-6.183,.677,1.6*k,.137,.137,1.591,ivory*.736f);
 }
 cube(-13.61,2.587,42.45,3.966,3.676,60,oldBrick);
 for(int i=0;i<22;i++){
  float z=12.816+i*2.87;
  cube(-11.584,2.151,z,.113,2.731,1.838,ivory*.712f);
  cube(-11.471,2.137,z,.114,2.631,1.685,green);
  if(i%3) {
    cube(-11.395,2.406,z,.044,1.411,1.455,M(fire*R(.005,.307),EMIT));
    for(int a=-5;a<=5;a++)cube(-11.34,2.417,z+.138f*a,.046,1.441,.023,wrought);
  }
 }
 // Blue, sheet-metal butterfly canopy and central red I-beams.
 for(int j=0;j<11;j++){
   float z=7.622+6.4*j;
   for(int i:{-1,1}){
    V low(-9.464,4.895,z),a(i*3.402f,.484,0);
    block(low+a*.5+Z*3.2,a,Y*.073,Z*6.4,tin);
    block(low+a*.5-Y*.314+Z*3.2,a,Y*.087,Z*.126,redIron);
    block(low+a-Y*.253+Z*3.2,X*.089,Y*.657,Z*6.4,bluePaint);
    for(int l=0;l<40;l++){
     float s=z+.08f+.16f*l;
     cube(-9.464+i*3.465,5.13,s,.046,.643,.039,blueTin*1.23);
    }
    if(!j){
      block(low+a*.5-Y*.29,a,Y*.767,Z*.143,bluePaint);
      for(int l=0;l<23;l++)cube(-9.464+i*.151f*l,4.61+.0214*l,z-.079,.061,.756,.028,blueTin);
    }
   }
   V p(-9.464,pl,z+.36);
   box(p+Y*1.983,{.253,4.139,.213},redIron);
   for(int k:{-1,1})box(p+Y*1.98+X*(.121*k),{.066,4.141,.369},redIron);
   box(p+Y*.19,{1.31,.381,1.431},wrought);
   box(p+Y*.433,{1.465,.121,1.566},ivory);
   for(int k:{-1,1})rod(p+Y*3.018,p+Y*3.985+X*(k*2.8),.071,redIron,5);
   cube(-7.774,4.376,z+2.61,1.291,.061,.081,M(V(2.71,2.948,2.74),EMIT));
   cube(-7.774,4.464,z+2.61,1.347,.119,.179,wrought);
   lit({-7.76,4.319,z+2.61},V(.871,1.219,1.17),.176,1.379);
   if(j%3==0)bench(-10.68,z+3.68,pi);
 }
 panel({-9.464,4.659,7.479},-X*1.536,Y*.462,M(W,SIGN,37));
 // Low annex with green dome mural and pointed ventilation grilles.
 cube(-11.311,2.649,3.857,4.329,3.756,6.696,chalkwash*.854);
 cube(-11.311,4.532,3.857,4.394,.162,6.773,redIron);
 cube(-9.118,2.013,5.914,.166,2.434,1.079,wood*.4);
 cube(-8.916,3.364,5.914,.69,.086,1.274,green);
 for(int i:{-1,1}){
  cube(-9.107,2.203,3.11+i*1.418,.088,1.359,.196,oldBrick);
  oval({-9.089,2.936,3.11+i*1.418},{.07,.173,.093},oldBrick);
 }
 cube(-9.096,1.736,3.11,.083,.434,2.713,oldBrick);
 M teal(0x237d79,CRUST);
 for(int i=0;i<41;i++){
  float t=(i-20)/20.f,h=1.128*sqrtf(1-.963*t*t);
  cube(-9.074,1.917+h*.5,3.11+(i-20)*.052,.064,h,.0525,teal*R(.681,1.021));
 }
 cube(-9.064,3.184,3.11,.091,.446,.07,teal);
 for(int i=0;i<3;i++){
  float x=-10.067-i*1.28;
  cube(x,2.372,.469,.47,1.547,.071,green);
  for(int j=-1;j<=1;j++)cube(x+j*.13,2.372,.41,.041,1.548,.039,ebony);
  tri({x-.259,3.131,.398},{x+.259,3.131,.398},{x,3.518,.398},teal);
 }
}
void branches(V root,V top,float size,int level){
 rod(root,top,size,wood*.311,6,size*.63);
 if(level==0){
  for(int i=0;i<114;i++){
   V a=top+rnd()*V(.844,.503,.739),d=rnd()*V(.171,.139,.207)-Y*.085,v=unit(cross(d,rnd()))*.044;
   V h=a+d*.56f+Y*.065f;
   M leaf(mix(rgb(0x0d271f),rgb(0x748340),R()),CLOTH);
   V u=mix(a,h,.4f),w=mix(h,a+d,.52f);quad(a,u-v*.6,h-v,h,leaf);quad(a,h,h+v,u+v*.6,leaf);quad(h-v,w-v*.61,a+d,h,leaf);quad(h,a+d,w+v*.61,h+v,leaf);
  }
  return;
 }
 for(int i=0;i<3;i++)branches(top,top+unit(unit(top-root)*.8f+rnd())*(level*.47f+.16f),size*.586,level-1);
}
void junction(){
 towers();opposing();
 for(float z:{-8.45f}){
    V p(8.31,pl,z);rod(p,p+Y*3.42,.414,wood*.324,11,.334);
    for(int i=0;i<4;i++)branches(p+Y*R(2.29,3.39),p+V(R(-2.98,.891),R(3.93,5.695),R(-2.36,1.598)),.183f,3);
 }
 for(float z:{-6.3f,-16.44f})branches({-11.775,.749,z},{-11.749,6.37,z},.347,4);
 for(int side:{-1,1}){
  V u=V(side*1.731,.47,0);
  block(V(6.392,5.48,-1.963)+u*.976,u*1.986,Y*.66,Z*.128,bluePaint*1.294);
  for(int i=0;i<33;i++){
   float f=i/16.35f;V p=V(6.392,5.48,-2.041)+u*f;
   box(p,{.043,.669,.031},blueTin);
  }
 }
 cube(2.969,5.179,45.622,.093,.396,95.135,blueTin);
 for(int i=0;i<504;i++)cube(2.918,5.189,-1.882f+.155f*i,.033,.396,.048,bluePaint);
 // Signal wire, fencing, grass verges and the discoloured line of the drain.
 cube(-2.16,-.197,9,.348,.188,117,M(0x7a715d,CRUST));
 for(int i=0;i<7000;i++){
  V a(R(-3.16,-1.18),-.26,R(-16,49)); if(abs(a.x+2.16)<.16)continue;
  V top=a+V(R(-.043,.06),R(.07,.19),R(-.038,.038));
  tri(a,top,a+X*.039,M(0x405429)*R(.23,1.12));
 }
 for(int j=0;j<3;j++){
  float x=9.46+.081*j;
  cable({x,6.775,-22},{x,6.83,-1.868},.896+j*.111,.012,ebony);
 }
 for(int i=0;i<106;i++){
   float z=-1.65-.155*i;
   cube(9.286,1.376,z,.037,1.215,.037,wrought);
   if(i%11==0)cube(9.286,1.35,z,.089,1.442,.091,wrought);
 }
 for(int i:{-1,1})cube(9.28,1.41+.38*i,-9.79,.039,.042,16.38,wrought);
}
