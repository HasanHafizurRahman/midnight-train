#include "views.h"
#include "farewell.h"
#include "temporal.h"
void init(){
 omp_set_num_threads(8);device=rtcNewDevice("threads=8");
 for(int i=0;i<=37;i++)tex[i].load(i);
 sizeUp();scenery();props();shop();station.commit();consist();cerr<<"Triangles "<<station.ix.size()<<" + "<<train.ix.size()<<endl;
}
void stage(){
 direct(sec);
 live.clear();ll.clear();b=&live;state=317002;
 people();wheelAction();woman();rider();live.commit(true);
}
void render(){stage();scenePixels();completeFX();finish();
}
int main(int argc,char**argv){
 if(argc>=3){width=atoi(argv[1]);height=atoi(argv[2]);}
 init();
 if(getenv("FILM")){
   int last=atoi(argv[4]),first=atoi(argv[3]);double start=omp_get_wtime();
   ViewCache prev,next;
   int jump=getenv("CACHE")?atoi(getenv("CACHE")):1;
   auto build=[&](int f){frame=f;sec=f/24.f;stage();};
   auto capture=[&](int f,ViewCache&v){build(f);scenePixels();v.save();};
   auto pack=[&](){
    completeFX();finish();cout.write((char*)linearOut.data(),linearOut.size()*sizeof(Pixel));double tm=omp_get_wtime()-start;
    if(frame%6==0||frame==last)cerr<<frame<<" avg "<<fixed<<setprecision(3)<<tm/(frame-first+1)<<" total "<<tm<<endl;
   };
   if(jump<2){
     for(int f=first;f<=last;f++){build(f);scenePixels();pack();}
     return 0;
   }
   capture(first,prev);pack();
   for(int i=first;i<last;i+=jump){
    int lastFrame=min(i+jump,last);
    capture(lastFrame,next);
    for(int f=i+1;f<lastFrame;f++){
     build(f);resample(prev,next,(f-i)/float(lastFrame-i));pack();
    }
    build(lastFrame);next.restore();pack();
    swap(prev,next);
   }
   return 0;
 }
 for(int i=3;i<argc;i++){
  double a=omp_get_wtime();sec=atof(argv[i]);frame=sec*24;
  render();
  ofstream out(string("s")+argv[i]+".raw",ios::binary);
  out.write((char*)linearOut.data(),linearOut.size()*sizeof(Pixel));
  cerr<<playhead<<" "<<omp_get_wtime()-a<<endl;
 }
}
