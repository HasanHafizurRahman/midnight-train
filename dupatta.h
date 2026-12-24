#pragma once
// Bias-cut scarf fastened under the jaw. The cloth grows outwards from the facial opening.
// The crown follows head pitch. The gathered lower wrap instead meets the shoulder line.
M henna(0x702a2a,WRAP,-1),umber(0x44191e,WRAP,-1),brickScarf(0x79302c,WRAP,-1),threadScarf(0x954032,WRAP,-1);
void headscarf(V f,Basis faceB,V collar,Basis body,float bow,float wave){
 // Forehead, temples, cheeks and chin, in head-local millimetres.
 // C1-rounded forehead plateau eliminates the top-center V peak while showing soft parted hair.
 const float line[][5]={{0,0,76.5f,88.f,0},{.09f,22.f,73.5f,85.5f,0},{.19f,42.f,58.f,78.f,0},{.30f,54.f,39.f,68.f,0},{.42f,62.f,15.f,49.f,0},{.53f,64.2f,-10.f,46.f,0},{.64f,61.f,-38.f,50.f,0},{.755f,51.5f,-67.f,60.f,0},{.86f,38.f,-92.f,73.f,0},{.94f,19.f,-106.f,90.f,0},{1.f,0,-110.f,92.f,0}};
 auto at=[&](float x,float y,float z){return f+faceB(x,y,z)*.001f;};
 auto surface=[&](float a,float t,float R){
  float q=acosf(cosf(a))/pi,s=sin(a),c=cos(a);
  float x0=profile(line,q,1)*(s>0?1:-1),y0=profile(line,q,2),z0=profile(line,q,3);
  float w=bellcurve(q/.13f);
  // Subtle natural drapery pleats concentrated toward the cheek & jaw gather.
  float pleat=(1.15f+2.65f*S(.44f,.929f,q))*sin(18.7f*a+1.65f*t+4.1f*s)*(1.f-t);
  float ripple=.65f*sinf(9.2f*a-6.4f*t+.8f)*sinf(pi*t);
  float back=sin(pi*t),extra=R+pleat+ripple;
  float start=S(.0f,.284f,t);
  float angle=1.571f*sat((t-.28f)/.72f);
  float x=mix(x0,(92.5f+extra)*s,start)*cosf(angle);
  float y=mix(y0,-8.0f+(150.f+extra)*c,start)*cosf(angle)-.31f*t*159;
  float z=mix(z0+R+3.5f*w+4.5f,-19.f,S(-.021,.46,t));
  z-=133.f*sinf(angle);
  z+=4.8f*cosf(t*10.7f+a*.58f)*back;
  x+=s*R*(1.f-start);
  y+=c*R*(1.f-start);
  x*=1.f+.024f*c;
  return at(x,y,z);
 };
 patch(96,44,[&](float u,float t){return surface((u-.5f)*tau,t,0);},[&](float u,float v){
  float a=(u-.5f)*tau;
  float fold=sin(2.4f*sin(a*.98f)+v*17.4f+1.97f*a);
  return henna*(.98f+.085f*fold+.048f*cosf(a*12.17f+13*v));
 },true);
 // Softly turned overlapping hem and delicate double-row running stitch.
 patch(96,9,[&](float u,float t){return surface((u-.5f)*tau,.122f*t,1.5f+2.05f*sinf(pi*t));},
 [&](float u,float t){return t>.84f?umber*.86f:brickScarf*(.94f+.09f*sinf(pi*t));},true);
 strand(84,[&](float v){return surface((v-.5f)*tau,.008f,2.35f);},.00125f,.00125f,umber,5);
 strand(76,[&](float v){return surface((v-.5f)*tau,.026f,3.52f);},.00046f,.00050f,threadScarf,4);
 strand(76,[&](float v){return surface((v-.5f)*tau,.046f,3.38f);},.00038f,.00040f,threadScarf*.88f,4);
 // Refined natural drapery wrapping smoothly under the jaw & onto the collarbone (no puffy clay ring).
 MotionSample ms=motionAt(playhead);
 auto neck=[&](float a,float t,float extra){
  float x=sinf(a),z=cosf(a),front=max(0.f,z);
  float c=.38f*sq(front)+.14f*front;
  float b=.009f*cosf(a-1.83f*t)+.0038f*sinf(4*a+1.379f*t);
  float roll=t*4.09f+.294f*sinf(a+.29f)+.226f*sinf(a*2.f-1.343f*t);
  float fold=.0052f*sinf(roll*tau)+.0024f*sinf(roll*12.56f)+.0016f*cosf(a*9.f+t*15.f)*sinf(pi*t);
  V pt=at((82+1000*(extra+.0022f*sin(a*9.7f)))*x,-27.f-68*front-20*z,(117+1000*extra)*z-15);
  V bottom=collar+body((.112f+.022f*t+.015f*sinf(a+.1f)+extra)*x,.012f-.115f*c-.016f*x-.020f*sq(front)+b,(.118f+.014f*front+extra)*z+.0035f);
  V q=mix(pt,bottom,t);
  V lateral=unit(mix(faceB.H*x+faceB.F*z,body.H*x+body.F*z,t));
  q+=lateral*(sinf(t*pi)*(.0088f+fold+(.0062f*t)*cosf(2*a)+.0042f*front));
  q+=body.U*((-.032f*front+.008f*cosf(2*a+t*2.12))*sinf(pi*t));
  // Subtle edge flutter from the cold breeze on the lower scarf drape.
  float flutter=t*t*(1.f-front*.5f);
  q+=body.H*(ms.shawlX*.28f*flutter)+body.F*(ms.shawlZ*.24f*flutter);
  return q;
 };
 patch(88,60,[&](float u,float t){return neck(tau*(u-.5f),t,0);},
 [&](float u,float t){
    float a=tau*(u-.5f),v=t*4.09f+.294f*sinf(a+.29f)+.226f*sinf(a*2-1.343f*t);
    return henna*(.88f+.145f*sinf(tau*v)+.075f*cosf(tau*v+.86f));
 },true);
 for(int k=0;k<3;k++){
   auto rim=[&](float u,float v){
    float a=(u-.5f)*tau,t=.25f+.239f*k-.0447f*sinf(a*1.39f+k*.97f)+.134f*v;
    return neck(a,t,.002f+.0068f*sinf(v*pi));
   };
   patch(72,7,rim,[&](float u,float v){return brickScarf*(.78f+.16f*cosf(pi*(v-.487f)));},true);
   strand(56,[&](float u){return rim(u,.96f);},.00135f,.00125f,umber,5);
 }
}
