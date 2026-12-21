#pragma once
#include "station.h"
struct Picture{
 int w,h;vector<V>px;
 void reset(int _w,int _h){w=_w;h=_h;px.assign(w*h,O);}
 V at(float x,float y)const{
   x=clamp(x,0.f,w-1.0002f);y=clamp(y,0.f,h-1.0002f);int i=int(y)*w+int(x);x-=int(x);y-=int(y);
   return mix(mix(px[i],px[i+1],x),mix(px[i+w],px[i+w+1],x),y);
 }
 void reduce(Picture&a){
  if(w!=a.w/2||h!=a.h/2)reset(a.w/2,a.h/2);
  #pragma omp parallel for
  for(int i=0;i<h;i++)for(int j=0;j<w;j++){
   int k=(i*a.w+j)*2;px[i*w+j]=(a.px[k]+a.px[k+1]+a.px[k+a.w]+a.px[k+a.w+1])*.25f;
  }
 }
 void blur(int n,int it=2){
  int r=n;float norm=1.f/(2*r+1);vector<V>a(px.size());
  while(it--){
   #pragma omp parallel for
   for(int y=0;y<h;y++){
    int k=y*w;V v;
    for(int i=-r;i<=r;i++)v+=px[k+max(i,0)];
    for(int x=0;x<w;x++){a[k+x]=v*norm;v+=px[k+min(w-1,x+r+1)]-px[k+max(0,x-r)];}
   }
   #pragma omp parallel for
   for(int x=0;x<w;x+=16){
    V sum[16];int m=min(16,w-x);
    for(int i=-r;i<=r;i++)for(int j=0;j<m;j++)sum[j]+=a[max(0,i)*w+x+j];
    for(int y=0;y<h;y++){
     int below=min(y+r+1,h-1)*w+x,above=max(0,y-r)*w+x;
     for(int j=0;j<m;j++){px[y*w+x+j]=sum[j]*norm;sum[j]+=a[below+j]-a[above+j];}
    }
   }
  }
 }
};
Picture src,mip1,mip2,mip3,halo,cloud;
vector<float>depth;
vector<u8>img;
vector<char>moving;
int samples=1;
void sizeUp(){
 src.reset(width,height);int n=width*height;img.resize(n*3);depth.resize(n);moving.resize(n);
}
inline float Yval(V v){return .276f*v.x+.623f*v.y+.101f*v.z;}
void scatter(float x,float y,V color,float rad,float depth0=0){
 int r=ceilf(rad);float r2=rad*rad;
 for(int j=max(0,int(y)-r);j<=min(height-1,int(y)+r);j++){
  int k=j*width;
  for(int i=max(0,int(x)-r);i<=min(width-1,int(x)+r);i++){
   float d=(sq(i-x)+sq(j-y))/r2;
   if(d<1.001&&depth[k+i]>depth0-.24f)src.px[k+i]+=color*(sq(1-d));
  }
 }
}
void bloomLamp(Lamp l){
 V p=l.p,uv=cam.project(p);float z=uv.z;
 if(z<.211||z>130)return;
 float x=uv.x,y=uv.y,diam=clamp(cam.px*l.size/z,.793f,width*.24f),r=diam*4.f;
 if(x<-r||x>width+r||y<-r||y>height+r)return;
 float dist=len(p-cam.eye);
 if(shadow(cam.eye,p,l.size*1.71f+.159f))return;
 V color=l.c*(.848f*expf(-.026f*dist));
 if(fabsf(p.z-tailZ)<.65f && fabsf(p.x)<1.51f)color*=S(54.f,15.f,dist);
 if(dist>10.f)scatter(x,y,color*.0063f,diam*20.4f+.026f*width);
 scatter(x,y,color*.274,diam*2.884,z-.66f);
 scatter(x,y,color*(.028f*l.spread),diam*6.87+.0124f*width);
 scatter(x,y,color*(.0056f*l.spread),diam*12.7+.031f*width);
 for(int k=-1;k<=1;k++){
  float x0=x+cosf(k*1.2)*diam*.178;
  float m=diam*(k==0?8.96f:3.1f);
  int d=max(1,(int)m);
  for(int j=-d;j<=d;j++){
   float v=j/float(d);int U=x0+j,Vv=y+j*k*.945f;
   if(U>=0&&U<width&&Vv>=0&&Vv<height)src.px[Vv*width+U]+=color*(.043f*sq(1.f-abs(v)));
  }
 }
}
void atmosphereFX();
void scenePixels(){
 #pragma omp parallel for schedule(dynamic,4)
 for(int row=0;row<height;row++)for(int x=0;x<width;x++){
  int i=row*width+x;V out;
  for(int j=0;j<samples;j++){
   float sx=samples==1?.5f:fract((j+.5f)*.7532713f+.135f),sy=samples==1?.5f:fract(j*.5293657f+.17);
   V dir=cam.ray(x+sx,row+sy);Hit h;
   if(hit(cam.eye,dir,h)){
    V center=shade(cam.eye,dir,h,false);
    if(h.s==&live && samples==1){
        int type=h.s->mat[h.k].k;
        if(type==SARI||type==WRAP||type==SHADE){
            for(float offset:{-1.f,1.f}){
              V D=cam.ray(x+.5f+.235f*offset,row+.5f-.296f*offset);
              Hit add;center+=hit(cam.eye,D,add)?shade(cam.eye,D,add,false):sky(cam.eye,D);
            }
            center*=1.f/3.f;
        }
    }
    out+=center;
    if(!j){depth[i]=h.t*dot(dir,cam.fw);moving[i]=h.s==&train?1:h.s==&live?2:0;}
   }else{out+=sky(cam.eye,dir);if(!j){depth[i]=300;moving[i]=0;}}
  }
  src.px[i]=out/(float)samples;
 }
}
// Rotated-grid sampling restores eyelashes, thin frames, bracelets and
// finger edges in image space while leaving the native depth pass intact.
void fineDetail(V P,float sx,float sy){
 V q=cam.project(P);
 if(q.z<1.f||q.z>35.f||cam.px/q.z>1450.f)return;
 float rx=sx*cam.px/q.z+2,ry=sy*cam.px/q.z+2;
 int l=max(0,int(q.x-rx)),r=min(width,int(q.x+rx+1));
 int t=max(0,int(q.y-ry)),b=min(height,int(q.y+ry+1));
 if(r<=l||b<=t)return;
 #pragma omp parallel for schedule(dynamic,3)
 for(int y=t;y<b;y++)for(int x=l;x<r;x++){
   float rr=sq((x+.5f-q.x)/rx)+sq((y+.5f-q.y)/ry);
   if(rr>1.f)continue;
   int i=y*width+x;
   if(fabsf(depth[i]-q.z)>.50f&&moving[i]!=2)continue;
   V c;
   constexpr float ox[]={.15625f,.625f,.375f,.84375f},oy[]={.375f,.15625f,.84375f,.625f};
   for(int j=0;j<4;++j){
    V dir=cam.ray(x+ox[j],y+oy[j]);Hit h;
    if(hit(cam.eye,dir,h))c+=shade(cam.eye,dir,h,false);
    else c+=sky(cam.eye,dir);
   }
   src.px[i]=mix(c*.25f,src.px[i],S(.724f,1.f,rr));
 }
}
void completeFX(){
 for(int a=0;a<(playhead<13.f?2:1);a++){
   fineDetail(trackFace[a],a?.163f:.123f,a?.178f:.146f);
   for(int j=0;j<2;j++)fineDetail(trackHands[a*2+j],a?.117f:.089f,a?.114f:.101f);
 }
 atmosphereFX();
 for(auto l:sl){if(l.p.x>5.39&&l.p.z>9.8&&l.p.z<13.21&&l.p.y<3.2)l.c*=stallLight();bloomLamp(l);}
 for(auto l:tl){l.p.z+=carZ;if(shotid==9)l.c*=1.f-S(14.47f,25.496f,l.p.z-cam.eye.z);bloomLamp(l);}
 for(auto l:ll)bloomLamp(l);
}
float exposure=.669;
float tonemap(float v){
 v=max(0.f,v);
 float k=(v*(1.857f*v+.178f))/(v*(1.973f*v+.613f)+.121f);
 return sqrtf(k);
}
// A single invalid specular sample must not poison a running sum in the lens filters.
// Read exponent bits because fast-math builds can elide library isfinite checks.
inline bool radianceOK(float x){
 uint bits;
 memcpy(&bits,&x,sizeof(float));
 return (bits&0x7fffffffU)<0x49800000U;
}
inline bool radianceOK(V x){
 return radianceOK(x.x)&&radianceOK(x.y)&&radianceOK(x.z);
}
struct Pixel {V rgb;float coc;};
vector<Pixel> linearOut;
void finish(){
 linearOut.resize(src.px.size());
 for(int i=0;i<(int)src.px.size();++i)if(!radianceOK(src.px[i])){
   V good;int count=0;
   for(int k:{i-1,i+1,i-width,i+width})if(k>=0&&k<int(src.px.size())&&radianceOK(src.px[k])){good+=src.px[k];count++;}
   src.px[i]=good/float(max(1,count));
 }
 mip1.reduce(src);mip2.reduce(mip1);mip3.reduce(mip2);
 halo=mip3;
 for(V&v:halo.px)v*=S(.122f,.668f,Yval(v));
 cloud=halo;halo.blur(max(1,height/598),2);cloud.blur(max(2,height/172),3);
 mip1.blur(1);mip2.blur(1);mip3.blur(2);
 const float k=height/1920.f;
 const float rack=shotid==15?1.f-S(.136f,2.217f,playhead):0.f;
 const float cold=S(18.79f,22.99f,playhead);
 float zoom0=cam.px*((shotid==13?0.f:speed)/48.f);
 #pragma omp parallel for
 for(int y=0;y<height;y++)for(int x=0;x<width;x++){
  int i=y*width+x;
  float u=(x+.5f)/width-.5f,v=(y+.5f)/height-.5f;
  float lum=depth[i];
  float r=fabsf(1.f-cam.focus/max(.1f,lum))*cam.stop;
  if(shotid==10&&moving[i]!=2&&lum>cam.focus+.45f)r*=1.55f;
  if(rack>0){
    float lens=clamp(1.72f*fabsf(1.f-4.08f/max(.24f,lum)),.18f,1.38f);
    r=mix(r,lens,rack);
  }
  V A=src.px[i];
  if(moving[i]==1&&fabsf(speed)>.23f){
   float dx=(dot(Z,cam.rt)-dot(Z,cam.fw)*width*u/cam.px)*zoom0/(lum+.01f);
   float dy=(-dot(Z,cam.up)-dot(Z,cam.fw)*height*v/cam.px)*zoom0/(lum+.01f);
   dx=clamp(dx,-.087f*width,.087f*width);dy=clamp(dy,-.13f*height,.13f*height);
   if(dx*dx+dy*dy>1){
    V f=A;int n=1;
    for(int j=-5;j<=5;j++)if(j){
     float U=x+dx*(j*.19f),D=y+dy*(j*.19f);
     if(U>0&&D>0&&U<width&&D<height&&moving[int(D)*width+int(U)]){f+=src.at(U,D);n++;}
    }
    A=f/float(n);
   }
  }
  float t=(x+.5f)/8-.5f,q=(y+.5f)/8-.5f;
  V shine=halo.at(t,q),soft=cloud.at(t,q);
  A+=shine*V(.159,.122,.095)+soft*V(.088,.069,.054);
  A*=exposure;
  float spread=clamp(1.f-cam.focus/max(.1f,lum),-2.f,1.f);
  if(moving[i]==2)spread*=.33f;
  spread*=cam.stop*(width<height?1.9f:3.34f);
  if(rack>0)spread=mix(spread,clamp(1.f-5.5f/max(.36f,lum),-1.9f,1.9f)*1.7f,rack);
  if(moving[i]==1)spread*=1.38f;
  linearOut[i]={A,spread};
 }
}
