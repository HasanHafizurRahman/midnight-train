#pragma once
#include "weather.h"
// Railway coordinates in metres. The traveller stays on Platform 1.
struct FrameSpec {V eye,at;float lens;};
struct View {float t0,t1; int n; float exposure,iris; FrameSpec start,end;};
vector<View> track;
void loadTrack(){
 string path=width>height?"land.cam":"port.cam";
 if(getenv("ANGLES")) path=getenv("ANGLES");
 ifstream f(path);
 for(string s;getline(f,s);){
  if(!s.size()||s[0]=='#')continue;
  istringstream line(s);View v;
  line>>v.t0>>v.t1>>v.n>>v.exposure>>v.iris;
  for(FrameSpec* p:{&v.start,&v.end})
   line>>p->eye.x>>p->eye.y>>p->eye.z>>p->at.x>>p->at.y>>p->at.z>>p->lens;
  if(line.fail()){cerr<<"Check "<<path<<": "<<s<<endl;exit(1);} track.push_back(v);
 }
}
// Physical acceleration of the penultimate coach. All cameras share a single clock.
float acting(float t){
 if (t<7) return 5*t/7.f;
 if (t<13) return 5+(t-7);
 if (t<19) return 11+(t-13);
 if (t<24) return 17+1.52*(t-19);
 if (t<30) return 24.6f+(t-24)*1.067f;
 return 31.002f+(t-30);
}
float windowAt(float t){
 float u=t-7;
 float z=1.33f+.404f*u+.015f*u*u;
 float v=max(0.f,t-12.6f);
 return z+.229f*v*v-.159f*sq(max(0.f,v-9.f));
}
#include "motion.h"
void direct(float t){
 if(track.empty())loadTrack();
 if(!motionReady)bakeMotion();
 playhead=t;sec=acting(t)+26.f;
 carZ=windowAt(t)-hero;
 speed=(windowAt(t+.004f)-windowAt(t-.004f))*125.f;
 tailZ=carZ-engineLen-coaches*coachLen;
 for(auto&v:track)if(t>=v.t0&&t<v.t1){
   shotid=v.n;float u=(t-v.t0)/(v.t1-v.t0),w=.54f*u+.46f*S(0,1,u);
   if(shotid==16)w=S(0.f,.695f,u);
   if(shotid==15)w=.67f*u+.33f*S(0,1,u);
   V from=mix(v.start.eye,v.end.eye,w);
   V to=mix(v.start.at,v.end.at,w);
   float fov=mix(v.start.lens,v.end.lens,w);
   if(shotid==13){from.z=carZ+hero+.126f;from.y+=.004f*sinf(14.f*t)+.0029f*cosf(33.201f*t);from.x+=.009f*cosf(4.157f*t);}
   cam.aim(from,to,fov,0,v.iris);
   if(shotid==10)cam.focus=dot(cam.fw,V(6.027f,3.871f,3.56f)-from);
   else if(shotid==13)cam.focus=dot(cam.fw,V(2.574f,2.244f,1.68f)-from);
   exposure=v.exposure;
   return;
 }
 cerr<<"MISSING VIEW "<<t<<endl;exit(3);
}
