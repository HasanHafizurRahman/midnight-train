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
 const float dims[][5]={{.046,.218,.196,.014,0},{.13,.208,.182,.015,0},{.34,.192,.162,.014,0},{.56,.176,.140,.007,0},{.688,.184,.148,.002,0},{.772,.182,.142,.002,0},{.863,.164,.120,.007,0},{.955,.142,.105,.007,0},{1.024,.130,.104,.004,0},{1.116,.146,.113,.014,0},{1.192,.168,.133,.024,0},{1.232,.170,.127,.021,0},{1.282,.178,.106,.012,0},{1.326,.176,.089,.008,0},{1.358,.144,.079,.006,0},{1.381,.084,.065,.014,0},{1.399,.048,.055,.013,0}};
 MotionSample ms=motionAt(playhead);
 auto point=[&](float a,float y,float add){
  float u=sinf(a),v=cosf(a);
  float fold=1-S(.081,.94,y);
  float w=fold*(.0075f*cosf(13*a+1.17*y)+.0055f*sinf(18*a-1.16*y)+.0028f*cosf(27*a+2.12*y));
  w+=(.0085f+.012f*fold)*bellcurve(acosf(cosf(a+.151f))/.388f)*sinf(a*34.f+.67f-y*3.19f);
  w+=.0036f*sinf(37*y+3.6f*cosf(a+.54f))*S(.57,1.04,y);
  float x=profile(dims,y,1),z=profile(dims,y,2),o=profile(dims,y,3);
  float off=step*fold*(.148f*gait*tanhf(3.27*u)+.073f*v);
  // Couple saree hem drift to pre-baked train slipstream & damped inertia.
  float wind=(.014f+.026f*ms.gust+fabsf(ms.hemLag)*1.2f)*(.74f+.36f*sinf(3.5f*a+sec*2.4f))*fold*fold;
  return body(y)+H*((x+w+add)*u+.42f*wind+ms.hemLag*fold*fold*.65f)+D*((z+w+add)*v+o+off-.55f*wind)+Y*(.006*cosf(8*a+y)*fold+step*fold*.013*fabs(u));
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
 // Wide silk pallu hangs softly downward by gravity alongside her hip (no stiff cardboard loop).
 auto back=[&](float u,float v){
  V root=chest(u,1);
  float ripple=.008f*sinf(u*16.f+v*5.4f-sec*2.2f)+.005f*cosf(u*29.f-v*3.8f);
  float fall=v*v;
  float y=1.355f-v*(.895f+.085f*u)-.010f*sinf(u*8.6f+v*2.67f);
  float k=.026f-.182f*u-.022f*fall+ms.palluX*fall*1.45f+ripple*.4f*v;
  float z=-.098f-.034f*sinf(u*pi)+.065f*powf(u,5.f)+ms.palluZ*fall*1.35f+ripple*.6f*v;
  V loose=body(y)+H*k+D*z;
  return mix(root-Y*(v*.88f)-D*(v*.18f),loose,S(.02f,.24f,v));
 };
 strip(64,56,back,M(W,SARI,-4));
 for(int i=0;i<29;i++){
   V a=back((i+.5f)/29,1);
   V c=a-Y*(.018f+.010f*sinf(i*4.89f))+H*(ms.palluX*.28f)+D*(ms.palluZ*.25f-.006f*sinf(sec*2.5f+i*3.4f));
   rod(a,c,.0013,i%3?garnet:embroidery,4,.00077,false);
 }
}
void silktrail(V elbow,V wrist,V shoulder,Basis B,float raise){
   // The near edge folds softly over the forearm, trailing with damped silk inertia.
   MotionSample ms=motionAt(playhead);
   auto side=[&](float u,float v){
     float w=sin(23.56*u-.864f*v)*.011f+.005f*sinf(37*u+v*2.f);
     float length=.66f+.07f*u+.045f*sinf(4*u+.23f)+.065f*raise;
     V root=mix(wrist,elbow,.27f+.848f*u)+B(-.024f,.040f-.015f*u,-.022f*u);
     float fall=v*v;
     V loose=elbow+B(-.028f+.058f*u*u+w+ms.trailX*fall*1.35f,.025f-length*v-.010f*sinf(u*10)-.035f*u,.105f-.215f*u-w*v-.048f*v+ms.trailZ*fall*1.3f-.042f*raise);
     V pin=shoulder+B(-.024f+w,-.105f-.82f*v,.065f-.16f*u);
     float gather=(1-raise)*.94f*S(.55f,.97f,u)*(1-S(.242f,.92f,v));
     return mix(mix(root+B(-.026f*sinf(v*7.0f),-.54f*v,-.014f*v),loose,S(.035f,.34f,v)),pin,gather);
   };
   strip(38,34,side,M(W,SARI,-4));
   for(int k=0;k<16;k++){
     V a=side((k+.5f)/16,1);
     rod(a,a-Y*(.026f+.010f*sinf(k*.216f))+B(ms.trailX*.22f,0,ms.trailZ*.22f),.00144,k%3?garnet:embroidery,4,.00089,false);
   }
}
void flats(V foot,Basis B,float heelLift){
 auto point=[&](float u,float t,float k){
   float s=cosf(tau*u),v=sinf(tau*u);
   return foot+B(.045f*v*(1+.166*s),t+.029*heelLift*(1-s),.047+.114*s);
 };
 strip(24,4,[&](float u,float v){return point(u,v*.017,0);},sandal,true);
 strip(26,8,[&](float u,float v){
   float a=u*tau;
   return foot+B(.041f*sinf(a)*sinf(v*pi),.048f-.031*cosf(pi*v)+.027f*heelLift*(1-cosf(a)),.046+.104f*cosf(a)*sinf(v*pi));
 },sienna*.67,true);
 for(int i:{-1,1}){
   rod(foot+B(.038*i,.02,.013),foot+B(.004,.076,.102),.0088,sandal,8,.0057);
   rod(foot+B(.039*i,.02,.056),foot+B(-.022*i,.064,.082),.0062,sandal*.92f,7,.0048);
 }
}

// Sloping shoulder-to-hem wool shawl hugging real anatomy, reacting to train wake & fingertip pinch folds.
void blanket(V p,Basis B,float sway,float lean,float breath,float grip,float up,V pinchWorld=O){
 MotionSample ms=motionAt(playhead);
 // Express her right-hand fingertip grip point in shawl-local coords so creases radiate right from her fingers.
 V gripLocal=pinchWorld-p;
 float ga=atan2f(dot(gripLocal,B.H),max(.01f,dot(gripLocal,B.F)));
 auto shawl=[&](float u,float v){
  float a=tau*(u-.5f);
  float side=sinf(a),dir=cosf(a),chest=max(0.f,dir),rear=max(0.f,-dir);
  float hem=.46f+.22f*rear+.045f*side+.032f*cosf(3*a+.28f*v);
  float pull=grip*sq(chest);
  float length=v*hem;
  float raise=.068f*pull+.112f*up*S(-.48f,-.94f,side);
  // Smooth deltoid slope draping cleanly over both blouse shoulder caps (zero clipping, sleek silhouette).
  float shoulderSlope=-.010f*side*side*(1.f-S(.0f,.38f,v));
  float fold=.0075f*cosf(15*a+3.8f*v)+.0068f*sinf(21*a-1.07f*v)+.0045f*sinf(32*a+.86f*v);
  // Radiating tension pleats fanning out across her chest directly from her pinching fingertips!
  float da=acosf(clamp(cosf(a-ga),-1.f,1.f));
  float pinchEnv=grip*bellcurve(da/.34f)*bellcurve((v-.36f)/.30f);
  float pinchPleat=grip*bellcurve(da/.55f)*S(.0f,.28f,v)*(1.f-S(.65f,1.f,v))*.011f*sinf(da*24.f+(v-.36f)*12.f);
  float curve=S(.0f,.26f,v);
  float y=1.372f-length+shoulderSlope+raise*S(0,.42f,v)+.005f*breath-.042f*chest*chest+.022f*pinchEnv;
  // Clear chest saree drape & shoulder caps cleanly while dropping vertically (no barrel flare).
  float x=.166f+.038f*curve+.009f*sinf(v*4.2f)-.022f*grip*chest-.014f*S(.55f,1.f,v)*(1.f-rear*.5f);
  float z=.146f+.032f*curve+.046f*rear*v+.018f*sq(v)+.008f*sinf(18*v+4.8f*side)*chest;
  float swishV=v*v;
  return p+B(
   sway-.008f+(x+fold+pinchPleat)*side-.038f*pinchEnv+ms.shawlX*swishV*1.25f,
   y+.012f*sinf(5*a+v)+.014f*pinchEnv,
   lean+(z+fold+pinchPleat*.7f)*dir+.010f*chest-.018f*pinchEnv-.024f*chest*S(.25f,.64f,side)+ms.shawlZ*swishV*1.15f*(.32f+.68f*rear)
  );
 };
 // Anti-aliased woven borders & diamond selvedge are shaded per pixel in textilelight.h (tex=-2).
 strip(156,44,shawl,M(W,WRAP,-2),true);
 for(float v:{.014f,.767f,.884f,.968f,1.f})strand(136,[&](float u){return shawl(u,v);},.0021f,.0020f,v==.767f?threadScarf:umber,5);
 for(int i=0;i<141;i++){
   float f=(i+.51f)/141; V a=shawl(f,1);
   V tip=a+B(.006f*cos(i)+ms.shawlX*.35f,-.028f-.011f*cosf(6*i),-.008f+ms.shawlZ*.35f+.008f*sinf(2.7f*sec+6*f));
   rod(a,tip,.0021f,i%3?henna:threadScarf,5,.0010f);
   oval(a,W*.0026f,i%3?umber:threadScarf,5,4);
 }
}
