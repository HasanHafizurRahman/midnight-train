#pragma once
// A continuous surface around the elbow. The radius and the section plane
// change together at the elbow crease. Tension lines run out from the armpit.
void passengerArm(V a,V e,V w,V right,M cotton,M skin,int side){
 V u=unit(e-a),v=unit(w-e),pin=unit(cross(u,v)),outward=unit(u-v);
 float l1=len(a-e),l2=len(e-w);
 float gap=.056f;
 auto joint=[&](float s){
    if(s< -gap)return e+u*s;
    if(s>gap)return e+v*s;
    float q=(s+gap)/(.112f);
    return bez(e-u*gap,e+outward*.014f,e+v*gap,q);
 };
 auto point=[&](float angle,float s){
    V n=unit(cross(pin,unit(joint(s+.002f)-joint(s-.002f))));
    float y=cosf(angle),x=sinf(angle);
    float f=s/l2;
    float d=.0422f+.0097f*S(-.032f,-.12f,s)+.00671f*bellcurve((f-.286f)*4.28f)-.0188f*S(.18f,1.02f,f);
    float crease=.0067f*bellcurve(s/.026f)*sq(max(0.f,y));
    float sinew=.00191f*sinf(3.f*angle+s*7.f)*S(.05f,.15f,s);
    float bulb=.00411f*bellcurve((s+.005f)/.034f)*max(-y,0.f);
    return joint(s)+pin*((d*1.013f+bulb+sinew)*x)+n*((d*(1-.196f*S(.44,1,f))-crease+bulb+sinew)*y+.0023f*sin(s*24));
 };
 strip(36,46,[&](float u,float t){return point(tau*u,mix(-.429f*l1,l2+.005f,t));},skin,true);
 // Soft, shaped sleeve cap. Hollow the end of the sleeve and turn in the hem.
 V aa=unit(cross(u,right*side+Y*.347f)),bb=unit(cross(aa,u));
 auto sleeve=[&](float angle,float y){
    float h=cosf(angle),s=sinf(angle),sideFold=.019f*S(.45f,1.f,y)*s;
    float r=.0695f+.0052f*bellcurve((y-.34f)/.20f)-.009f*S(.47f,.96f,y);
    float fold=.00241f*sin(5*angle+y*2.71f)+.0028f*cos(4*angle-4.1f*y)
      +.00268f*sin(7*angle+2.44f*sin(y*5))+.0016f*cosf(angle*3.f+y*29.4f);
    r+=fold*S(.07f,.46f,y)+.00191f*bellcurve((y-.941f)/.019f);
    r*=sqrtf(sat(1-sq(1-S(.004f,.258f,y))));
    float along=mix(-.078f,l1*.694f,y)+sideFold;
    return a+u*along+aa*(h*r)+bb*(s*r*(1.02f-.07f*y));
 };
 patch(49,38,[&](float a,float v){return sleeve(tau*a,v);},[&](float a,float v){return cotton*(v>.926f?.843f:1.f);},true);
 strip(49,4,[&](float q,float v){return mix(sleeve(tau*q,1),a+u*(l1*.687f),v*.4f);},cotton*.618f,true);
 for(float y:{.921f,.936f})strand(52,[&](float u){return sleeve(u*tau,y);},.00072f,.00072f,cotton*1.38f,4);
}
void rider(){
 float t=sec,z=carZ+hero;
 if(playhead>=13.f||fabs(z-cam.eye.z)>30)return;
 float pose=greetAt(t),bow=littleNod(t),heart=handToHeart(t);
 float inhale=.005f*sin(1.618f*t)+.004f*bellcurve((t-33.75f)*1.39f)-.007f*S(34.66f,36.43f,t);
 V p=seatAt(t);
 Basis b0=bodyAt(t);
 V H=b0.H,F=b0.F;
 auto at=[&](float x,float h,float u){
   float f=S(-.013f,.302f,h);
   return p+b0(x,h+f*(inhale-.011f*bow-.058f*x),u+f*(.021f*bow+.011f*pose));
 };
 M shirt(0x18372f,SHIRT),derm(0x9c6044,FINGERS);
 V h=headAt(t);
 Basis look=lookAt(t);
 trackFace[1]=h+look.F*.026f;
 V base=at(0,.186f,.019f);
 // The jaw rotates over a flared neck and a pair of sternomastoid ridges.
 patch(58,36,[&](float u,float t){
    float a=tau*u,co=cosf(a),si=sinf(a);
    V ax=unit(mix(H,look.H,t)),dir=unit(cross(Y,ax));
    float tendon=.0037f*bellcurve((abs(si)-(.43f+.54f*t))/.152f)*max(co,0.f);
    float width=.060f+.03f*sq(1-t)+tendon-.005f*bellcurve((t-.67f)/.28f);
    float gr=.0038f*bellcurve((t-.54f)*9.f)*max(0.f,co);
    return bez(base,base+Y*.116f+F*.001f,h-look.F*.031f+Y*.007f,t)+ax*(si*width)+dir*((width+.005f+gr)*co);
 },[&](float,float t){return derm*(.786f+.18f*t);},true);
 portrait(h,look,true,1.034,.19);
 auto shirtPoint=[&](float a,float v){
    float ca=cosf(a),sa=sinf(a),front=max(0.f,ca),close=S(.768f,1.f,v);
    float crease=.0029f*sinf(a*13+2.3f*v)+.0021f*cosf(23*a-8*v);
    float fold=heart*front*bellcurve((v-.662f)/.211f);
    crease+=fold*(.004f*sinf(17*sa+13.6f*v)-.01f*bellcurve(sa*3));
    float axilla=bellcurve((abs(sa)-.819f)/.19f);
    float pull=abs(sa)-.8f+.611f*(v-.636f);
    crease+=.0058f*axilla*sin(31*v+8*sa+4*heart)*bellcurve((v-.545f)/.36f)
      -.009f*bellcurve(pull*19)*bellcurve((v-.432f)/.32f)
      +.0036f*sin(37*v+10*sa+2.67f*ca+heart)*bellcurve((v-.211f)/.32f);
    // Sloping trapezius shoulder line & crisp flat turned-down shirt collar (no inflated barrel or stacked rings).
    float shoulderDrop=.024f*sq(sa)*S(.55f,.92f,v);
    float r=.166f+.022f*S(.1f,.62f,v)-.116f*close+crease;
    float u=(.100f+.015f*v-.036f*close+crease)*ca+.032f*v-.048f*(1-S(.18f,.66f,v));
    float y=-.112f+v*.416f-shoulderDrop-.044f*sq(front)*close+.014f*pose*max(0.f,-sa)*v;
    return at(r*sa,y,u);
 };
 patch(103,62,[&](float u,float v){return shirtPoint(u*tau,v);},[&](float u,float v){return v>.956?shirt*.64f:shirt;},true);
 strip(64,5,[&](float u,float v){return mix(shirtPoint(tau*u,1.f),at(0,.256f,.025f),.53f*v);},shirt*.384f,true);
 // Single crisp turned-down collar flap with fine edge stitching (replaces stacked rubber-band rings).
 strip(68,6,[&](float u,float v){
   float a=tau*u,sa=sinf(a),ca=cosf(a);
   float frontDip=max(0.f,ca)*.018f;
   V top=shirtPoint(a,.962f)+H*(sa*.004f*v)+F*(ca*.004f*v);
   return top+Y*(-.026f*v-frontDip*v)+H*(sa*.015f*v)+F*(ca*.016f*v);
 },shirt*1.08f,true);
 strand(68,[&](float u){float a=tau*u,sa=sinf(a),ca=cosf(a);float fd=max(0.f,ca)*.018f;return shirtPoint(a,.962f)+Y*(-.024f-fd)+H*(sa*.018f)+F*(ca*.019f);},.0011f,.0011f,shirt*1.28f,5);
 strand(22,[&](float u){return shirtPoint(.017f,.569f+.411f*u)+F*.003f;},.007,.006,shirt*.684f,7);
 for(int i=0;i<3;i++){
   V bp=shirtPoint(.023f,.672f+.113f*i)+F*.008f;
   oval(bp,{.0040f,.0040f,.0026f},finegold*.34f,12,6);
   oval(bp+F*.0018f,{.0018f,.0018f,.0014f},shirt*.42f,8,4);
 }
 for(int side:{-1,1}){
   V start=at(.155f*side,.215f+.021f*pose*(side<0),.021f+.016f*heart*(side>0));
   V w,e;
   if(side<0){
     // The wave is led by his elbow, with a smaller delayed wrist movement.
     auto wave=[&](float t){
       return .91f*bellcurve((t-31.19f)*3.51f)-.84f*bellcurve((t-31.78f)*3.26f)+.39f*bellcurve((t-32.35f)*2.61f)
         -.56f*bellcurve((t-33.782f)*2.79f)+.67f*bellcurve((t-34.45f)*2.87f)-.373f*bellcurve((t-35.247f)*2.67f)
         +.59f*bellcurve((t-36.35f)*2.91f)-.43f*bellcurve((t-36.981f)*3.14f);
     };
     float sweep=wave(t),late=wave(t-.091f),fatigue=S(34.36f,36.94f,t);
     V up=V(1.408f-.018f*fatigue,2.556f+.009f*sweep-.027f*bow-.043f*fatigue,z-.224f+.035f*sweep-.032f*fatigue);
     w=mix(at(-.193f,-.049f,.127f),up,pose);
     e=elbowIK(start,w,-Z*.957f+Y*.043f-X*.255f,.279f,.259f);
     V along=unit(Y*(-cosf(pose*pi))+.139f*X+Z*(.237f*late-.708f*sin(pose*pi)-.041f+.087f*bow));
     V thumb=unit(Z+X*(-.487f+.613f*S(31.f,37.f,t)+.134f*sweep));
     hand(w,along,thumb,.084f+.086f*fatigue+.053f*bow+.022f*sweep,.698f-.29f*fatigue+.048f*sweep,derm,1.083f,false,true,pose);
     trackHands[2]=w+along*.081f;
   }else{
     // He presses the palm to his chest, then rests firmly on the window rail with natural contact.
     V rail(1.423f,2.115f,z+.171f-.008f*S(33.f,36.68f,t));
     V press=at(.064f,.151f+.008f*bow,.169f-.004f*bow);
     w=bez(rail,at(.105f,.114f,.228f),press,heart);
     // Swivel the bend around the shoulder-wrist axis with the elbow
     // just above the aluminium. This preserves both segment lengths.
     V axis=unit(w-start),up=unit(Y-axis*axis.y),outer=cross(axis,up);
     float r=len(w-start),f=(sq(.287f)-sq(.244f)+r*r)/(2*r);
     V center=start+axis*f;
     float span=sqrtf(max(0.f,sq(.287f)-sq(f)));
     float bed=2.151f-.021f*heart+.004f*bow+.004f*inhale;
     float alt=clamp((bed-center.y)/max(.0001f,span*up.y),-.989f,.989f);
     e=center+(up*alt+outer*sqrtf(1.f-alt*alt))*span;
     V along=unit(mix(.541f*X-.801f*Z-.113f*Y,-.904f*H+.416f*Y+.032f*F,heart));
     V thumb=unit(mix(-X*.799f-Z*.514f+.359f*Y,Y+H*.369f,heart));
     hand(w,along,thumb,.344f-.292f*heart,.664f-.37f*heart,derm,1.079f);
     trackHands[3]=w+along*.081f;
   }
   passengerArm(start,e,w,H,shirt,derm,side);
 }
}
