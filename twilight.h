#pragma once
// Single scattering integrated along the camera ray up to the first solid hit.
// A cold shallow layer travels along the ballast, beneath a more diffuse winter veil.
void fogVolumes(){
 int w=width/8,h=height/8;
 Picture flux,tauMap;flux.reset(w,h);tauMap.reset(w,h);
 bool book=shotid==15||shotid==16;
 float time=playhead;
 float postDep=S(19.5f,29.0f,time);
 V postCool=mix(W,V(.82f,.92f,1.08f),postDep);
 V postColdPool=mix(W,V(.88f,.97f,1.10f),postDep);
 float warmScatterFade=1.f-.12f*postDep;
 float warmFade=1.f-.16f*postDep;
 float veil=1.129f+.306f*(book?1.f:0.f)+.21f*S(14.f,21.f,time)+.073f*cosf(.69f*time);
 #pragma omp parallel for schedule(dynamic,5)
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  float x=(i+.5f)*width/w,y=(j+.5f)*height/h;
  V d=cam.ray(x,y);float m=min(87.f,depth[(int)y*width+(int)x]/dot(cam.fw,d));
  V st=cam.eye,out;float transmit=1.f;
  float sd=rnm(j*354721u+i);
  const int count=36;
  for(int k=0;k<count;k++){
   float u=(k+.466f+sd*.216f)/count,dist=(.437f*u+.563f*u*u)*m;
   V p=st+d*dist;float step=m*(.437f+1.126f*u)/count;
   float q=p.y;
   float tracks=S(3.95f,.58f,p.x);
   float outside=max(tracks,S(4.39f,5.61f,q));
   float low=expf(-sq((q-(1.03f-.361f*tracks))*.959f));
   float gust=sin(.126f*p.z-.358f*time)+.54f*sinf(.328f*time+.677f*p.x);
   V wind(p.x*.238f-time*.176f, q*.853f+gust*.334f, p.z*.156f+time*.122f);
   float bank=.698f*value(wind)+.302f*value(wind*2.29f+V(.081f*time,0,0));
   float flecks=value(wind*4.79f+V(-.072f*time,.087f*time,3.86f));
   float fog=S(.322f,.766f,bank*.886f+flecks*.114f);
   float drift=sq(fog)*(.4f+.6f*low);
   float gap=S(.68f,4.75f,dist);
   float density=(.0041f+.0037f*fog+outside*(.0049f+.0174f*fog)+low*(.0132f+.093f*drift)*(.402f+.913f*tracks))*veil*gap;
   if(shotid==9) density+=.375f*S(15.5f,25.25f,dist)*S(2.64f,.821f,p.x);
   density+=(book||shotid==9?.034f:.019f)*outside*S(13.1f,48.f,dist)*(.537f+fog);
   float coach=p.z-tailZ;
   float roll=expf(-sq((coach+3.14f)*.124f)-sq((q-.785f)*1.316f))*S(5.04f,.419f,fabsf(p.x));
   density+=.089f*roll*(.574f+fog);
   float lane=abs(p.z-(roundf((p.z-startLit)/canopy)*canopy+startLit));
   V color=mix(V(.016,.042,.074),V(.023f,.063f,.116f),outside);
   float longitudinal=roundf((p.z-startLit)/canopy)*canopy+startLit;
   float mu=dot(d,unit(V(3.405f,4.35f,longitudinal)-p));
   float scatter=4*pi*(.71f*study::phaseHG(mu,.47f)+.29f*study::phaseHG(mu,-.246f));
   float bankLow=expf(-sq((q-1.12f)*1.49f));
   density+=.0089f*bankLow*gap*(.23f+1.08f*fog);
   color+=V(.011f,.048f,.091f)*bankLow*(.22f+fog*.895f);
   color*=.69f+.45f*fog+.31f*flecks;
   color+=V(.036,.057,.065)*low*(.51f+.98f*drift);
   if(book||shotid==9) {
    color*=.952f-outside*.264f;
    color+=V(.023f,.031f,.041f)*(outside*low*(fog-.47f));
   }
   color=color*postCool;
   // Amber pools under each hanging light; cold blue pools across the lines.
   float warmCol=0;
   if(p.x>.44f && p.x<8.f && q<4.72f){
    float sep=4.35f-q,cone=.256f+max(0.f,sep)*.603f;
    float d2=sq(p.x-3.405f)+sq(lane);
    warmCol=expf(-1.29f*d2/sq(cone))/(.71f+sq(sep)*.231f);
    color+=V(1,.476f,.146f)*((1.f-.28f*S(21.2f,22.9f,time))*warmScatterFade*1.475f*warmCol*scatter+(.183f*warmFade)/(1.38f+d2+sep*sep));
   }
   if(p.x<1.989f){
    float d2=sq(p.x+5.624f)+sq(lane-1.64f);
    color+=V(.143f,.283f,.391f)*postColdPool*(expf(-d2*.068f)*(.489f+.46f*low));
   }
   if(p.z<carZ-engineLen && coach>0 && p.x>1.24f&&p.x<4.85f){
    float e=expf(-sq((p.x-1.446f)*.799f)-sq((q-2.37f)*.878f));
    color+=V(.096f,.046f,.013f)*(e*(.737f+.256f*cosf(3.9517f*(p.z-carZ-hero))));
   }
   if(coach<.4f&&coach>-12.f){
    float r=sq(abs(p.x)-.99f)+sq(q-1.89f);
    color+=crimson*(1.88f*expf(-r*.956f)/(.684f+sq(coach)*.386f));
   }
   if(p.x>3.6f){float g2=sq(p.x-5.23f)+sq(q-2.57f)+sq(p.z-11.61f)*.45f;color+=fire*(3.418f*stallLight()/(1+g2*g2));} if(shotid==14){density*=.684f;if(q>4.3f)density*=.67f;}
   float postDepDens=1.f+postDep*(.12f+.05f*S(12.f,45.f,dist));
   density*=postDepDens;
   V beams=V(.02f,.061f,.104f)*postCool*(low*(.0012f+roll*.067f)*outside);
   beams+=V(1,.455,.123)*(.0253f*warmCol*scatter*(.218f+.765f*bank)*warmFade);
   study::step(out,transmit,density,color*density+beams,step);
   if(transmit<.019f)break;
  }
  flux.px[j*w+i]=out;tauMap.px[j*w+i]=V(transmit,0,0);
 }
 flux.blur(1,1);tauMap.blur(1,1);
 #pragma omp parallel for
 for(int j=0;j<height;j++)for(int i=0;i<width;i++){
  float u=(i+.5f)*w/width-.5f,v=(j+.5f)*h/height-.5f;
  int n=j*width+i;
  float t=tauMap.at(u,v).x;
  float cut=moving[n]==2?.632f:1.f;
  src.px[n]=src.px[n]*(1.f-cut*(1.f-t))+flux.at(u,v)*cut;
 }
}
