#include <bits/stdc++.h>
using namespace std;
using U=unsigned;
using E=void*;
extern "C" {
 E eglGetDisplay(E); U eglInitialize(E,int*,int*); U eglBindAPI(U); U eglChooseConfig(E,const int*,E*,int,int*);
 E eglCreatePbufferSurface(E,E,const int*); E eglCreateContext(E,E,E,const int*); U eglMakeCurrent(E,E,E,E); U eglGetError();
 const unsigned char* glGetString(U); U glCreateShader(U); void glShaderSource(U,int,const char*const*,const int*);
 void glCompileShader(U);void glGetShaderiv(U,U,int*);void glGetShaderInfoLog(U,int,int*,char*);
 U glCreateProgram();void glAttachShader(U,U);void glLinkProgram(U);void glGetProgramiv(U,U,int*);void glGetProgramInfoLog(U,int,int*,char*);void glUseProgram(U);
 void glViewport(int,int,int,int);void glGenTextures(int,U*);void glBindTexture(U,U);void glTexParameteri(U,U,int);
 void glTexImage2D(U,int,int,int,int,int,U,U,const void*);void glTexSubImage2D(U,int,int,int,int,int,U,U,const void*);void glGenerateMipmap(U);
 int glGetUniformLocation(U,const char*);void glUniform3f(int,float,float,float);void glUniform1i(int,int);void glDrawArrays(U,int,int);
 void glReadPixels(int,int,int,int,U,U,void*);void glDisable(U);U glGetError();
}
void ok(bool a,const char*m){if(!a){cerr<<m<<" GL 0x"<<hex<<glGetError()<<" EGL 0x"<<eglGetError()<<endl;exit(2);}}
U compile(U target,const string&src){
 U s=glCreateShader(target);const char*t=src.c_str();glShaderSource(s,1,&t,nullptr);glCompileShader(s);
 int fine;glGetShaderiv(s,0x8B81,&fine);
 if(!fine){char log[8192]={};glGetShaderInfoLog(s,8191,nullptr,log);cerr<<log<<endl;exit(3);}
 return s;
}
int main(int argc,char**v){
 if(argc<5)return 1;
 int w=atoi(v[1]),h=atoi(v[2]),start=atoi(v[3]),length=atoi(v[4]);
 setenv("EGL_PLATFORM","surfaceless",0);
 E d=eglGetDisplay(nullptr);int major,minor,count;
 ok(eglInitialize(d,&major,&minor),"init");ok(eglBindAPI(0x30A0),"bind");
 int attrs[]={0x3033,1,0x3040,64,0x3024,8,0x3023,8,0x3022,8,0x3021,8,0x3038},sz[]={0x3057,w,0x3056,h,0x3038},ver[]={0x3098,3,0x3038};
 E c;ok(eglChooseConfig(d,attrs,&c,1,&count)&&count,"choose");
 E win=eglCreatePbufferSurface(d,c,sz),ctx=eglCreateContext(d,c,nullptr,ver);
 ok(win&&ctx&&eglMakeCurrent(d,win,win,ctx),"current");
 cerr<<glGetString(0x1f01)<<" / "<<glGetString(0x1f02)<<endl;
 glViewport(0,0,w,h);glDisable(0xBD0);
 string hdr="#version 300 es\nprecision highp float;precision highp int;\n";
 string vs=hdr+"void main(){gl_Position=vec4(gl_VertexID==1?3.:-1.,gl_VertexID==2?3.:-1.,0.,1.);}";
 ifstream file("exposure.glsl");stringstream a;a<<file.rdbuf();
 string fs=hdr+"uniform vec3 iResolution;uniform int iFrame;uniform highp sampler2D iChannel0;out vec4 pixel;\n"+a.str()+"\nvoid main(){mainImage(pixel,gl_FragCoord.xy);}";
 U p=glCreateProgram();glAttachShader(p,compile(0x8B31,vs));glAttachShader(p,compile(0x8B30,fs));glLinkProgram(p);
 int good;glGetProgramiv(p,0x8B82,&good);if(!good){char log[4096]={};glGetProgramInfoLog(p,4095,nullptr,log);cerr<<log<<endl;return 4;}
 glUseProgram(p);glUniform3f(glGetUniformLocation(p,"iResolution"),w,h,1);glUniform1i(glGetUniformLocation(p,"iChannel0"),0);
 int frame=glGetUniformLocation(p,"iFrame");U tex,t=0xDE1;glGenTextures(1,&tex);glBindTexture(t,tex);
 glTexParameteri(t,0x2801,0x2703);glTexParameteri(t,0x2800,0x2601);glTexParameteri(t,0x2802,0x812F);glTexParameteri(t,0x2803,0x812F);
 glTexImage2D(t,0,0x881A,w,h,0,0x1908,0x1406,nullptr);ok(glGetError()==0,"allocate");
 vector<float> input(w*h*4);vector<unsigned char> rgba(w*h*4),rgb(w*h*3);
 for(int j=0;j<length;j++){
  ok(fread(input.data(),4,w*h*4,stdin)==size_t(w*h*4),"missing frame");
  for(float f:input)if(!isfinite(f))return 5;
  glTexSubImage2D(t,0,0,0,w,h,0x1908,0x1406,input.data());glGenerateMipmap(t);
  glUniform1i(frame,start+j);glDrawArrays(4,0,3);glReadPixels(0,0,w,h,0x1908,0x1401,rgba.data());
  ok(glGetError()==0,"draw");for(int i=0;i<w*h;i++)memcpy(rgb.data()+3*i,rgba.data()+4*i,3);
  if(argc==6){ofstream out(v[5],ios::binary);out<<"P6\n"<<w<<" "<<h<<"\n255\n";out.write((char*)rgb.data(),rgb.size());}
  else ok(fwrite(rgb.data(),1,rgb.size(),stdout)==rgb.size(),"output");
 }
}
