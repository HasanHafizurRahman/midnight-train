#pragma once
// Bias-cut scarf fastened under the jaw. The cloth grows outwards from the facial opening.
// The crown follows head pitch. The gathered lower wrap instead meets the shoulder line.
M henna(0x702a2a,WRAP),umber(0x44191e,WRAP),brickScarf(0x79302c,WRAP),threadScarf(0x954032,WRAP);
void headscarf(V f,Basis faceB,V collar,Basis body,float bow,float wave){
 // Forehead, temples, cheeks and chin, in head-local millimetres.
 const float line[][5]={{0,0,75,88,0},{.14,32,61,83,0},{.26,49,42,71,0},{.4,61,16,50,0},{.51,64,-9,46,0},{.625,61,-37,50,0},{.743,52,-66,60,0},{.855,39,-92,73,0},{.934,20,-107,91,0},{1.f,0,-111,93,0}};
 auto at=[&](float x,float y,float z){return f+faceB(x,y,z)*.001f;};
 auto surface=[&](float a,float t,float R){
  float q=acosf(cosf(a))/pi,s=sin(a),c=cos(a);
  float x0=profile(line,q,1)*(s>0?1:-1),y0=profile(line,q,2),z0=profile(line,q,3);
  float w=bellcurve((q-.053f)/.072f);
  float pleat=(1.1f+2.7f*S(.45f,.929f,q))*sin(19.3f*a+1.6f*t+4.25f*s)*(1.f-t);
  float back=sin(pi*t),extra=R+pleat;
  float start=S(.0f,.284f,t);
  float angle=1.571f*sat((t-.28f)/.72f);
  float x=mix(x0,(94.f+extra)*s,start)*cosf(angle);
  float y=mix(y0,-8.5f+(153.f+extra)*c,start)*cosf(angle)-.31f*t*161;
  float z=mix(z0+R+3.6f*w+4.8f,-20.f,S(-.021,.46,t));
  z-=134.f*sinf(angle);
  z+=5.4f*cosf(t*10.7f+a*.58f)*back;
  x+=s*R*(1.f-start);
  y+=c*R*(1.f-start);
  x*=1.f+.025f*c;
  return at(x,y,z);
 };
 patch(82,37,[&](float u,float t){return surface((u-.5f)*tau,t,0);},[&](float u,float v){
  float a=(u-.5f)*tau;
  float fold=sin(2.4f*sin(a*.98f)+v*17.4f+1.97f*a);
  return henna*(.97f+.129f*fold+.075f*cosf(a*12.17f+13*v));
 },true);
 // An overlapping hem and soft stitched line follow the face.
 patch(82,7,[&](float u,float t){return surface((u-.5f)*tau,.119f*t,1.7f+1.9f*sinf(pi*t));},
 [&](float u,float t){return t>.83?umber*.84f:brickScarf;},true);
 strand(74,[&](float v){return surface((v-.5f)*tau,.008f,2.4f);},.0013,.0013,umber,4);
 strand(66,[&](float v){return surface((v-.5f)*tau,.031f,3.6f);},.00056,.00062,threadScarf,4);
 // Unsymmetrical soft turns of fabric around the chin and nape.
 auto neck=[&](float a,float t,float extra){
  float x=sinf(a),z=cosf(a),front=max(0.f,z);
  float c=.42f*sq(front)+.15f*front;
  float b=.0131f*cosf(a-1.83f*t)+.0049f*sinf(4*a+1.379f*t);
  float roll=t*4.09f+.294f*sinf(a+.29f)+.226f*sinf(a*2.f-1.343f*t);
  float fold=.0088f*sinf(roll*tau)+.004f*sinf(roll*12.56f);
  V pt=at((90+1000*(extra+.0032f*sin(a*9.7f)))*x,-25.f-68*front-21*z,(127+1000*extra)*z-17);
  V bottom=collar+body((.13f+.027f*t+.021f*sin(a+.1f)+extra)*x,.0154f-.13f*c-.022f*x-.026f*sq(front)+b,(.147f+.019f*front+extra)*z+.0055f);
  V q=mix(pt,bottom,t);
  V lateral=unit(mix(faceB.H*x+faceB.F*z,body.H*x+body.F*z,t));
  q+=lateral*(sinf(t*pi)*(.018f+fold+(.0143f*t)*cosf(2*a)+.0098f*front));
  q+=body.U*((-.038f*front+.012f*cosf(2*a+t*2.12))*sinf(pi*t));
  return q;
 };
 patch(77,54,[&](float u,float t){return neck(tau*(u-.5f),t,0);},
 [&](float u,float t){
    float a=tau*(u-.5f),v=t*4.09f+.294f*sinf(a+.29f)+.226f*sinf(a*2-1.343f*t);
    return henna*(.798f+.264f*sinf(tau*v)+.131f*cosf(tau*v+.86f));
 },true);
 for(int k=0;k<3;k++){
   auto rim=[&](float u,float v){
    float a=(u-.5f)*tau,t=.25f+.239f*k-.0447f*sinf(a*1.39f+k*.97f)+.134f*v;
    return neck(a,t,.002f+.0071f*sinf(v*pi));
   };
   patch(64,6,rim,[&](float u,float v){return brickScarf*(.649f+.211f*cosf(pi*(v-.487f)));},true);
   strand(49,[&](float u){return rim(u,.96f);},.0015,.0014,umber,5);
 }
}
