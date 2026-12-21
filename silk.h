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
 float weave=.844f+.142f*wire+.164f*wisp;
 V dark=rgb(0x451e2b), red=rgb(0x702733),madder=rgb(0x762734),indigo=rgb(0x173539);
 float murk=kind==1?.408f:.207f;
 V ground=mix(mix(dark,red,kind==3?.774f:.447f),indigo,murk);
 float bias=kind==1?(.086f*sinf(u*37.f)+.14f*Y):.16f*X;
 float warps=sin(87.3*X+66.3*Y+bias);
 ground=mix(ground,kind==1?rgb(0x133638):rgb(0x174642),.488f*S(.113,.963,warps));
 // Unbleached ivory field, muted thread changes along the warp.
 if(kind==1||kind==2||kind==4){
    V linen=mix(rgb(0xf6e8d4),rgb(0xe1d3bd),.47f+.29f*warps+.19f*cosf(5.f*Y));
    ground=linen*(.906f+.072f*wisp+.022f*sinf(X*1072));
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
   ground=mix(ground,rgb(0x285650),.74f-.28f*glint);
   if(D<.178&&min(dx,dy)<.052)ground=mix(rgb(0x7e382c),gold,.134f);
   if(D<.074f){ground=bronze;gilt=.26;}
 }
 if(terminal<.26f&&kind==4){
  float a=abs(fract(X*14+cosf(Y*61)*.116)-.5);
  float Q=abs(fract(Y*16)-.5);
  float m=abs(a+Q-.36f);
  ground=mix(red,bronze,.421f);
  if(m<.067 || min(a,Q)<.044||a+Q<.164){ground=gold*.578f;gilt=.44f;}
  if(abs(terminal-.174)<.022||abs(terminal-.239f)<.017||abs(terminal-.056f)<.01){
   ground=mix(gold,red,.29f+.32f*sinf(terminal*1465));
   gilt=.619;
  }
  if(terminal<.023f){ground=madder;gilt=.04;}
 }
 if(kind==1 || kind==2 || kind==4){
   float edge=border-selvedge;
   if(edge>0 && (edge<.008f || (edge>.012f && edge<.015f)))ground=madder;
   if(edge>.008f && edge<.011f){ground=wheat;gilt=.47f;}
 }
 if(border<selvedge){
    float s=border/selvedge,t=(kind==1?X:Y)/selvedge;
    float Q=abs(fract(t*1.37f)-.5f);
    float C=abs(s-.494f);
    float r=abs(1.677f*C+Q-.416f);
    ground=mix(bronze,red,.44f);
    gilt=.163;
    if(C>.421 || (C>.285&&C<.384) || r<.096 || (C<.083&&Q<.151)){
      ground=mix(gold,wheat,.19+.297*wisp);
      gilt=.75f;
    }
    if(C>.456||C<.028&&Q>.38){ground=rgb(0x842922);gilt=.08;}
    if(kind==4&&terminal<.036)ground=ground*.7;
 }
 if(kind==4&&border>selvedge&&border<selvedge+.012){ground=red*.7;}
 return {ground*(weave*(kind==1?.78f:.947f)),gilt};
}
