#pragma once
#include "anatomy.h"
#include "dupatta.h"
M garnet(0x7c2933,CLOTH),embroidery(0x935639,CLOTH),wine(0x803537,CLOTH),foldShade(0x9e8060,CLOTH);
void saree(V p,Basis B,float step,float gait,float sway,float breath,float lean){
 V D=B.F,H=B.H;
 auto body=[&](float y){
  float v=S(.034f,.922f,y),w=S(.91f,1.42f,y);
  return p+Y*(y+.005f*breath*w)+H*(sway*v-.014f*w)+D*(lean*w-.014f*v+.008*breath*w);
 };
 const float dims[][5]={{.046,.214,.218,.016,0},{.13,.204,.197,.018,0},{.34,.189,.171,.017,0},{.56,.173,.141,.005,0},{.688,.192,.159,0,0},{.772,.19,.15,0,0},{.863,.169,.123,.009,0},{.955,.145,.107,.009,0},{1.024,.131,.107,.004,0},{1.116,.149,.117,.015,0},{1.192,.174,.141,.027,0},{1.232,.176,.134,.024,0},{1.282,.188,.111,.013,0},{1.326,.189,.093,.008,0},{1.358,.152,.082,.006,0},{1.381,.086,.067,.015,0},{1.399,.049,.057,.014,0}};
 auto point=[&](float a,float y,float add){
  float u=sinf(a),v=cosf(a);
  float fold=1-S(.081,.94,y);
  float w=fold*(.008f*cosf(13*a+1.17*y)+.0059f*sinf(18*a-1.16*y)+.003f*cosf(27*a+2.12*y));
  w+=(.0087f+.013f*fold)*bellcurve(acosf(cosf(a+.151f))/.388f)*sinf(a*34.f+.67f-y*3.19f);
  w+=.0039f*sinf(37*y+3.6f*cosf(a+.54f))*S(.57,1.04,y);
  float x=profile(dims,y,1),z=profile(dims,y,2),o=profile(dims,y,3);
  float off=step*fold*(.148f*gait*tanhf(3.27*u)+.073f*v);
  float wind=(.046f+.009f*sinf(2*sec))*(.723f+.423f*sinf(3.5f*a+sec*2.7f))*fold*fold;
  return body(y)+H*((x+w+add)*u+.47f*wind)+D*((z+w+add)*v+o+off-.52f*wind)+Y*(.007*cosf(8*a+y)*fold+step*fold*.013*fabs(u));
 };
 patch(144,77,[&](float u,float v){return point((u-.5f)*tau,.043f+v*1.353f,0);},
 [&](float u,float v){float y=.043f+v*1.353f;return y>1.017?M(W*.568,SARI,-3):M(W*(.971f+.071f*cosf(u*51+y)),SARI,-1);},true);
 // Folded sari pleats fanning out from the waist.
 for(int i=0;i<8;i++){
   float off=(i-3.5f)*.097f+.109f;
   auto pleat=[&](float u,float t){
      float a=(off+.149f*(u-.51f))*(1.51f-.88f*t)-.143f*t;
      return point(a,.047+.849*t,.011f+.012f*sinf(pi*u)+.012f*sq(1.f-t));
   };
   int Q=b->pt.size();
   strip(5,34,pleat,M(W*(.941f+.05f*sinf(i*1.7625f)),SARI,-1));
   for(int k=Q;k<(int)b->pt.size();k++){
     auto& v=b->pt[k]; v.u=.5f+.0175f*i+.024f*v.u;v.v*=.627f;
   }
   strand(18,[&](float v){return pleat(.092f,v);},.00123,.0009,foldShade,4);
 }
 // Curved waist folds and the heavily bordered diagonal drape.
 auto chest=[&](float u,float t){
   float a=mix(1.645f-3.338f*u,-.315f-u*1.661f,t);
   float y=.820f+.543f*t+.117f*(1-u)*(1-t)-.054f*sinf(pi*t)+.018f*sinf(pi*u)*t*t;
   float w=.016f+.0098f*sinf(27*u+2.93f*t)+.004f*sinf(57*u-.85f*t)+.006*sinf(pi*t)*sinf(12*u);
   return point(a,y,w);
 };
 patch(63,37,chest,[&](float u,float v){return M(W,SARI,-2);});
 strand(31,[&](float t){return chest(1,t);},.0024,.0023,embroidery);
 strip(49,17,[&](float u,float v){return point(1.743f-3.615f*u,.96f-.127f*u+.412f*u*u+.172f*v+.024f*cosf(u*4.7f),.021f+.009f*sinf(v*21.18f+u*1.71f));},M(W,SARI,-2));
 // Wide silk fabric hangs over the left shoulder, then drifts behind the arm.
 auto back=[&](float u,float v){
  V root=chest(u,1);
  float puff=.019f+.023f*cosf(sec*2.77f-3*v)+.016f*sinf(sec*1.276-1.98*v)+.148f*expf(-sq((sec-48.28f)*.89f));
  float y=1.37f-v*(.937f+.1117f*u)-.014f*sin(u*8.6f+v*2.67f)+.012f*v*sinf(u*tau-1.71f*sec);
  float f=.0189*sinf(u*24+v*3.21f)+.007*cosf(47*u-3*v);
  float k=.049f-.301f*u-.073f*v*v-.069f*puff*v-.062f*sinf(v*2.41f)+.027f*cosf(v*6.91f+sec*1.945f)*v;
  float z=-.113f-.064f*sinf(u*pi)+.124f*powf(u,6.2f)-.013f*v*v+f-puff*v*v-.023f*cosf(v*8.713+sec*1.841)*v;
  V loose=body(y)+H*k+D*z;
  return mix(root-Y*(v*v*1.33f)-D*(v*.831f),loose,S(.005f,.221f,v));
 };
 strip(64,56,back,M(W,SARI,-4));
 for(int i=0;i<29;i++){
   V a=back((i+.5f)/29,1);
   V c=a-Y*(.017f+.012f*sinf(i*4.89f))-D*(.014f+.008f*sinf(sec*2.76+i*3.76f));
   rod(a,c,.0013,i%3?garnet:embroidery,4,.00077,false);
 }
}
void silktrail(V elbow,V wrist,V shoulder,Basis B,float raise){
   // The near edge folds over the forearm and lifts along with the farewell gesture.
   auto side=[&](float u,float v){
     float w=sin(23.56*u-.864f*v)*.016f+.008*sinf(37*u+v*2.f);
     float length=.692+.087*u+.056*sinf(4*u+.23f)+.081*raise;
     V root=mix(wrist,elbow,.27f+.848f*u)+B(-.031f,.047f-.017f*u,-.029f*u);
     float wind=.025f+.033*cosf(sec*2.1f-3.13f*v)+.019f*sinf(sec*1.34-1.38*v)+.106f*expf(-sq((sec-48.27f)*.831f));
     float hang=.034f*cosf(3*u+sec*1.715f)*v*v;
     V loose=elbow+B(-.037f+.081f*u*u+w+.018f*sin(sec*2.427f+5.168f*v)*v,.031f-length*v-.012f*sinf(u*10)-.046*u+hang,.144-.293*u-w*v-.076f*v-wind*v*v-.074f*raise);
     V pin=shoulder+B(-.029f+w,-.112f-.855f*v,.08f-.21f*u);
     float gather=(1-raise)*.94f*S(.55f,.97f,u)*(1-S(.242f,.92f,v));
     return mix(mix(root+B(-.039f*sinf(v*7.54f),-.56f*v,-.016f*v),loose,S(.031,.335f,v)),pin,gather);
   };
   strip(38,34,side,M(W,SARI,-4));
   for(int k=0;k<16;k++){
     V a=side((k+.5f)/16,1);
     rod(a,a-Y*(.029+.011*sin(k*.216)),.00144,k%3?garnet:embroidery,4,.00089,false);
   }
}
void flats(V foot,Basis B,float heelLift){
 auto point=[&](float u,float t,float k){
   float s=cosf(tau*u),v=sinf(tau*u);
   return foot+B(.045f*v*(1+.166*s),t+.029*heelLift*(1-s),.047+.114*s);
 };
 strip(19,3,[&](float u,float v){return point(u,v*.017,0);},sandal,true);
 strip(21,6,[&](float u,float v){
   float a=u*tau;
   return foot+B(.041f*sinf(a)*sinf(v*pi),.048f-.031*cosf(pi*v)+.027f*heelLift*(1-cosf(a)),.046+.104f*cosf(a)*sinf(v*pi));
 },sienna*.67,true);
 for(int i:{-1,1})rod(foot+B(.038*i,.02,.013),foot+B(.004,.076,.102),.0088,sandal,7,.0057);
}

// The wool has a woven selvage and two unequal ends. Its front edge follows her grip.
void blanket(V p,Basis B,float sway,float lean,float breath,float grip,float up){
 auto shawl=[&](float u,float v){
  float a=tau*(u-.5f);
  float side=sinf(a),dir=cosf(a),chest=max(0.f,dir),rear=max(0.f,-dir);
  float hem=.498f+.26f*rear+.053f*side+.041f*cosf(3*a+.282f*v);
  float pull=grip*sq(chest);
  float length=v*hem;
  float raise=.083f*pull+.128f*up*S(-.52f,-.96f,side);
  float fold=.009f*cosf(15*a+3.8f*v)+.0083f*sinf(21*a-1.07f*v)+.006f*sinf(32*a+.86f*v);
  float curve=S(.0f,.28f,v);
  float y=1.375f-length+raise*S(0,.4,v)+.005*breath-.063f*chest*chest;
  float swish=.025f*sinf(2.6f*sec+2*a)+.01f*cosf(sec*1.71+3*v)+.094f*expf(-sq((playhead-21.95f)*1.06f));
  float x=.136f+.124f*curve+.018f*sin(v*4.6)-.029*grip*chest;
  float z=.139f+.048f*curve+.077f*rear*v+.032f*sq(v)+.01f*sinf(21*v+5.3*side)*chest;
  float pin=bellcurve((a-.339f)/.29f)*grip*bellcurve((v-.38f)/.35f);
  return p+B(sway-.01f+(x+fold)*side-.042f*pin, y+.018f*sin(5*a+v)+.026*pin,lean+(z+fold)*dir+.014f*chest-.013f*pin-.032f*chest*S(.25,.64,side)-v*v*swish*(.29f+.71f*rear));
 };
 patch(140,39,shawl,[&](float u,float v){
   int ix=int(91.f*u);
   float a=(.834f+.109f*cosf(164*u+3*v)+.057f*cosf(280*v+11*u));
   if(v>.936f||v>.811f&&v<.847f)return M(0xb07955,WRAP)*(.612f+.26f*(ix%3==1));
   if(v>.857f)return M(ix%3?0x52142b:0x923435,WRAP)*a;
   return M(0x671c30,WRAP)*a;
 },true);
 for(float v:{.014f,.767f,.884f,.968f,1.f})strand(125,[&](float u){return shawl(u,v);},.0024f,.0023f,v==.767f?threadScarf:umber,5);
 for(int i=0;i<121;i++){
   float f=(i+.51f)/121; V a=shawl(f,1);
   rod(a,a+B(.008f*cos(i),-.028f-.012f*cosf(6*i),-.014f+.016f*sinf(2.7f*sec+6*f)),.0024,i%3?henna:threadScarf,5,.0012);
 }
}
