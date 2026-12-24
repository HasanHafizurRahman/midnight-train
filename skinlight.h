 // A broad warm light from the carriage and a cooler fill from across the tracks.
 if(mat.k>=FACE&&mat.k<=SHIRT){
   const bool isMan=p.x<1.62f;
   float u=w*a.u+h.u*b1.u+h.v*c.u,v=w*a.v+h.u*b1.v+h.v*c.v;
   float x=fabsf(u),y=v;
   auto bell=[](float f){return expf(-f*f);};
   float oc=1.f,texel=1.f;
   float head=1,lower=0,hairWeight=0;
   float pass=1.f-S(20.38f,22.56f,playhead);
   float window=isMan?0.f:windowSpill(p);
   float shadeFront=sat(dot(N,unit(isMan?V(.923,.611,.477):V(-.718,.486,1.08))));
   V keydir=unit(isMan?V(.632f,.767f,.511f):V(-.722,.981,.964));
   V cooldir=unit(isMan?V(-.4408,.971,1.28):V(-.969,.38,-.84));
   V backdir=unit(isMan?V(-.871,.897,-.267):V(.684,.851,-.563));
   float a0=dot(N,keydir);
   float lam=sat(.231f+.796f*a0);
   float wrap=sat(.469f+.513f*a0);
   float env=sat(dot(N,cooldir));
   float reverse=sat(dot(N,backdir));
   float rim=1-sat(dot(N,E));
   float gloss=powf(max(0.f,sat(dot(unit(E+keydir),N))),43.872f);
   V k0=isMan?V(1.283,1.031,.886):mix(V(.976,.998,1.019),V(1.279,1.024,.871),pass);
   float lamp=1;
   if(!isMan){
     float z=abs(p.z-startLit-canopy*roundf((p.z-startLit)/canopy));
     lamp=(.683+.364f*expf(-.363f*z*z))*(.943f+.077f*window);
   }
   float lipSpec=0.f,nailSpec=0.f,eyeSpec=0.f;
   bool isOral=false,isNail=(mat.k==FINGERS&&mat.tex==-10);
   bool isPalm=(mat.k==FINGERS&&mat.tex==-11),isDorsum=(mat.k==FINGERS&&mat.tex==-12),isCrease=(mat.k==FINGERS&&mat.tex==-13);
   float fRoughBroad=.52f,fRoughTight=.28f,fSebumW=.28f,fSheen=.07f,fThin=.35f,fTension=0.f,fFree=0.f,fLunula=0.f;
   V fSssTint(1.f,.31f,.15f),fBackWin(0.f);
   V sssTint(0);
   if(mat.k==FACE){
     float fwd=S(72,49,x);
     float beard=0.f;
     float pores=value(V(u*.91f,v*.901f,37.184f));
     float microPore=value(V(u*2.65f,v*2.58f,71.3f));
     float tonal=noise(V(.114f*u,.131f*v,19.68f));
     float side=bell((x-58.f)/12.76f);
     float socket=bell((x-31.f)/21.2f)*bell((y-3.f)/11.48f);
     float apple=bell((x-38.f)/17.96f)*bell((y+23.4f)/13.85f);
     float nose=bell(x/8)*bell((y+20)/16);
     float noseTip=bell(x/7.5f)*bell((y+30.f)/6.5f);
     float naso=bell((x-18.31f+.478f*(y+37.f))/3.286f)*bell((y+47.f)/14.f);
     float nasaldark=bell((y+36.5f)/3.72f)*bell(x/14.f);
     float orbital=bell((y+9.56f+.013f*(x-31)*(x-31))/3.636f)*bell((x-31.143f)/16.21f);
     float underlip=bell((y+68)/5.37f)*bell(x/19.f);
     float glabella=bell((y-9)/16.f)*bell(x/11);
     float corner=bell((x-22)/3.5f)*bell((y+56.6f)/4.17f);
     float phil=bell((y+44.1f)/4.16f)*bell(x/5);
     float browline=bell((y-12.f)/4.61f)*bell((x-31.f)/19.25f);
     float ear=S(34,64,x);
     float above=S(32,72,y);
     float jaw=S(-64,-105,y);
     float lowerjaw=.653f*jaw+.21f*side;
     // Subtle pore micro-normal perturbation so grazing light catches skin texture naturally.
     float pDx=value(V(u*2.65f+.18f,v*2.58f,71.3f))-microPore;
     float pDy=value(V(u*2.65f,v*2.58f+.18f,71.3f))-microPore;
     V tRef=isMan?sonRight:womanRight,uRef=isMan?sonUp:womanUp;
     float poreAmt=(isMan?.038f:.032f)*fwd;
     N=unit(N+(tRef*pDx+uRef*pDy)*poreAmt);
     oc=(1-.30f*socket-.185f*orbital-.175f*naso-.30f*nasaldark-.225f*underlip-.125f*phil-.195f*corner-.135f*browline);
     oc*=1-(isMan?.20f:.245f)*above-.18f*side-(isMan?.32f:.225f)*lowerjaw;
     // Natural capillary warmth across cheeks, nose tip, chin & orbital contour.
     float flush=.115f*apple+.085f*noseTip+.055f*nose+.04f*browline;
     A=A*V(1.f+flush,1.f-.075f*apple-.065f*noseTip-.045f*nose,1.f-.095f*nose-.055f*noseTip+.068f*orbital);
     A*=.895f+.135f*tonal+.058f*pores+.028f*microPore;
     float warmSkin=.064f*apple+.048f*noseTip+.034f*nose+.032f*orbital;
     A=A*V(1.00f+warmSkin,1.015f-.19f*warmSkin,1.038f-.34f*warmSkin);
     // Soft warm red-amber subsurface scatter around the diffuse terminator.
     float termWrap=bell(dot(N,keydir)*2.1f);
     sssTint=V(.38f,.095f,.045f)*termWrap*(.35f+.65f*(apple+noseTip+.4f*socket));
     if(isMan){
       float depth=dot(p-sonOrigin,sonFront)*960.f;
       float k=whiskers(x,y+4.71f*(tonal-.5f),depth);
       // Soft natural follicular shadow blends the directional beard seamlessly into skin.
       beard=sat(k*(.64f+.30f*pores+.18f*(tonal-.5f)));
       A=mix(A,rgb(0x211815),beard*.92f);
       oc*=1.f-.085f*socket-.127f*naso-.094f*orbital-.11f*nasaldark-.10f*k;
       oc*=1.f-.124f*bell((y-44.f)/24.7f)*S(12,53,x);
       hairWeight=beard;
     }
     if(!isMan){
        float breakF=.68f+.32f*noise(V(u*.18f,v*.22f,11.4f));
        float forehead=(bell((y-34-.0018f*x*x+1.73f*cosf(x*.157f))/1.48f)+.50f*bell((y-42+.048f*x)/1.18f))*breakF;
        float crows=bell((x-49.6f)/8.63f)*(bell((y+4.18f+.367f*(x-45))/1.38f)+.66f*bell((y+.95f-.133f*(x-45))/1.18f))*breakF;
        float cheeks=bell((y+13.2f+.014f*sq(x-32.f))/3.2f)*bell((x-34.f)/16.f);
        float underEye2=bell((y+18.4f+.012f*sq(x-32.f))/2.8f)*bell((x-33.f)/14.f);
        // Subtle chin mentalis dimpling during restrained emotion (25–29s).
        float dimple=womanMentalis*bell(x/13.f)*bell((y+84.f)/7.f)*(.5f+.5f*sinf(u*1.7f)*cosf(v*1.5f));
        oc*=1-.135f*forehead*bell(x/35)-.155f*crows-.13f*orbital-.115f*cheeks-.075f*underEye2-.185f*naso-.085f*lowerjaw-.14f*dimple;
        // Soft natural mottling (preserving mature character without harsh muddy blotches).
        A=mix(A,W*(.276f*A.x+.623f*A.y+.101f*A.z),.052f+.014f*pores);
        float pigment=value(V(u*.44f,v*.39f,2.74f));
        float wrinkle=bell((x-46.7f)/8.74f)*bell((y+7.f)/4.14f);
        oc*=1.f-.088f*S(.70f,.94f,pigment)*(apple+.26f*jaw)-.070f*wrinkle;
        // Delicate contact shadow below the gold wire glasses rims & nose pads.
        float rimShadow=bell((x-32.5f)/22.f)*bell((y+19.8f+.008f*sq(x-32.5f))/2.4f);
        float padShadow=bell((x-9.4f)/2.8f)*bell((y-1.0f)/3.6f);
        oc*=1.f-.085f*rimShadow-.11f*padShadow;
        // Gentle satin highlights on nose bridge/tip, forehead, apples of cheeks & philtrum.
        float tZone=.62f*noseTip+.46f*nose+.22f*glabella+.48f*apple+.22f*phil;
        gloss*=.76f+tZone;
        A+=V(.020f,.009f,.005f)*(socket*.85f+apple*.78f+orbital*.42f+noseTip*.6f);
     }else{
        gloss*=.92f+.85f*nose+.37f*glabella+.74f*apple;
     }
   }else if(mat.k==MOUTH){
     if(mat.tex==-3){
       // Deep warm recessed oral cavity shadow when lips part slightly.
       isOral=true;
       A=rgb(0x1f0a0a);oc=.28f;gloss=0.f;
     }else{
       bool upper=(mat.tex==-1);
       float k=u*2.f-1.f,rk=fabsf(k);
       // Vertical lip micro-creases + organic variation across vermilion.
       float groove=sinf(k*42.f+value(V(u*28.f,v*4.f,9.2f))*3.1f)*.5f+.5f;
       float fineLip=value(V(u*95.f,v*8.f,17.4f));
       float cornerDark=S(.58f,1.f,rk);
       float innerWet=S(.34f,0.f,v);
       float vermBorder=S(.72f,1.f,v);
       float centerPlump=bell(rk/.48f)*sinf(pi*clamp(v,0.f,1.f));
       V deepTone=A*V(.62f,.48f,.48f);
       V warmTone=A*V(1.14f,1.02f,.98f);
       A=mix(A,deepTone,.42f*cornerDark+.34f*innerWet);
       A=mix(A,warmTone,.28f*centerPlump+.12f*vermBorder);
       A*=.90f+.11f*groove+.07f*fineLip;
       // Subtle vertical crease normal nudge for natural catchlight breakup.
       V tRef=isMan?sonRight:womanRight;
       N=unit(N+tRef*((groove-.5f)*(isMan?.045f:.032f)));
       oc=.82f+.14f*centerPlump-.26f*cornerDark-.20f*innerWet;
       lipSpec=(upper?.58f:1.0f)*(isMan?.42f:1.0f)*(.55f+.45f*centerPlump+.25f*innerWet)*(.78f+.22f*fineLip);
       gloss*=.95f+lipSpec*.65f;
       sssTint=V(.24f,.06f,.03f)*bell(dot(N,keydir)*2.f)*.5f;
     }
   }else if(mat.k==LOCKS){hairWeight=1;oc=.84f;}
   else if(mat.k==LIDS){
     oc=.78f+.14f*v;
     gloss*=.34f;
     sssTint=V(.16f,.045f,.025f)*bell(dot(N,keydir)*2.f)*.35f;
   }else if(mat.k==GAZE){
     // Per-pixel photorealistic eye: sclera, corner tint, tear caruncle, limbal ring,
     // radial iris fibers, collarette, pupil, upper-lid shadow & crisp wet corneal specular.
     int eidx=clamp(-10-mat.tex,0,3);
     const EyeState &es=eyeState[eidx];
     bool eyeMale=eidx>=2;
     float span=eyeMale?29.72f:30.964f;
     float glance=12.38f*es.gazeX;
     float lx=(u-.449f)*span-es.side*glance;
     float ly=((v*(1.f-es.blink)-.515f)*9.75f)+8.64f*es.down;
     float d=sqrtf(lx*lx+ly*ly);
     float ang=atan2f(ly,lx);
     // Sclera with warm capillary corners and soft pink medial tear caruncle (u near 0).
     float cornerWarm=max(S(.19f,0.f,u),S(.82f,1.f,u));
     float sclNoise=value(V(u*24.f,v*16.f,5.7f));
     V scleraBase=eyeMale?rgb(0xd4b9a4):rgb(0xe8cfc0);
     V sclera=mix(scleraBase,rgb(0xb87664),.34f*cornerWarm+.08f*sclNoise*cornerWarm);
     float caruncle=S(.14f,.035f,u)*bell((v-.48f)/.30f);
     sclera=mix(sclera,rgb(0xa8584d),.68f*caruncle);
     // Smooth anti-aliased iris with radial stroma fibers, collarette & dark limbal ring.
     float irisR=eyeMale?6.22f:6.06f;
     float pupilR=eyeMale?2.68f:2.58f;
     float irisMask=S(irisR+.42f,irisR-.32f,d);
     float limbus=S(irisR*.72f,irisR*.96f,d);
     float radNorm=sat((d-pupilR)/(irisR-pupilR));
     float fibers=.5f+.5f*sinf(ang*29.f+value(V(cosf(ang)*4.f,sinf(ang)*4.f,d*.85f))*3.8f);
     float fibers2=.5f+.5f*cosf(ang*53.f-radNorm*4.5f);
     float stroma=.55f*fibers+.45f*fibers2;
     V irisInner=eyeMale?rgb(0x3f2216):rgb(0x4f2b18);
     V irisOuter=eyeMale?rgb(0x1e100a):rgb(0x28140c);
     V irisCol=mix(irisInner,irisOuter,radNorm)*(.78f+.44f*stroma);
     // Soft warm refracted crescent in lower iris opposite top light.
     float crescent=S(.30f,.76f,1.f-v)*S(pupilR,pupilR+1.2f,d)*S(irisR,irisR-1.4f,d);
     irisCol+=V(.11f,.055f,.022f)*(eyeMale?.50f:.82f)*crescent;
     // Dark limbal ring framing the iris edge.
     irisCol=mix(irisCol,rgb(0x160d0e),limbus*.78f);
     // Softly anti-aliased deep pupil.
     float pupilMask=S(pupilR+.26f,pupilR-.22f,d);
     irisCol=mix(irisCol,rgb(0x090809),pupilMask);
     A=mix(sclera,irisCol,irisMask);
     // Strong upper-eyelid ambient shadow gradient for authentic depth under the lash line.
     float lidShade=1.f-.52f*S(.48f,1.0f,v)-.18f*sq(1.f-v)-.16f*cornerWarm;
     oc=clamp(lidShade,.28f,1.f);
     gloss*=1.15f;
     eyeSpec=1.0f;
   }else if(mat.k==FINGERS){
     auto safePow=[](float x,float e){return powf(max(x,1e-6f),e);};
     auto safeSqrt=[](float x){return sqrtf(max(x,0.f));};
     // Deterministic hash-based 2D value noise (zero fract(sin()) artifacts, strictly UV-locked).
     auto h2=[](int ix,int iy){return rnm(uint(ix)*73856093u^uint(iy)*19349663u^0x9e3779b9u);};
     auto vn2=[&](float px,float py){
       int ix=int(floorf(px)),iy=int(floorf(py));
       float fx=S(0.f,1.f,px-ix),fy=S(0.f,1.f,py-iy);
       return mix(mix(h2(ix,iy),h2(ix+1,iy),fx),mix(h2(ix,iy+1),h2(ix+1,iy+1),fx),fy);
     };
     // Triangle tangent basis from mesh UVs (works in any wave pose, zero swimming!).
     V e1=b1.p-a.p,e2=c.p-a.p;
     float du1=b1.u-a.u,dv1=b1.v-a.v,du2=c.u-a.u,dv2=c.v-a.v;
     float det=du1*dv2-du2*dv1;
     float uc=clamp(u,0.f,1.f),vc=clamp(v,0.f,1.f);
     // Compensate u=0.5-0.5*sin(a) cleanly and guard det spikes right at sa=+-1 (uvU=0/1) to kill 1-px dashed stitches.
     float cosPhi=safeSqrt(1.f-sq(uc*2.f-1.f));
     V tUraw(0),tVraw(0);
     float worldSpanU=0.f;
     bool detValid=(fabsf(det)>1e-5f&&cosPhi>.18f);
     if(detValid){
       float inv=1.f/det;
       tUraw=(e1*dv2-e2*dv1)*inv;
       tVraw=(e2*du1-e1*du2)*inv;
       worldSpanU=safeSqrt(dot(tUraw,tUraw));
     }
     V tU=tUraw-N*dot(tUraw,N),tV=tVraw-N*dot(tVraw,N);
     float lu2=dot(tU,tU),lv2=dot(tV,tV);
     tU=(detValid&&lu2>1e-12f)?tU*(1.f/sqrtf(lu2)):unit(cross(fabsf(N.y)>.9f?X:Y,N));
     tV=(detValid&&lv2>1e-12f)?tV*(1.f/sqrtf(lv2)):unit(cross(N,tU));
     // Aggressive distance-based AA filtering so >1.65m renders silky smooth (zero scribbles/netting!).
     float resFine=1.f-S(.26f,.90f,h.t);
     float resCoarse=1.f-S(.48f,1.65f,h.t);
     float diamNorm=(worldSpanU*max(cosPhi,.18f))/(isMan?1.08f:.91f);
     float isPalmBody=detValid?S(.030f,.048f,diamNorm):0.f;
     // Smooth transition weights: ZERO binary seam at u=0/1 (-11 vs -12) or wrist v=0 (vs -1 arm)!
     float sideFade=S(0.f,.36f,min(uc,1.f-uc));
     float wristFade=mix(1.f,S(0.f,.28f,vc),isPalmBody);
     float blendW=sideFade*wristFade;
     // Unify neutral hand/arm base skin tone slightly closer to her warm face/forearm.
     V armBase=isMan?A:A*V(1.06f,1.08f,1.06f);
     float NoV=sat(dot(N,E));
     // Subtle backlit window direction from passing train coaches on the -X track side.
     V winBack=unit(V(-.88f,.28f,-.36f));
     if(!isMan){
       fBackWin=V(1.f,.33f,.15f)*study::translucency(N,E,winBack,.36f,2.6f,.22f)*(.22f+.78f*window)*(.30f+.70f*pass);
     }
     if(isNail){
       // Natural unpolished keratin fingernail plate: subtle warm rose-taupe, NOT French manicure!
       float xn=clamp(uc*2.f-1.f,-1.f,1.f),axn=fabsf(xn);
       float yn=vc;
       float mottle=vn2(uc*11.f+3.1f,yn*13.f+5.7f);
       float capStreak=vn2(xn*29.f+7.3f,yn*6.5f+2.1f);
       // Subtle pale lunula crescent near cuticle base.
       float lunArc=.025f+.165f*safeSqrt(1.f-sq(clamp(xn/.84f,-1.f,1.f)));
       fLunula=S(lunArc+.075f,lunArc-.045f,yn)*S(-.01f,.045f,yn);
       // Delicate rosy-plum onychodermal seal band just before narrow translucent free edge.
       float onycho=expf(-sq((yn-.855f)/.042f));
       fFree=S(.865f,.955f,yn);
       float onychoMask=onycho*(1.f-.65f*fFree);
       // Calibrated close to surrounding skin luminance so nails look organic from close AND far.
       V baseRef=mix(armBase,isMan?rgb(0x9e624d):rgb(0x9f624c),.48f);
       V bedDark=baseRef*V(1.04f,.86f,.84f)+V(.030f,.010f,.009f);
       V bedLight=baseRef*V(1.13f,.98f,.94f)+V(.048f,.022f,.018f);
       V bed=mix(bedDark,bedLight,.46f+.32f*capStreak+.18f*mottle);
       bed=mix(bed,baseRef*V(.82f,.56f,.54f),onychoMask*.26f);
       // Slightly softer pale lateral margin meeting the lateral folds.
       bed=mix(bed,baseRef*V(1.10f,1.04f,1.01f),.20f*S(.72f,1.f,axn));
       // Restrained lunula & narrow translucent warm-beige free edge (never chalky white!).
       V lunCol=baseRef*1.16f+V(.075f,.058f,.046f);
       V freeCol=baseRef*1.18f+V(.085f,.068f,.048f);
       V nailCol=mix(bed,lunCol,fLunula*.26f);
       nailCol=mix(nailCol,freeCol*(.94f+.12f*mottle),fFree*.38f);
       // Soft lateral nail-fold & cuticle AO.
       float latAO=1.f-.22f*S(.74f,1.f,axn)*(1.f-.60f*fFree);
       float cutAO=1.f-.18f*S(.16f,0.f,yn);
       // Subtle longitudinal keratin striations + gentle C-arch plate normal curvature.
       float sf=46.f;
       float dStriat=(cosf(xn*sf+.85f*sinf(yn*9.f))*.020f+cosf(xn*sf*2.f-.55f*yn*7.f)*.008f)*S(.04f,.18f,yn)*resFine;
       float plateCurve=xn*.048f*(1.f-.25f*fFree);
       N=unit(N+tU*(plateCurve+dStriat)+tV*(-.014f*(1.f-yn)*resCoarse));
       A=nailCol;
       oc=clamp(latAO*cutAO,.52f,1.f);
       fRoughTight=.095f+.045f*fFree+.020f*fLunula+.016f*mottle;
       fRoughBroad=.26f+.06f*fFree;
       fThin=.40f+.38f*fFree;
       fSssTint=mix(V(.90f,.31f,.18f),V(.95f,.68f,.44f),fFree);
       gloss*=.95f;
       nailSpec=1.f;
     }else if(isCrease){
       // Subtle tucked eponychium cuticle rim blending softly into surrounding finger skin.
       float mottle=vn2(uc*14.f+1.7f,vc*16.f+4.3f);
       float edgeLift=S(.14f,.76f,vc);
       V cutTone=mix(armBase*V(.90f,.82f,.78f),armBase*V(1.06f,1.02f,.98f),.45f*edgeLift+.15f*mottle);
       float grooveAO=.80f+.16f*S(0.f,.58f,vc);
       float microD=vn2(uc*32.f+2.3f,vc*24.f)-.5f;
       N=unit(N+tV*(microD*.018f*resFine));
       A=cutTone;
       oc=clamp(grooveAO,.62f,1.f);
       fRoughBroad=.53f;
       fRoughTight=.33f;
       fSebumW=.14f;
       fSheen=.07f;
       fThin=.24f;
       fSssTint=V(.82f,.28f,.14f);
       gloss*=.32f;
     }else if(isPalm||isDorsum){
       // Ultra-subtle UV-locked skin grain (zero fish-netting/scales!).
       float pScale=(isPalmBody>.5f)?18.f:10.f;
       float qx=uc*pScale,qy=vc*pScale*1.25f;
       float wN=vn2(qx*.35f+2.1f,qy*.35f+7.3f)-.5f;
       float rx=(qx*.952f-qy*.305f)+.18f*wN;
       float ry=(qx*.305f+qy*.952f)+.18f*wN;
       auto fLine=[&](float px,float py,float ang,float sx,float sy){
         float ca=cosf(ang),sa=sinf(ang);
         float lx=(px*ca-py*sa)*sx,ly=(px*sa+py*ca)*sy;
         float j=.24f*(vn2(lx*.45f+1.3f,ly*.45f+5.9f)-.5f);
         float f=fabsf(fract(ly+j)-.5f)*2.f;
         return S(0.f,.36f,f);
       };
       float g1=fLine(rx,ry,.06f,1.05f,1.35f);
       float g2=fLine(rx,ry,-1.04f,1.08f,1.28f);
       float furrow=max(1.f-g1,1.f-g2)*resFine;
       // Delicate follicle pores at tight macro range only.
       float prBase=vn2(qx*3.6f+11.2f,qy*3.6f+4.8f);
       float prMask=S(.81f,.96f,prBase)*resFine;
       float fDx=(fLine(rx+.045f,ry,.06f,1.05f,1.35f)-g1)+(fLine(rx+.045f,ry,-1.04f,1.08f,1.28f)-g2);
       float fDy=(fLine(rx,ry+.045f,.06f,1.05f,1.35f)-g1)+(fLine(rx,ry+.045f,-1.04f,1.08f,1.28f)-g2);
       float poreDx=vn2(qx*3.6f+.16f+11.2f,qy*3.6f+4.8f)-prBase;
       float poreDy=vn2(qx*3.6f+11.2f,qy*3.6f+.16f+4.8f)-prBase;
       float mottle=vn2(qx*.28f+4.2f,qy*.28f+1.7f);
       float mottle2=vn2(qx*.85f+9.1f,qy*.85f+6.4f);
       float latDist=fabsf(uc*2.f-1.f);
       float thinEdge=S(.56f,1.0f,latDist);
       float tipMask=S(.68f,.98f,vc)*(1.f-isPalmBody)*sideFade;
       float webMask=S(.22f,0.f,vc)*(1.f-isPalmBody)*sideFade;
       // Silhouette grazing boost for warm backlit subsurface glow (strictly smooth across uvU=0/1).
       fThin=sat(.22f+.62f*thinEdge+.46f*tipMask+.58f*webMask+.28f*sq(1.f-NoV));
       // Exact neutral baseline matching arm() (-1) with fixed UV frequency (zero isPalmBody dependence at u=0/1!).
       float nMot1=vn2(uc*3.2f+4.2f,vc*3.8f+1.7f);
       float nMot2=vn2(uc*9.0f+9.1f,vc*10.5f+6.4f);
       V neutCol=armBase*(.94f+.08f*nMot1+.04f*nMot2);
       float neutOc=.86f+.10f*N.y;
       if(isPalm){
         // Smoothly lift palmar skin paler/warmer-ochre, fading to exact neutral edge at sideFade/wristFade!
         V palmLift=mix(neutCol,V(neutCol.x*.74f+.16f,neutCol.y*.72f+.10f,neutCol.z*.64f+.062f),.44f);
         float thenarBlush=expf(-sq((uc-.24f)/.20f)-sq((vc-.36f)/.22f))*isPalmBody;
         float hypoBlush=expf(-sq((uc-.79f)/.17f)-sq((vc-.39f)/.24f))*isPalmBody;
         float padRowBlush=expf(-sq((vc-.86f)/.12f))*isPalmBody;
         float tipBlush=S(.68f,.96f,vc)*(1.f-isPalmBody);
         float blush=sat((thenarBlush*.68f+hypoBlush*.58f+padRowBlush*.44f+tipBlush*.72f)*(.78f+.35f*mottle));
         V rosy=mix(palmLift,V(.47f,.16f,.11f),.28f*blush);
         // Soft warm-rosy flexion crease shading locked EXACTLY to anatomy.h's sculpted life/head/heart curves!
         float creaseLine=0.f,creaseSlopeV=0.f;
         if(isPalmBody>.3f){
           auto segD=[&](float px,float py,float ax,float ay,float bx,float by,float cx,float cy){
             float best=1e9f,lx=ax,ly=ay;
             for(int i=1;i<=8;i++){
               float t=i*.125f,g=1.f-t;
               float nx=g*g*ax+2.f*g*t*bx+t*t*cx,ny=g*g*ay+2.f*g*t*by+t*t*cy;
               float dx=nx-lx,dy=ny-ly,l2=dx*dx+dy*dy+1e-12f;
               float s=clamp(((px-lx)*dx+(py-ly)*dy)/l2,0.f,1.f);
               float ex=px-(lx+dx*s),ey=py-(ly+dy*s);
               best=min(best,ex*ex+ey*ey);lx=nx;ly=ny;
             }
             return safeSqrt(best);
           };
           float sNorm=1.f-2.f*uc;
           float dLife=segD(sNorm,vc,.72f,.72f,.24f,.54f,.18f,.17f);
           float dHead=segD(sNorm,vc,.68f,.70f,.05f,.62f,-.62f,.52f);
           float dHeart=segD(sNorm,vc,-.84f,.70f,-.24f,.79f,.38f,.88f);
           float c1=expf(-sq(dLife/.038f)),c2=expf(-sq(dHead/.034f)),c3=expf(-sq(dHeart/.036f));
           creaseLine=sat(max(c1*.68f,max(c2*.58f,c3*.56f)))*isPalmBody*resCoarse;
           float dLifeV=segD(sNorm,vc+.018f,.72f,.72f,.24f,.54f,.18f,.17f)-dLife;
           creaseSlopeV=-dLifeV*c1*20.f*isPalmBody*resCoarse;
         }else{
           float pip=vc-.455f,dip=vc-.752f;
           float cP=expf(-sq(pip/.024f)),cD=expf(-sq(dip/.022f));
           creaseLine=(cP*.52f+cD*.46f)*(1.f-isPalmBody)*resCoarse;
           creaseSlopeV=(pip*cP*.52f+dip*cD*.46f)*18.f*(1.f-isPalmBody)*resCoarse;
         }
         // Fine curved papillary dermatoglyphic fingerprint ridges (subtle macro only).
         float pPad=(isPalmBody>.5f)?(.24f*S(.12f,.95f,vc)):(.22f+.78f*S(.66f,.92f,vc));
         float rDist=safeSqrt(sq((uc-.5f)*1.15f)+sq((vc-((isPalmBody>.5f)?.52f:.83f))*.85f)+1e-5f);
         float ridgeFreq=(isPalmBody>.5f)?110.f:145.f;
         float ridgeGrad=sinf(rDist*ridgeFreq+2.2f*mottle2)*pPad*resFine;
         // Subtle living-skin crease darkening (max, never additive bruise/dirt spot!).
         V targetCol=mix(rosy,rosy*V(.74f,.59f,.53f),.18f*creaseLine);
         targetCol=mix(targetCol,targetCol*V(.96f,.94f,.92f),.025f*furrow);
         A=mix(neutCol,targetCol,blendW);
         float nAmt=.007f*blendW*resFine;
         N=unit(N+tU*(-fDx*nAmt+poreDx*.006f*blendW+ridgeGrad*(uc-.5f)*.014f*blendW)
                  +tV*(-fDy*nAmt+poreDy*.006f*blendW+ridgeGrad*(vc-.78f)*.012f*blendW-creaseSlopeV*.028f*blendW));
         float targetOc=.91f+.06f*N.y-.06f*creaseLine-.02f*furrow;
         oc=clamp(mix(neutOc,targetOc,blendW),.56f,1.f);
         fRoughBroad=mix(.50f,.58f+.05f*creaseLine,blendW);
         fRoughTight=mix(.28f,.38f,blendW);
         fSebumW=mix(.24f,.10f*(1.f-.35f*creaseLine),blendW);
         fSheen=mix(.075f,.110f,blendW);
         fSssTint=mix(V(.86f,.26f,.13f),V(.72f,.30f,.14f),blendW);
         gloss*=mix(.36f,.25f,blendW);
       }else{
         // Dorsal hand/fingers: smooth warm tone, whisper-subtle veins & soft horizontal joint creases (NO bullseyes/scales!).
         V dorsCol=neutCol;
         float knuckleCrease=0.f,knuckleSlopeV=0.f,veinLift=0.f;
         if(isPalmBody>.25f){
           // Subtle branching subdermal dorsal metacarpal veins (soft, never blue marker!).
           auto veinDist=[&](float u0,float v0,float u1,float v1,float bend){
             float t=sat((vc-v0)/max(v1-v0,1e-4f));
             float vu=mix(u0,u1,t)+bend*sinf(t*pi)+.014f*sinf(t*9.5f+u0*11.f);
             return fabsf(uc-vu);
           };
           float d1=veinDist(.36f,.06f,.26f,.84f,-.032f);
           float d2=veinDist(.50f,.04f,.49f,.86f,.025f);
           float d3=veinDist(.63f,.07f,.72f,.82f,.028f);
           float d4=veinDist(.39f,.46f,.30f,.74f,-.016f);
           float dv=min(min(d1,d2),min(d3,d4));
           float rad=.019f+.010f*S(.78f,.08f,vc);
           float dNorm=mix(.020f,.050f,S(.15f,.85f,vc))+.014f*mottle;
           float blurW=rad*.98f+dNorm*1.12f;
           float core=expf(-sq(dv/blurW));
           float halo=.38f*expf(-sq(dv/(blurW*1.90f)));
           float cov=sat(.88f*core+halo)*S(.05f,.18f,vc)*S(.90f,.66f,vc)*isPalmBody;
           float effDepth=dNorm+.42f*rad*(1.f-core);
           V T_over(expf(-2.f*effDepth*9.5f),expf(-2.f*effDepth*34.f),expf(-2.f*effDepth*62.f));
           V blood(.042f,.010f,.026f);
           V veinCol(mix(dorsCol.x,blood.x,T_over.x),mix(dorsCol.y,blood.y,T_over.y),mix(dorsCol.z,blood.z,T_over.z));
           veinCol=mix(veinCol,veinCol*V(.78f,1.03f,1.12f),.32f);
           dorsCol=mix(dorsCol,veinCol,cov*(isMan?.26f:.35f)*resCoarse);
           veinLift=expf(-dNorm/.032f)*core*isPalmBody;
           // Soft MCP knuckle row blush & gentle ridge sheen.
           float mcpB=expf(-sq((vc-.895f)/.078f));
           float kCondyle=0.f;
           for(int ki=0;ki<4;ki++){
             float ku=.155f+ki*.23f;
             kCondyle=max(kCondyle,expf(-sq((uc-ku)/.075f)));
           }
           fTension=mcpB*kCondyle*isPalmBody*blendW;
           float blush=mcpB*(.50f+.50f*kCondyle)*(.75f+.35f*mottle);
           dorsCol=mix(dorsCol,V(.43f,.13f,.095f),.21f*blush);
           dorsCol=mix(dorsCol,dorsCol*V(1.07f,1.04f,1.02f),.18f*fTension);
         }else{
           // Soft slightly curved transverse horizontal flexion creases (2-3 gentle arcs, zero bullseyes!).
           auto hCreases=[&](float vCenter,float spread){
             float uOff=(uc-.5f)*2.f;
             float env=expf(-sq(uOff/.58f));
             float bow=.018f*uOff*uOff;
             float l0=(vc-(vCenter+bow));
             float l1=(vc-(vCenter-.030f+.010f*uOff*uOff));
             float l2=(vc-(vCenter+.030f+.012f*uOff*uOff));
             float g0=expf(-sq(l0/.011f)),g1=expf(-sq(l1/.009f)),g2=expf(-sq(l2/.009f));
             float cr=(g0*.78f+g1*.50f+g2*.46f)*env;
             float cond=expf(-sq((vc-vCenter)/.065f))*env;
             float slope=(l0*g0*.78f+l1*g1*.50f+l2*g2*.46f)*36.f*env*spread;
             return V(cr,cond,slope);
           };
           V fPIP=hCreases(.455f,.50f);
           V fDIP=hCreases(.755f,.42f);
           knuckleCrease=sat(fPIP.x*.75f+fDIP.x*.65f)*(1.f-isPalmBody)*resCoarse;
           fTension=sat(fPIP.y*.55f+fDIP.y*.45f)*(1.f-isPalmBody)*blendW;
           knuckleSlopeV=(fPIP.z+fDIP.z)*(1.f-isPalmBody)*resCoarse;
           float periBlush=(expf(-sq((vc-.455f)/.10f))*.45f+expf(-sq((vc-.755f)/.09f))*.50f+S(.82f,.98f,vc)*.48f)*(1.f-isPalmBody);
           dorsCol=mix(dorsCol,V(.44f,.14f,.10f),.18f*periBlush);
           dorsCol=mix(dorsCol,dorsCol*V(1.08f,1.05f,1.02f),.18f*fTension*(1.f-.6f*knuckleCrease));
         }
         // Whisper-subtle skin texture darkening (0.045 max, NOT 0.46 reptile scales!).
         dorsCol=mix(dorsCol,dorsCol*V(.90f,.86f,.83f),.045f*furrow*(1.f-.5f*veinLift));
         dorsCol=mix(dorsCol,dorsCol*V(.79f,.69f,.64f),.16f*knuckleCrease);
         // Smooth blend back to exact neutral arm skin across lateral edges & wrist!
         A=mix(neutCol,dorsCol,blendW);
         float fScale=.011f*(1.f-.55f*veinLift)*blendW*resFine;
         N=unit(N+tU*(-fDx*fScale+poreDx*.009f*blendW)+tV*(-fDy*fScale+poreDy*.009f*blendW-knuckleSlopeV*.016f*blendW));
         float targetOc=.88f+.09f*N.y-.04f*furrow-.09f*knuckleCrease;
         oc=clamp(mix(neutOc,targetOc,blendW),.56f,1.f);
         fRoughBroad=mix(.50f,mix(.46f,.36f,sat(veinLift*.75f+fTension*.55f))+.04f*knuckleCrease,blendW);
         fRoughTight=mix(.28f,mix(.24f,.17f,sat(veinLift*.65f+fTension*.55f))+.06f*prMask,blendW);
         fSebumW=mix(.24f,.36f*(1.f-.30f*furrow)*(1.f-.50f*prMask),blendW);
         fSheen=mix(.075f,.068f+.032f*(1.f-furrow),blendW);
         fSssTint=V(.92f,.27f,.13f);
         gloss*=mix(.36f,.38f+.28f*fTension,blendW);
       }
     }else{
       // Forearm, wrist, neck, or ear (mat.tex == -1): seamless periodic UV noise matching hand base.
       float ca=cosf(uc*tau)*2.f,sa=sinf(uc*tau)*2.f;
       float nGrain=value(V(ca*4.5f,sa*4.5f,vc*24.f+3.f));
       float nMottle=value(V(ca*1.6f+5.f,sa*1.6f+2.f,vc*7.f+11.f));
       float dG=value(V(ca*4.5f+.2f,sa*4.5f,vc*24.f+3.f))-nGrain;
       float dV=value(V(ca*4.5f,sa*4.5f,vc*24.f+3.2f))-nGrain;
       N=unit(N+(tU*dG+tV*dV)*(.012f*resFine));
       oc=.86f+.10f*N.y;
       gloss*=.36f;
       A=armBase*(.94f+.08f*nMottle+.04f*nGrain);
       fRoughBroad=.50f;
       fRoughTight=.28f;
       fSebumW=.24f;
       fSheen=.075f;
       fThin=.24f;
       fSssTint=V(.86f,.26f,.13f);
     }
     sssTint=fSssTint*bell(dot(N,keydir)*2.0f)*.26f;
   }
   if(!bounce&&h.t<14.f&&mat.k!=LOCKS&&mat.k!=SHIRT){
     if(mat.k==FINGERS&&h.t<12.f&&live.scene){
       // Soft distance-attenuated local contact AO & self-shadowing strictly against live.scene
       // (captures tight 2-3mm bangles, interdigital webs, curled fingers & wrist creases!).
       V start=p+.0010f*N;
       auto liveDist=[&](V dir,float far)->float{
         Ray r{start.x,start.y,start.z,.0014f,dir.x,dir.y,dir.z,0,far,~0u,0,0};
         r.geom=~0u;
         rtcIntersect1(live.scene,&r,nullptr);
         return r.hi<far?r.hi:-1.f;
       };
       // Compute a safe tangent frame for hemisphere local AO rays.
       V aoU=unit(cross(fabsf(N.y)>.9f?X:Y,N)),aoV=cross(N,aoU);
       float occSum=0.f;
       const float reach=.068f;
       const V dirs[6]={
         N,
         unit(N*.62f+aoU*.78f),
         unit(N*.62f-aoU*.78f),
         unit(N*.62f+aoV*.78f),
         unit(N*.62f-aoV*.78f),
         unit(cooldir+N*.48f)
       };
       for(int i=0;i<6;i++){
         float dHit=liveDist(dirs[i],reach);
         if(dHit>0.f)occSum+=expf(-dHit*36.f);
       }
       float aoFactor=clamp(1.f-.38f*(occSum/6.f),.56f,1.f);
       oc*=aoFactor;
       // Short soft local self-shadow for key & back rim (penumbra softens rapidly with distance).
       float dKey=liveDist(keydir,.095f);
       if(dKey>0.f)lam*=mix(.56f,.90f,sat(dKey/.095f));
       else if(shadow(p+.00126f*N,p+.00126f*N+keydir*.113f,.003f,false))lam*=.64f;
       float dBack=liveDist(unit(backdir+N*.38f),.11f);
       if(dBack>0.f)reverse*=mix(.40f,.84f,sat(dBack/.11f));
     }else{
       V start=p+.00126f*N;
       if(shadow(start,start+keydir*.113f,.003f,false))lam*=.576f;
       if(shadow(start,start+unit(cooldir+N*.43f)*.066f,.003f,false))oc*=.804f;
       if(shadow(start,start+unit(backdir+N*.45f)*.12f,.003f,false))reverse*=.34f;
     }
   }
   V fill=V(.21,.213,.227)*(.76f+.24f*N.y)+V(.146,.198,.243)*env;
   V lit=(k0*(lam*.647f+wrap*.197f)+fill+V(1,.564,.287)*reverse*.553f)*lamp;
   V spec=V(.053,.039,.027)*gloss*(1-.71f*hairWeight);
   spec+=V(.067,.054,.046)*powf(max(0.f,rim),3.48f)*(.074f+.676f*reverse+.411f*env);
   if(mat.k==LOCKS){
      // Kajiya-Kay-inspired dual-highlight hair sheen: primary crisp white-warm + shifted amber strand lobe.
      V tRef=isMan?sonUp:womanUp;
      V H1=unit(E+keydir),H2=unit(E+backdir);
      float sinTH1=sqrtf(max(0.f,1.f-sq(dot(tRef,H1))));
      float sinTH2=sqrtf(max(0.f,1.f-sq(dot(tRef,H2))));
      float primaryLobe=powf(max(0.f,sinTH1),26.f);
      float secondaryLobe=powf(max(0.f,sinTH2),9.5f);
      float sheenMask=.38f+.62f*value(p*452.1f);
      spec*=.40f;
      spec+=V(.092f,.062f,.038f)*secondaryLobe*sheenMask+V(.058f,.048f,.040f)*primaryLobe*sheenMask;
   }
   if(mat.k==SHIRT){
      lit*=.841f+.173f*value(p*159.f);
      spec*=.291f;
   }
   if(!isMan){
      float high=sat(dot(N,unit(V(-1.06,.081,.64))));
      lit+=V(.391,.226,.083)*window*(.183f+.91f*high);
      // The distant fluorescent canopy grazes the cheek as the train clears.
      lit+=V(.168,.237,.337)*(1-pass)*(.269f+.71f*high);
      if(mat.k==FACE||mat.k==MOUTH||mat.k==LIDS||mat.k==GAZE){
        lit+=V(.106,.087,.073)*(1.f-.47f*pass);
        if(mat.k==FACE)spec+=V(.018,.0068,.0048)*powf(max(0.f,rim),2.73f)*sat(N.y+.57f);
      }
   }
   if(!isMan){
     float hero=sat(dot(N,E));
     float back=study::translucency(N,E,backdir,.286f,2.96f,.622f);
     float shot=study::wrapDiffuse(N,keydir,.274f);
     // Dual-lobe skin GGX: broad velvety sheen + subtle satin T-zone glint (never oily/plastic).
     V broad=study::specularGGX(N,E,keydir,.58f,V(.020,.015,.012));
     V fine=study::specularGGX(N,E,keydir,.34f,V(.022,.017,.014));
     V bounceFill=V(.172,.266,.34)*study::wrapDiffuse(N,cooldir,.36f);
     lit=lit*V(.791,.833,.896)+V(.315,.238,.163)*shot+bounceFill;
     lit+=V(.30,.085,.048)*back+sssTint*lamp;
     spec=spec*.52f+broad*.34f+fine*(mat.k==FACE?.10f:.06f);
     if(mat.k==FACE||mat.k==LIDS){
       float sheen=expf(-sq((x-33.f)/19.7f)-sq((y+14.f)/18.3f));
       float tZoneSpec=mat.k==FACE?(expf(-sq(x/7.f)-sq((y+25.f)/11.f))+.38f*expf(-sq(x/14.f)-sq((y-24.f)/14.f))):0.f;
       spec+=V(.30,.13,.068)*(sq(1.f-hero)*sat(dot(N,backdir)))+broad*.26f*sheen+fine*.16f*(sheen+tZoneSpec);
       lit+=V(.173,.115,.101)*(.2f+.86f*window)*(.23f+.65f*hero);
     }
     if(mat.k==MOUTH&&!isOral){
       V lipBroad=study::specularGGX(N,E,keydir,.40f,V(.032,.024,.022));
       V lipTight=study::specularGGX(N,E,unit(V(-.72f,.58f,.95f)),.21f,V(.042,.034,.032));
       spec=spec*.55f+(lipBroad*.52f+lipTight*.65f)*lipSpec;
       lit+=V(.15f,.09f,.08f)*(.25f+.75f*window)*(.28f+.65f*hero);
     }
     if(mat.k==FINGERS&&isNail){
       // Dielectric keratin dual-lobe specular (IOR ~1.52 -> F0=0.043f): crisp top coat + satin ridges.
       V winDir=unit(V(-.88f,.32f,.52f));
       V nailTight=study::specularGGX(N,E,keydir,fRoughTight,W*.043f);
       V nailBroad=study::specularGGX(N,E,keydir,fRoughBroad,W*.043f);
       V nailWin=study::specularGGX(N,E,winDir,fRoughTight+.04f,V(.043f,.038f,.032f))*(.25f+.75f*window)*(.30f+.70f*pass);
       V nailCool=study::specularGGX(N,E,cooldir,.20f,V(.030f,.038f,.045f));
       V fGraz=study::fresnelSchlick(hero,W*.043f)*(.22f+.50f*reverse+.32f*env);
       lit+=fSssTint*back*.38f*fThin+fBackWin*.28f*fThin;
       spec=spec*.22f+nailTight*.88f+nailBroad*.30f+nailWin*.72f+nailCool*.44f+fGraz*.26f;
     }else if(mat.k==FINGERS){
       // RGB per-channel wrap diffuse terminator bleed + backlit crimson-amber thin-edge glow.
       float ndl=dot(N,keydir);
       V wrapC=isPalm?V(.48f,.32f,.16f):V(.46f,.22f,.12f);
       V rgbDiff(max(0.f,(ndl+wrapC.x)/(1.f+wrapC.x)),
                 max(0.f,(ndl+wrapC.y)/(1.f+wrapC.y)),
                 max(0.f,(ndl+wrapC.z)/(1.f+wrapC.z)));
       V keyTone=k0*rgbDiff*(.26f*lamp);
       float rimBack=study::translucency(N,E,backdir,.34f,2.65f,.28f);
       V sssBack=fSssTint*(rimBack*(.40f+.75f*fThin))+fBackWin*(.55f+.65f*fThin);
       V dBroad=study::specularGGX(N,E,keydir,fRoughBroad,V(.028f,.022f,.018f));
       V dTight=study::specularGGX(N,E,keydir,fRoughTight,V(.028f,.022f,.018f));
       V winSpec=study::specularGGX(N,E,unit(V(-.90f,.26f,.42f)),fRoughTight+.10f,V(.028f,.020f,.015f))*(.18f+.82f*window)*(.28f+.72f*pass);
       // Soft grazing peach-fuzz / epidermal Fresnel sheen (stronger on velvety palm).
       V fuzz=V(.28f,.21f,.17f)*powf(max(0.f,1.f-hero),3.8f)*fSheen*(.32f+.68f*env+.52f*reverse);
       lit+=keyTone+sssBack*.46f;
       lit+=V(.10f,.06f,.04f)*window*(.2f+.8f*fThin);
       spec=spec*.36f+dBroad*.32f+dTight*fSebumW+winSpec*(isPalm?.14f:.38f)+fuzz;
       // Subtle cool platform rim sheen on dorsum & knuckle ridges.
       if(isDorsum)spec+=V(.09f,.13f,.17f)*powf(max(0.f,1.f-hero),2.9f)*env*(.22f+.38f*fTension);
     }
     if(mat.k==GAZE){
       // Wet corneal dome catches crisp warm carriage & cool station reflections + lower tear meniscus glint.
       V corneaKey=study::specularGGX(N,E,unit(V(-.722f,.542f,.98f)),.054f,W*.040f);
       V corneaFill=study::specularGGX(N,E,unit(V(.55f,.42f,.85f)),.11f,V(.020f,.028f,.036f));
       float tearBand=S(.22f,.02f,v)*sat(.28f+womanSorrow*.95f);
       V tearGlint=V(.78f,.62f,.48f)*tearBand*powf(max(0.f,sat(dot(N,unit(E+V(-.6f,.35f,.75f))))),18.f)*.45f;
       spec=spec*.32f+corneaKey*1.20f+corneaFill*.54f+tearGlint;
       lit*=1.12f;
     }
   }
   if(isMan){
      // Warm ceiling tubes and cool platform bounce. Use the traveller's head
      // coordinates for the shadow under the mandible and his hairline.
      V local=p-sonOrigin;
      float a=dot(local,sonRight),d=dot(local,sonFront),alt=dot(local,sonUp);
      float neck=(1-S(.057f,.091f,abs(a)))*(1-S(.049f,.119f,abs(d)))*S(-.064f,-.114f,alt);
      V tube=unit(V(-.658f,.913f,-.638f)),platform=unit(V(.94f,.435f,.64f));
      float skin=mat.k==FINGERS||mat.k==FACE||mat.k==LIDS||mat.k==MOUTH;
      V warmEdge=V(1.0,.543,.244);
      float bounce=study::wrapDiffuse(N,platform,.52f),back=study::wrapDiffuse(N,tube,.22f);
      float under=1.f-.18f*S(2.43f,2.06f,p.y);
      lit=lit*V(.534,.585,.641)+V(.399,.442,.482)*bounce+V(.116,.070,.046)+warmEdge*(.83f*back);
      if(skin){
        lit+=V(.279,.069,.026)*study::translucency(N,E,tube,.251f,2.58f,.64f)+sssTint*.85f;
        spec=spec*.43f+study::specularGGX(N,E,platform,.491f,V(.023f,.019f,.018f))*.62f;
        spec+=warmEdge*powf(max(0.f,rim),2.4f)*(.31f*back+.016f);
        if(mat.k==FACE){
          float cheek=bell((x-38.f)/16.8f)*bell((y+19.1f)/11.4f);
          float jaw=bell((x-43.f)/14.f)*bell((y+48.f)/18.4f);
          float around=bell((x-29.f)/18.f)*bell((y-2.1f)/10.f);
          oc*=1.f-.169f*jaw-.146f*around;
          spec+=V(.027,.017,.011)*cheek*sat(dot(N,platform));
          spec+=V(.026,.017,.013)*bell(x/6.f)*bell((y+22.f)/20);
        }
        if(mat.k==MOUTH&&!isOral){
          spec+=study::specularGGX(N,E,platform,.29f,V(.030f,.024f,.022f))*.45f*lipSpec;
        }
        if(mat.k==FINGERS){
          if(isNail){
            // Match woman's dielectric keratin dual-lobe optics under son's platform/tube lighting.
            V nTight=study::specularGGX(N,E,platform,fRoughTight+.02f,W*.043f);
            V nBroad=study::specularGGX(N,E,platform,fRoughBroad+.02f,W*.043f);
            V nTube=study::specularGGX(N,E,tube,.17f,V(.043f,.032f,.022f));
            spec=spec*.25f+nTight*.86f+nBroad*.28f+nTube*.55f;
          }else{
            oc*=(1-.54f*neck)*under;lit*=.868f;
            float handHero=sat(dot(N,E));
            V dBroad=study::specularGGX(N,E,platform,fRoughBroad,V(.026f,.021f,.018f));
            V dTight=study::specularGGX(N,E,platform,fRoughTight,V(.026f,.021f,.018f));
            V fuzz=V(.24f,.19f,.16f)*powf(max(0.f,1.f-handHero),3.6f)*fSheen*(.3f+.7f*bounce);
            spec=spec*.36f+dBroad*.28f+dTight*(fSebumW*.85f)+fuzz;
            lit+=fSssTint*study::translucency(N,E,tube,.30f,2.6f,.35f)*(.22f+.42f*fThin);
          }
        }else lit+=V(.126,.096,.084)*(.33f+.61f*sat(dot(N,E)));
        V edge=unit(V(.21f,.638f,-.827f));
        float kicker=sat(dot(N,edge));
        spec+=V(.108f,.078f,.051f)*(sq(kicker)*(.163f+.66f*sq(rim)));
        lit+=V(.31f,.162f,.075f)*kicker;
        if(mat.k==FINGERS&&!isNail){
          // Fluorescent light on the forearm as it reaches the rail.
          float rimlight=S(1.268f,1.436f,p.x)*S(2.526f,2.303f,p.y);
          lit+=V(.123f,.201f,.264f)*rimlight*bounce;
          spec+=V(.036f,.039f,.041f)*rimlight*sq(sat(dot(N,unit(E+platform))));
        }
      }else if(mat.k==GAZE){
        V cKey=study::specularGGX(N,E,platform,.062f,W*.036f);
        V cBack=study::specularGGX(N,E,tube,.12f,V(.028f,.020f,.015f));
        spec=spec*.35f+cKey*1.1f+cBack*.45f;
        lit*=1.10f;
      }else if(mat.k==LOCKS){
        float scalp=S(-.066f,.021f,alt);
        float f=powf(max(0.f,sat(dot(N,unit(E+tube)))),6.2f);
        spec=spec*.37f+warmEdge*(scalp*(.105f*f+.151f*back*sq(rim)));
        spec+=V(.018,.017,.017)*powf(max(0.f,sat(dot(unit(E+platform),N))),13.4f)*scalp;
      }else if(mat.k==SHIRT){
        oc*=under*(1-.43f*neck);
        if(h.t<12.f){
          V start=p+.00191f*N;
          if(shadow(start,start+platform*.148f,.003f,false))oc*=.712f;
          if(shadow(start,start+unit(tube+N*.39f)*.089f,.003f,false))oc*=.801f;
        }
        lit+=V(.184,.192,.216)*sat(N.y);
        spec+=V(.023,.027,.03)*sq(sat(N.y))*(.38f+rim);
        spec+=V(.081,.114,.133)*sq(rim)*(.147f+back);
      }
   }
   if(mat.k==FINGERS)oc=max(oc,.44f);
   V skinOut=(lit*A+spec)*oc;
   if(!bounce&&!isMan)skinOut=applyGlassesLens(o,d,h.t,skinOut);
   return atmosphere(o,d,h.t,skinOut);
 }
