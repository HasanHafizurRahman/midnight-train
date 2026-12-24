// Local coordinates tether the directional beard, sideburns, mustache and layered hair to the moving skull.
sonOrigin=h; sonFront=D; sonRight=H; sonUp=U;
for(int side:{-1,1}){
 // Directional tapered beard following real mandibular & cheek growth flow (downward + slightly back).
 for(int j=1;j<=1450;j++){
   float a=.015f+rnm(57*j+37+side)*1.62f, y=-104.f+114.f*rnm(111*j+47*side);
   V root=get(a*side,y,.65f),r=(root-h)*(1000.f/scale);
   float depth=dot(r,D),x=abs(dot(r,H));
   float cover=whiskers(x,y,depth);
   if(cover<.12f+.82f*rnm(j*63+451))continue;
   float length=(1.55f+3.15f*rnm(349*j+10))*(.55f+.55f*cover);
   float flow=(x>25.f)?.032f:.010f;
   float k=a+flow+0.012f*(rnm(j*281)-.5f);
   V tip=get(k*side,y-length,1.15f+length*.34f);
   M bCol(j%5==0?0x3a251c:(j%3==0?0x271915:0x1b1210),LOCKS);
   rod(root,tip,.00040f,bCol,4,.000045f,false);
 }
 // Denser directional mustache following the natural upper-lip arch.
 for(int j=0;j<195;j++){
   float r=rnm(9*j+17),x=.55f+23.8f*r;
   float y=-43.0f-5.8f*sq(r)-5.8f*rnm(61*j);
   float sway=.85f+2.1f*r;
   V p=at(side*x,y,.38f),q=at(side*(x+sway),y-1.6f-2.4f*r*r,1.28f);
   M mCol(j%4==0?0x342119:0x221613,LOCKS);
   rod(p,q,.00038f,mCol,4,.00009f,false);
 }
}
auto cap=[&](float a,float v,float r=0.f){
  float l=acosf(cosf(a)),c=cosf(a);
  float start=62.1f+2.63f*sin(4.f*a)-5.6f*bellcurve((a+.39f)/.24f)
      -17.2f*S(.44f,.94f,l)-17.f*S(.87f,1.07f,l)-33.f*S(1.05f,1.33f,l)
      +26.f*S(1.29f,1.53f,l)-60.f*S(1.61f,2.09f,l)-31.5f*S(1.94f,2.6f,l);
  float y=mix(start,117.98f,v),rise=S(.16f,.80f,v);
  float taper=S(.015f,.31f,v),curl=sin(v*pi);
  float w=.88f+4.05f*taper+2.45f*S(35,76,y)+1.75f*sin(12*a-7.1f*v)*taper
         +1.05f*sin(26.f*a+11.69f*v)*taper+1.85f*curl*c;
  float volume=rise*(5.85f+5.25f*c)+1.75f*curl*sin(7.f*a+9*v);
  V p=get(a,y,(w+r)*(1.f-S(.89f,1.f,v)));
  return p+U*((volume+r*rise)*.001f)+H*(.009f*rise)+D*(.007f*curl*c-.007f*v);
};
strip(112,40,[&](float a,float v){return cap(tau*(a-.5f),v);},hair,true);
oval(h+U*.125+H*.008-D*.009,{.033,.011,.047},hair,18,9);
// Cohesive layered short back and sides tapering cleanly along temples & nape.
for(int j=0;j<460;j++){
 float a=tau*(rnm(j*517+71)-.5f), g=rnm(j*171+16),side=a<0?-1.f:1.f;
 float v=.015f+.84f*g, span=.15f+.21f*rnm(j+458);
 auto lock=[&](float t){
    float u=a+side*(.14f-.28f*t)+.032f*sin(pi*t*1.65f+g*6);
    return cap(u,max(0.f,v+span*(.60f-t)),.36f+2.35f*sin(t*pi)) - U*(.005f*t*t);
 };
 M m(j%5==0?0x3a2820:(j%3==0?0x261b18:0x1b1413),LOCKS);
 strand(7,lock,.00168f,.00012f,m,4);
}
// Soft overlapping tapered hair clumps flowing cohesively from a natural left side part (replaces clay ribbons).
for(int j=0;j<44;j++){
 float r=rnm(j*431+73),v=j/44.f,g=rnm(j*267+26);
 V a=cap(-.95f+.72f*v,.22f+.73f*v,.8f);
 V b=cap(-.30f+.44f*v,.52f+.45f*v,.9f)+U*(.007f+.009f*r)+D*(.014f+.019f*(1-v));
 V c=cap(.36f+.72f*v,.42f+.42f*v,.8f)+H*(.011f+.009f*g)+D*(.013f-.005f*v)+U*(.012f*r+.0015f);
 V e=cap(.80f+v*.82f,.18f+.54f*v,.6f);
 if(j<6){
    b+=D*.005f-U*.025f;c+=D*.010f-U*(.022f+.010f*g);
    e=cap(.48f+.34f*r,.030f+g*.22f,3.6f)-U*(.007f+.005f*r);
 }
 auto arc=[&](float t){
    return mix(bez(a,b,c,t),bez(b,c,e,t),t)+U*(.0046f*sin(8.5f*t+g*4.8f)*sin(pi*t));
 };
 // Finer flattened ribbon core surrounded by silky parallel fibers for soft clump volume.
 float rad=.0034f+.0022f*r;
 sculpt(arc,[&](float u){float d=.00065f+rad*powf(sat(sinf(pi*u)),.62f);return V(d*1.12f,d*.68f);},U,18,10,M(j%4==0?0x271c18:0x1b1414,LOCKS));
 for(int l=0;l<11;l++){
   float theta=l*2.1f+r*5.43f;
   auto fibre=[&](float t){
    float k=theta+.42f*cosf(t*5.4f);
    V along=unit(arc(t+.01f)-arc(t-.01f)),e1=unit(cross(along,U)),e2=cross(e1,along);
    return arc(t)+(e1*cosf(k)+e2*sinf(k))*(.00125f+(rad+.0019f*(l==3))*sqrtf(sat(sinf(pi*t))));
   };
   strand(13,fibre,.00072f,.000085f,M(l%4==0?0x3e2a21:(l%2==0?0x251a16:0x1c1412),LOCKS),4);
 }
}
// Gentle cohesive edge wisps aligned along the hairline & temples (no wild criss-crossing wires).
for(int i=1;i<=72;i++){
 float s=rnm(i*187)-.5f,f=rnm(i*83),j=rnm(i*76);
 V p=cap(s*1.75f,.24f+.44f*f,3.8f);
 V tip=cap(s*1.70f+.20f,.04f+.15f*j,3.2f)-U*(.006f*f+.003f);
 V k=mix(p,tip,.58f)+D*(.008f+j*.009f)+H*(.005f-.012f*f)-U*.004f;
 strand(8,[&](float u){return bez(p,k,tip,u)+H*(.0018f*sin(u*5.4f+f*5)*sinf(u*pi));},.00048f,.000062f,M(i%4==0?0x32221b:0x1f1714,LOCKS),4);
}
