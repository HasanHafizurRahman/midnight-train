#pragma once
// Jamdani motifs are evaluated in cloth coordinates. They stay in the weave as the folds open.
struct Silk {
 V albedo; float gilt;
};
Silk brocade(float u,float v,int kind){
 float X=u,Y=v,border=1.f,terminal=1.f;
 if(kind==1){ // pleated lower half
  X=1.25f*u;Y=1.365f*v;
  border=Y;terminal=Y;
 }else if(kind==2){ // diagonal wrap
  X=u*.601;Y=v*.707;
  border=(1-u)*.446f;terminal=3;
 }else if(kind==3){ // blouse
  X=u*.426f;Y=v*.37f;terminal=3;border=1;
 }else if(kind==4){ // hanging pallu
  X=u*.381f;Y=v*.987f;
  border=min(u,1.f-u)*.413f;terminal=(1-v)*.919f;
 }else if(kind==5){
  X=u*.3f;Y=v*.201f;terminal=3;border=(1-v)*.303f;
 }
 float wire=value(V(X*507.f,Y*743.f,91.107f)),wisp=value(V(X*982,Y*151,13.37));
 float warpThread=.5f+.5f*sinf(X*1620.f+wisp*1.7f),weftThread=.5f+.5f*sinf(Y*1790.f+wire*1.9f);
 float interlace=.88f+.07f*warpThread+.07f*weftThread-.04f*fabsf(warpThread-weftThread);
 float weave=(.836f+.132f*wire+.144f*wisp)*interlace;
 V dark=rgb(0x451e2b), red=rgb(0x702733),madder=rgb(0x762734),indigo=rgb(0x173539);
 float murk=kind==1?.408f:.207f;
 V ground=mix(mix(dark,red,kind==3?.774f:.447f),indigo,murk);
 float bias=kind==1?(.086f*sinf(u*37.f)+.14f*Y):.16f*X;
 float warps=sin(87.3*X+66.3*Y+bias);
 ground=mix(ground,kind==1?rgb(0x133638):rgb(0x174642),.488f*S(.113,.963,warps));
 // Unbleached ivory field, muted thread changes along the warp.
 if(kind==1||kind==2||kind==4){
    V linen=mix(rgb(0xf6e8d4),rgb(0xe1d3bd),.47f+.29f*warps+.19f*cosf(5.f*Y));
    ground=linen*(.902f+.064f*wisp+.024f*sinf(X*1072)+.022f*(warpThread-weftThread));
 }
 V gold=rgb(0xae714b),bronze=rgb(0x77372a),wheat=rgb(0xd09664);
 float selvedge=kind==4?.059f:(kind==1?.057f:.045f);
 float gilt=0;
 float cell=.085f;
 float y=Y/cell+.493f*X;
 float x=X/cell*1.13f+.5f*floor(y);
 float dx=abs(fract(x)-.5f),dy=abs(fract(y)-.5f);
 float D=dx+dy*.864f;
 float glint=S(.013f,.076f,abs(dx-dy));
 if(D<.287f){
   float petal=S(.287f,.252f,D);
   ground=mix(ground,rgb(0x285650),petal*(.76f-.26f*glint));
   if(D<.192f&&min(dx,dy)<.056f){
     float zari=.7f+.3f*warpThread;
     ground=mix(rgb(0x7e382c),gold,.18f*zari);
     gilt=.18f*zari;
   }
   if(D<.082f){ground=mix(bronze,gold,.28f*weftThread);gilt=.34f;}
 }
 if(terminal<.26f&&kind==4){
  float a=abs(fract(X*14+cosf(Y*61)*.116)-.5);
  float Q=abs(fract(Y*16)-.5);
  float m=abs(a+Q-.36f);
  ground=mix(red,bronze,.421f);
  if(m<.067 || min(a,Q)<.044||a+Q<.164){ground=gold*(.578f+.14f*weftThread);gilt=.48f;}
  if(abs(terminal-.174)<.022||abs(terminal-.239f)<.017||abs(terminal-.056f)<.01){
   ground=mix(gold,red,.29f+.32f*sinf(terminal*1465));
   gilt=.65f;
  }
  if(terminal<.023f){ground=madder;gilt=.04;}
 }
 if(kind==1 || kind==2 || kind==4){
   float edge=border-selvedge;
   if(edge>0 && (edge<.008f || (edge>.012f && edge<.015f)))ground=madder;
   if(edge>.008f && edge<.011f){ground=wheat;gilt=.52f;}
 }
 if(border<selvedge){
    float s=border/selvedge,t=(kind==1?X:Y)/selvedge;
    float Q=abs(fract(t*1.37f)-.5f);
    float C=abs(s-.494f);
    float r=abs(1.677f*C+Q-.416f);
    ground=mix(bronze,red,.44f);
    gilt=.18f;
    if(C>.421 || (C>.285&&C<.384) || r<.096 || (C<.083&&Q<.151)){
      ground=mix(gold,wheat,.19f+.297f*wisp+.12f*warpThread);
      gilt=.80f;
    }
    if(C>.456||C<.028&&Q>.38){ground=rgb(0x842922);gilt=.08;}
    if(kind==4&&terminal<.036)ground=ground*.7;
 }
 if(kind==4&&border>selvedge&&border<selvedge+.012){ground=red*.7;}
 return {ground*(weave*(kind==1?.78f:.947f)),gilt};
}
