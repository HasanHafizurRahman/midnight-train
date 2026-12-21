// Local coordinates tether the curls, sideburns and beard to the moving skull.
sonOrigin=h; sonFront=D; sonRight=H; sonUp=U;
for(int side:{-1,1}){
 for(int j=1;j<=1050;j++){
   float a=.025f+rnm(57*j+37+side)*1.60f, y=-105.f+111*rnm(111*j+47*side);
   V root=get(a*side,y,.83f),r=(root-h)*(1000.f/scale);
   float depth=dot(r,D),x=abs(dot(r,H));
   float cover=whiskers(x,y,depth);
   if(cover<.15f+.8f*rnm(j*63+451))continue;
   float length=(1.35f+3.02f*rnm(349*j+10))*cover;
   float k=a+.024f*(rnm(j*281)-.31f);
   V tip=get(k*side,y-length,1.4f+length*.42f);
   rod(root,tip,.00043f,M(j%4?0x211613:0x3d261c,LOCKS),4,.000052f,false);
 }
 for(int j=0;j<103;j++){
   float r=rnm(9*j+17),x=1.22f+22.61f*r;
   float y=-43.26f-5.84f*sq(r)-6.13f*rnm(61*j);
   V p=at(side*x,y,.41f),q=at(side*(x+1.83f),y-1.7f-2.82f*r*r,1.49f);
   rod(p,q,.00042f,M(0x2f1e19,LOCKS),4,.00012f,false);
 }
}
auto cap=[&](float a,float v,float r=0.f){
  float l=acosf(cosf(a)),c=cosf(a);
  float start=62.1f+2.63f*sin(4.f*a)-5.6f*bellcurve((a+.39f)/.24f)
      -17.2f*S(.44f,.94f,l)-17.f*S(.87f,1.07f,l)-33.f*S(1.05f,1.33f,l)
      +26.f*S(1.29f,1.53f,l)-60.f*S(1.61f,2.09f,l)-31.5f*S(1.94f,2.6f,l);
  float y=mix(start,117.98f,v),rise=S(.16f,.80f,v);
  float taper=S(.015f,.31f,v),curl=sin(v*pi);
  float w=.93f+4.39f*taper+2.81f*S(35,76,y)+2.03f*sin(12*a-7.1f*v)*taper
         +1.26f*sin(26.f*a+11.69f*v)*taper+2.2f*curl*c;
  float volume=rise*(6.31f+5.82f*c)+2.1f*curl*sin(7.f*a+9*v);
  V p=get(a,y,(w+r)*(1.f-S(.89f,1.f,v)));
  return p+U*((volume+r*rise)*.001f)+H*(.011f*rise)+D*(.008f*curl*c-.008f*v);
};
strip(104,36,[&](float a,float v){return cap(tau*(a-.5f),v);},hair,true);
oval(h+U*.127+H*.009-D*.009,{.033,.011,.047},hair,18,9);
// Layered short back and sides following the temples and crown.
for(int j=0;j<370;j++){
 float a=tau*(rnm(j*517+71)-.5f), g=rnm(j*171+16),side=a<0?-1.f:1.f;
 float v=.015f+.82f*g, span=.136f+.202f*rnm(j+458);
 auto lock=[&](float t){
    float u=a+side*(.16f-.32f*t)+.043f*sin(pi*t*1.83f+g*6);
    return cap(u,max(0.f,v+span*(.618f-t)),.41f+2.97f*sin(t*pi)) - U*(.006f*t*t);
 };
 M m(j%4?0x211a19:0x34231f,LOCKS);
 strand(6,lock,.00191f,.00014f,m,4);
}
// A tousled side part. Each curved lock has a broad core and a few loose filaments.
for(int j=0;j<28;j++){
 float r=rnm(j*431+73),v=j/28.f,g=rnm(j*267+26);
 V a=cap(-.91f+.671f*v,.24f+.71f*v,1);
 V b=cap(-.321f+.43f*v,.53f+.446f*v,1)+U*(.009f+.011f*r)+D*(.018f+.023f*(1-v));
 V c=cap(.379f+.71f*v,.431f+.411f*v,1)+H*(.014f+.011f*g)+D*(.017f-.006f*v)+U*(.015f*r+.002f);
 V e=cap(.821f+v*.819f,.19f+.53f*v,1);
 if(j<4){
    b+=D*.006f-U*.031f;c+=D*.012f-U*(.027f+.012f*g);
    e=cap(.52f+.33f*r,.032f+g*.223f,4.5f)-U*(.008f+.006f*r);
 }
 auto arc=[&](float t){
    return mix(bez(a,b,c,t),bez(b,c,e,t),t)+U*(.0069f*sin(9.9f*t+g*5.1f)*sin(pi*t));
 };
 float rad=.0051f+.0032f*r;
 sculpt(arc,[&](float u){float d=.00081f+rad*powf(sat(sinf(pi*u)),.59f);return V(d,d*.87f);},U,17,10,M(0x1a1414,LOCKS));
 for(int l=0;l<9;l++){
   float theta=l*2.4f+r*5.43f;
   auto fibre=[&](float t){
    float k=theta+.68f*cosf(t*6.41f);
    V along=unit(arc(t+.01f)-arc(t-.01f)),e1=unit(cross(along,U)),e2=cross(e1,along);
    return arc(t)+(e1*cosf(k)+e2*sinf(k))*(.00174f+(rad+.003f*(l==3))*sqrtf(sat(sinf(pi*t))));
   };
   strand(13,fibre,.00099f,.000106f,M(l%4?0x261a16:0x412d24,LOCKS),4);
 }
}
// Fine strays over the temples and at the part.
for(int i=1;i<=87;i++){
 float s=rnm(i*187)-.5f,f=rnm(i*83),j=rnm(i*76);
 V p=cap(s*1.81f,.28f+.432f*f,5.42f);
 V tip=cap(s*1.68f+.274f,.038f+.155f*j,4.12f)-U*(.009f*f+.004f);
 V k=mix(p,tip,.71f)+D*(.012f+j*.015f)+H*(.008f-.025f*f)-U*.006f;
 strand(8,[&](float u){return bez(p,k,tip,u)+H*(.004f*sin(u*6.42f+f*5)*sinf(u*pi));},.00069f,.000072f,M(0x211a17,LOCKS),4);
}
