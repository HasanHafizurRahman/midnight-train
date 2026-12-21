#pragma once
#include <bits/stdc++.h>
#include <omp.h>
using namespace std;
using uint=unsigned int;
using u8=unsigned char;
struct alignas(16) Ray{
 float ox,oy,oz,lo,dx,dy,dz,tm,hi;
 uint mask,id,flag;float nx,ny,nz,u,v;uint prim,geom,instance,pad[15];
};
using Handle=void*;
extern "C" {
Handle rtcNewDevice(const char*),rtcNewScene(Handle),rtcNewGeometry(Handle,int);
void rtcReleaseDevice(Handle),rtcCommitScene(Handle),rtcCommitGeometry(Handle),rtcReleaseGeometry(Handle),rtcReleaseScene(Handle);
uint rtcAttachGeometry(Handle,Handle);
void rtcSetGeometryBuildQuality(Handle,int),rtcSetSceneBuildQuality(Handle,int);
void* rtcSetNewGeometryBuffer(Handle,int,uint,int,size_t,size_t);
int rtcGetDeviceError(Handle);
void rtcIntersect1(Handle,Ray*,void*),rtcOccluded1(Handle,Ray*,void*);
}
constexpr float pi=3.14159265f,tau=pi*2;
float sat(float a){return min(1.f,max(0.f,a));}
float sq(float x){return x*x;}
float fract(float x){return x-floorf(x);}
float S(float a,float b,float x){x=sat((x-a)/(b-a));return x*x*(3.f-2*x);}
struct V{
 float x,y,z;
 constexpr V(float x=0,float y=0,float z=0):x(x),y(y),z(z){}
 V operator+(V a)const{return {x+a.x,y+a.y,z+a.z};}
 V operator-(V a)const{return {x-a.x,y-a.y,z-a.z};}
 V operator-()const{return {-x,-y,-z};}
 V operator*(V a)const{return {x*a.x,y*a.y,z*a.z};}
 V operator*(float a)const{return {x*a,y*a,z*a};}
 V operator/(float a)const{return *this*(1/a);}
 V&operator+=(V b){return *this=*this+b;}
 V&operator*=(float b){return *this=*this*b;}
};
constexpr V O(0),X(1),Y(0,1),Z(0,0,1),W(1,1,1);
V operator*(float a,V b){return b*a;}
float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
float len(V a){return sqrtf(dot(a,a));}
V unit(V a){return a*(1.f/sqrtf(dot(a,a)+1e-22f));}
V reflect(V a,V b){return a-b*(2*dot(a,b));}
V rot(V a,float r){float c=cosf(r),s=sinf(r);return {c*a.x+s*a.z,a.y,c*a.z-s*a.x};}
template<class T>T mix(T a,T b,float f){return a+(b-a)*f;}
V rgb(uint n){return V(sq((n>>16&255)/255.f),sq((n>>8&255)/255.f),sq((n&255)/255.f));}
uint hh(uint x){x^=x>>16;x*=0x7feb352d;x^=x>>15;x*=0x846ca68b;return x^(x>>16);}
float rnm(uint k){return (hh(k)>>8)*(1/16777216.f);}
uint state=777;
float R(float a=0,float b=1){return a+(b-a)*rnm(++state);}
float RN(){return R(-1,1);}
V rnd(){return {RN(),RN(),RN()};}
float value(V p){
 int x=floor(p.x),y=floor(p.y),z=floor(p.z);float a=S(0,1,p.x-x),b=S(0,1,p.y-y),c=S(0,1,p.z-z);
 uint k=x+1711u*y+1587697u*z;
 auto sample=[&](uint i){return mix(mix(rnm(i),rnm(i+1),a),mix(rnm(i+1711),rnm(i+1712),a),b);};
 return mix(sample(k),sample(k+1587697),c);
}
float noise(V p){return value(p)*.571f+value(p*2.337f)*.293f+value(p*5.68f)*.136f;}
Handle device;
enum Type{DIFF=0,IRON,CRUST,TIMBER,EMIT,WET,TRAIN,PLATE,RAIL,GLASS,SHADOW,CLOTH,BRICK,SOIL,WINDOW,SHUTTER,COPPER,SKIN,STONE,DECAL,SIGN,SHADE,WAX,POSTER,WIRE,ENAMEL,BRUSH,CABIN,SASH,LED,SARI,WRAP,FACE,GAZE,LIDS,MOUTH,LOCKS,FINGERS,SHIRT};
struct M{
 V col;short k,tex;
 M(uint v=0xffffff,int m=0,int t=-1):col(rgb(v)),k(m),tex(t){}
 M(V v,int m=0,int t=-1):col(v),k(m),tex(t){}
 M operator*(float f)const{return M(col*f,k,tex);}
};
struct Pt{V p,n;float u,v;Pt(V p=O,V n=O,float u=0,float v=0):p(p),n(n),u(u),v(v){}};
struct Tri{uint a,b,c;};
struct Surface{
 Handle scene=nullptr;
 vector<Pt> pt; vector<Tri> ix; vector<M> mat;
 void clear(){if(scene)rtcReleaseScene(scene);scene=nullptr;pt.clear();ix.clear();mat.clear();}
 void commit(bool dyn=false){
  if(ix.empty())return;
  scene=rtcNewScene(device);
  Handle g=rtcNewGeometry(device,0);
  if(dyn){rtcSetSceneBuildQuality(scene,0);rtcSetGeometryBuildQuality(g,0);}
  auto pos=(V*)rtcSetNewGeometryBuffer(g,1,0,0x9003,12,pt.size());
  auto ind=(Tri*)rtcSetNewGeometryBuffer(g,0,0,0x5003,12,ix.size());
  if(!pos||!ind){cerr<<"Buffers "<<rtcGetDeviceError(device)<<endl;exit(1);}
  for(uint i=0;i<pt.size();i++)pos[i]=pt[i].p;
  memcpy(ind,ix.data(),ix.size()*12);rtcCommitGeometry(g);rtcAttachGeometry(scene,g);rtcReleaseGeometry(g);rtcCommitScene(scene);
  if(int e=rtcGetDeviceError(device)){cerr<<"embree "<<e<<endl;exit(2);}
 }
 void tri(uint a,uint b,uint c,M m){ix.push_back({a,b,c});mat.push_back(m);}
 uint point(Pt p){pt.push_back(p);return pt.size()-1;}
};
Surface station,train,live,*b=&station;
void quad(V a,V b1,V c,V d,M m){
 uint i=b->pt.size();
 b->point({a,O,0,1});b->point({b1,O,1,1});b->point({c,O,1,0});b->point({d,O,0,0});
 b->tri(i,i+1,i+2,m);b->tri(i+2,i+3,i,m);
}
void tri(V a,V x,V y,M m){auto i=b->point(a);b->point(x);b->point(y);b->tri(i,i+1,i+2,m);}
void panel(V p,V u,V v,M m){u*=.5;v*=.5;quad(p-u-v,p+u-v,p+u+v,p-u+v,m);}
void block(V p,V u,V v,V w,M m){
 u*=.5;v*=.5;w*=.5;uint k=b->pt.size();
 for(int i=0;i<8;i++)b->point(p+(i&1?u:-u)+(i&2?v:-v)+(i&4?w:-w));
 for(int i=0;i<3;i++){
  int d=1<<i,a=1<<((i+1)%3),h=1<<((i+2)%3);
  b->tri(k,k+a,k+a+h,m);b->tri(k,k+a+h,k+h,m);
  b->tri(k+d,k+d+a+h,k+d+a,m);b->tri(k+d,k+d+h,k+d+a+h,m);
 }
}
void box(V p,V s,M m){block(p,X*s.x,Y*s.y,Z*s.z,m);}
void cube(float x,float y,float z,float w,float h,float d,M m){box({x,y,z},{w,h,d},m);}
void rod(V a,V q,float r,M m,int n=9,float r2=-1,bool caps=true){
 V d=q-a,u=unit(cross(d,fabs(d.y)>.94*len(d)?X:Y)),v=cross(unit(d),u);
 uint id=b->pt.size();if(r2<0)r2=r;
 for(int i=0;i<n;i++){
  float t=i*tau/n;V l=u*cosf(t)+v*sinf(t);
  b->point({a+l*r,l});b->point({q+l*r2,l});
 }
 for(int i=0;i<n;i++){
  uint j=id+i*2,k=id+(i+1)%n*2;
  b->tri(j,k,j+1,m);b->tri(k,k+1,j+1,m);
 }
 if(caps){
  uint j=b->point(a),k=b->point(q);
  for(int i=0;i<n;i++){uint h=id+2*i,l=id+2*((i+1)%n);b->tri(j,l,h,m);b->tri(k,h+1,l+1,m);}
 }
}
void ring(V p,V dx,V dy,float r,float thickness,M m,int sides=18,int facets=6){
 int k=b->pt.size();V N=unit(cross(dx,dy));for(int i=0;i<sides;i++){
  V s=dx*cosf(tau*i/sides)+dy*sinf(tau*i/sides);
  for(int j=0;j<facets;j++){
   V n=s*cosf(tau*j/facets)+N*sinf(tau*j/facets);b->point({p+r*s+thickness*n,n});
  }
 }
 for(int i=0;i<sides;i++)for(int j=0;j<facets;j++){
  int a=k+facets*i,c=k+facets*((i+1)%sides),h=(j+1)%facets;
  b->tri(a+j,a+h,c+h,m);b->tri(a+j,c+h,c+j,m);
 }
}
void oval(V p,V d,M m,int sides=9,int rows=6,float rough=0,float ang=0){
 int k=b->pt.size();float ca=cosf(ang),sa=sinf(ang);
 for(int j=0;j<=rows;j++){
  float a=j*pi/rows;for(int i=0;i<sides;i++){
   V n(cosf(i*tau/sides)*sinf(a),cosf(a),sinf(i*tau/sides)*sinf(a));V h=n*d;
   h=V(h.x*ca-h.y*sa,h.x*sa+h.y*ca,h.z);
   V nn=unit(V(n.x/d.x,n.y/d.y,n.z/d.z));
   b->point({p+h*(1+rough*RN()),rough>0?O:V(nn.x*ca-nn.y*sa,nn.x*sa+nn.y*ca,nn.z)});
  }
 }
 for(int j=0;j<rows;j++)for(int i=0;i<sides;i++){
  int a=k+j*sides+i,c=k+j*sides+(i+1)%sides;
  if(j)b->tri(a,c,a+sides,m);
  if(j<rows-1)b->tri(a+sides,c,c+sides,m);
 }
}
void cable(V p,V q,float drop,float r,M m,int n=16){
 V last=p;
 for(int i=1;i<=n;i++){float t=1.f*i/n;V v=mix(p,q,t)-Y*(4*drop*t*(1-t));rod(last,v,r,m,5,-1,false);last=v;}
}
struct Lamp{V p,c;float size,spread;};
vector<Lamp> sl,tl,ll;
void lit(V p,V c,float size,float spread=1){(b==&station?sl:b==&train?tl:ll).push_back({p,c,size,spread});}
const V fire(1,.388,.097),tube(.71f,.927,1),deep(.13,.37,.63),crimson(1,.02,.009);
struct Tex{int w,h;vector<u8> pix;void load(int i){
 ifstream f("decals/"+to_string(i)+".tex",ios::binary);f.read((char*)&w,4);f.read((char*)&h,4);pix.resize(3*w*h);f.read((char*)pix.data(),pix.size());}
 V at(float u,float v)const{if(!w)return W;int i=3*(min(w-1,int(sat(u)*w))+min(h-1,int(sat(v)*h))*w);return {sq(pix[i]/255.f),sq(pix[i+1]/255.f),sq(pix[i+2]/255.f)};}
}tex[80];
V dirFrom(V d){return unit(cross(d,Y));}
float sec,carZ,speed,playhead;

float stallLight(){return .013f+.987f*(1.f-S(36.19f,36.33f,playhead));}
