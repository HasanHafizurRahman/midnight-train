#pragma once
// The two adjacent ray-traced views are retained as depth maps in world space.
// Cache surface radiance only between shots from a continuous moving camera.
// Disocclusions and the articulated characters are traced at every shutter time.
struct ViewCache{
 Cam C;
 float front;
 vector<V>col;
 vector<float>z;
 vector<char>kind;
 void save(){
  C=cam;front=carZ;
  col=src.px;z=depth;kind=moving;
 }
 void restore(){src.px=col;depth=z;moving=kind;}
};
struct Mapped {
 V right,down,base,delta[2];
 Mapped(Cam ca,Cam cb,float dz){
  auto map=[&](V v){
    float q=dot(v,cb.fw);return V(dot(v,cb.rt)*cb.px+q*(width-.999999f)*.5f,-dot(v,cb.up)*cb.px+q*(height-.999999f)*.5f,q);
  };
  right=map(ca.rt/ca.px);down=map(-ca.up/ca.px);base=map(ca.fw)-right*((width-1)*.5f)-down*((height-1)*.5f);
  delta[0]=map(ca.eye-cb.eye); delta[1]=map(ca.eye-cb.eye+Z*dz);
 }
};
struct CPoint{float z;int index;};
struct Layer{
 vector<CPoint>pix;
 void warp(const ViewCache&c){
  int n=width*height;
  pix.assign(n,{10000,-1});
  Mapped m(c.C,cam,carZ-c.front);
  // Forward project samples of both the moving train and fixed station, with a z buffer.
  for(int j=0;j<height;j++){
   V y0=m.base+m.down*j;int r=j*width;
   for(int x=0;x<width;x++){
    int i=r+x;
    V h=(y0+m.right*x)*c.z[i]+m.delta[c.kind[i]==1];
    float iz=1.f/h.z;
    int xx=(int)(h.x*iz+.5f),yy=(int)(h.y*iz+.5f);
    if(unsigned(xx)>=unsigned(width)||unsigned(yy)>=unsigned(height)||h.z<.012f)continue;
    CPoint &l=pix[yy*width+xx];if(h.z<l.z)l={h.z,i};
   }
  }
 }
};
Layer L[2];
void resample(ViewCache&a,ViewCache&b,float u){
 #pragma omp parallel sections num_threads(2)
 {
  #pragma omp section
  L[0].warp(a);
  #pragma omp section
  L[1].warp(b);
 }
 Mapped A(cam,a.C,a.front-carZ),B(cam,b.C,b.front-carZ);
 #pragma omp parallel for schedule(dynamic,12)
 for(int j=0;j<height;j++){
  for(int x=0;x<width;x++){
   int i=j*width+x;auto l=L[0].pix[i],r=L[1].pix[i];
   float z=min(l.z,r.z);
   int k=l.index>=0?a.kind[l.index]:-1;
   if(l.index>=0&&r.index>=0&&k!=2&&b.kind[r.index]==k&&fabsf(l.z-r.z)<.036f*z+.035f){
    float Zmix=mix(l.z,r.z,u);
    auto get=[&](const Mapped&m,const ViewCache&c,int index){
     V v=(m.base+m.right*x+m.down*j)*Zmix+m.delta[k];
     float iz=1.f/v.z,xx=v.x*iz,yy=v.y*iz;
     int U=(int)xx,H=(int)yy;
     if(U<0||H<0||U>=width-1||H>=height-1)return c.col[index];
     int off=U+H*width;float sx=sat(xx-U),sy=sat(yy-H);
     V p=mix(mix(c.col[off],c.col[off+1],sx),mix(c.col[off+width],c.col[off+width+1],sx),sy);
     return p;
    };
    V s=get(A,a,l.index),v=get(B,b,r.index);
    src.px[i]=mix(s,v,u);
    depth[i]=Zmix;moving[i]=k;
   }else{
    V dir=cam.ray(x+.5,j+.5);Hit h;
    if(hit(cam.eye,dir,h)){
     src.px[i]=shade(cam.eye,dir,h,false);
     depth[i]=h.t*dot(dir,cam.fw);moving[i]=h.s==&train?1:h.s==&live?2:0;
    }else{src.px[i]=sky(cam.eye,dir);depth[i]=300;moving[i]=0;}
   }
  }
 }
}
