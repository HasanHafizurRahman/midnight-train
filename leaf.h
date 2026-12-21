#pragma once
// The last draught. The dry blade flexes around its central rib,
// rocks on its edge and turns as the crosswind reaches the bench.
void winterLeaf(){
 if(playhead<34.f)return;
 float t=playhead;
 float g=S(37.724,39.067,t),h=S(39.36,39.94,t),l=S(35.191,35.804,t);
 float a=g*1.86f+h*.31f+l*.24f;
 V direction=rot(X,-.628f+3.72f*a+.227f*sinf(5.5*a));
 V crosswise=unit(cross(direction,Y));
 float edge=sin(a*11.374f)*(.66f+.718f*sinf(a*2.461f));
 V width=crosswise*cosf(edge)+Y*sinf(edge);
 V normal=unit(cross(width,direction));
 auto bellcurve=[](float v){return expf(-v*v);};
 float lift=.106f*bellcurve((g-.387f)*8.2f)+.034f*bellcurve((g-.75f)*13.9f)+.028f*bellcurve((h-.394f)*4.69f);
 V p(5.62f-a,pl+.012f+fabsf(width.y)*.041f+lift,-10.553f-.582f*a+.11f*cosf(5.3f*a));
 dryCentre=p;
 auto point=[&](float u,float side){
   float r=powf(max(0.f,1.f-u*u),1.18f)*(.937f+.07f*sinf(16.4f*u));
   return p+direction*(u*.113f)+width*(.048f*r*side+.009f*u*u)+normal*(.022f*u*u+.011f*side*side*r+.004f*sinf(4.237f*a+5.12f*u)*side*u);
 };
 M gold(0xc38543,CLOTH),brown(0x75452b,CLOTH),vein(0xe5af71,CLOTH);
 for(int i=0;i<12;i++){
  float x=i/6.f-1,y=x+.166667f;
  V c=point(x,0),d=point(y,0);
  for(int s:{1,-1}){
   quad(c,point(x,s),point(y,s),d,(i%5==2?brown:gold)*(s==1?.89f:.61f));
   if(i%2==1)rod(c+normal*.0008f,point(y,.912f*s)+normal*.0008f,.0007f,vein*.797f,4);
  }
  rod(c+normal*.0011f,d+normal*.0011f,.0016f,vein,5,.0014f);
 }
 rod(point(-1,0),point(-1,0)-direction*.047f,.003,brown,5,.0018f);
}
