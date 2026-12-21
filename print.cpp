// Final 709 projection pass. 8 bit legal-range Y'CbCr throughout.
// Precompute the two locked-off shots' projected light and soft occlusion.
// Avoid second-generation RGB round trips and any resampling of the full film.
#include <bits/stdc++.h>
#include <omp.h>
using namespace std;
struct V{
 double x,y,z;
 V operator-(V a)const{return {x-a.x,y-a.y,z-a.z};}
 V operator*(double s)const{return {x*s,y*s,z*s};}
 V cross(V b)const{return {y*b.z-z*b.y,z*b.x-x*b.z,x*b.y-y*b.x};}
 double dot(V b)const{return x*b.x+y*b.y+z*b.z;}
 V norm()const{return *this*(1./sqrt(dot(*this)));}
};
struct P{double x,y;};
double sq(double v){return v*v;}
double band(double a,double l,double h){double f=clamp((a-l)/(h-l),0.,1.);return f*f*(3.-2.*f);}
using U=unsigned char;
inline float crush(float a){return min(235.f,max(16.f,a));}
float dvd(float a){return a/219.f;}
int main(int ac,char **args){
 int w=atoi(args[1]),h=atoi(args[2]),fr=ac>3?atoi(args[3]):0,n=w*h;
 vector<U> buf(n*3/2);
 vector<float> shade(n),pool(n),halation(n),dye(n),tea(n);
 ifstream f(w>h?"land.cam":"port.cam");
 double a;
 V e,b;
 for(int i=0;i<5;i++)f>>a;
 f>>e.x>>e.y>>e.z>>b.x>>b.y>>b.z>>a;
 V Y{0,1,0},fw=(b-e).norm(),rt=fw.cross(Y).norm(),up=rt.cross(fw).norm();
 double focal=.5*h/tan(a*M_PI/360);
 auto project=[&](double x,double z,double y=.773){
   V d=V{x,y,z}-e;
   return P{w*.5+focal*rt.dot(d)/fw.dot(d),h*.5-focal*up.dot(d)/fw.dot(d)};
 };
 P light=project(4.426,-5.476,5.79),stall=project(5.33,11.54,2.46);
 double pixelScale=(w>h?1.:.865)*max(w,h)/1920.;
 float curve[256],tint[256];
 for(int k=0;k<256;k++){
   double v=clamp((k-16.)/219.,0.,1.);
   curve[k]=219*(v+.111*(v-.32)*4*v*(1-v)+.0032*(1-v));
   tint[k]=band(v,.41,.84)*1.03f-band(v,.29,.01)*.72f;
 }
 vector<P> points;
 for(int i:{-1,1}){
   for(int j:{-1,1})points.push_back(project(5.426+i*.244*cos(.036)+j*.741*sin(.036),-10.435-i*.244*sin(.036)+j*.741*cos(.036)));
   points.push_back(project(5.787+i*1.545,-6.33));
 }
 #pragma omp parallel for num_threads(3)
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
    int k=j*w+i;
    auto spot=[&](P p,double x,double y,double angle=0.){
      double u=(i-p.x)/pixelScale,v=(j-p.y)/pixelScale;
      return exp(-sq(u/x)-sq((v+u*angle)/y));
    };
    float t=0;
    for(int l=0;l<(int)points.size();l++){
      P p=points[l];
      t+=.41*spot(p,22,6.6)+.164*spot(p,41,13.5);
    }
    P seat=project(5.56,-10.87);
    t+=.323*spot(seat,189,53,.218)+.252*spot(project(5.535,-10.38),172,35,.213);
    t+=.16*spot(project(5.887,-6.82),239,28,.0);
    shade[k]=min(.79f,t);
    double dx=(i-light.x)/pixelScale,dy=(j-light.y)/pixelScale;
    double dist=sqrt(dx*dx+dy*dy);
    halation[k]=32*exp(-dist/71.)+8.07*exp(-dist/239.)+21.44*spot(light,41,28);
    pool[k]=8.38*spot(light,224,3.7,.015)+6.3*spot(light,357,18,.015);
    tea[k]=spot(stall,79.,88.);
    double u=sq((i+.5)/w-.5)+sq((j+.5)/h-.5);
    dye[k]=1.-.116*band(u,.084,.527);
 }
 while(fread(buf.data(),1,buf.size(),stdin)==buf.size()){
  bool isBook=fr<168||fr>=816;
  float time=fr/24.f;
  float on=1.f-band(time,36.205,36.317);
  float lamp=fr>=920?max(0.f,(960-fr)/40.f):1.f;
  float tremble=1.f+.036f*sin(1.72f*time)+.028f*sin(4.42f*time);
  if(fr<960){
   #pragma omp parallel for num_threads(3)
   for(int j=0;j<h;j+=2)for(int i=0;i<w;i+=2){
     int k=j*w+i,index=j/2*(w/2)+i/2;
     float chrom=tint[buf[k]]*lamp;
     for(int ix:{k,k+1,k+w,k+w+1}){
        float y=curve[buf[ix]]*dye[ix];
        if(isBook){
          y*=1-shade[ix];
          y+=(halation[ix]*tremble+pool[ix]+tea[ix]*(15.f*on-6.f))*(1-y/219.f)*lamp;
        }
        buf[ix]=U(crush(y+16.5f));
     }
     float glow=isBook?halation[k]*lamp:0;
     float fade=1-.0072f*glow;
     float tungsten=isBook?tea[k]*on*lamp:0.f;
     int u=n+index,v=u+n/4;
     buf[u]=clamp(lrintf(128+(buf[u]-128)*fade*.97f-chrom+glow*.086f-tungsten*5.5f),16L,240L);
     buf[v]=clamp(lrintf(128+(buf[v]-128)*fade*.992f+chrom*.75f-glow*.069f+tungsten*6.2f),16L,240L);
   }
  }
  if(fwrite(buf.data(),1,buf.size(),stdout)!=buf.size())return 2;
  ++fr;
 }
}
