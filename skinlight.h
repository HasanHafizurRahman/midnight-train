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
   float gloss=powf(sat(dot(unit(E+keydir),N)),43.872f);
   V k0=isMan?V(1.283,1.031,.886):mix(V(.976,.998,1.019),V(1.279,1.024,.871),pass);
   float lamp=1;
   if(!isMan){
     float z=abs(p.z-startLit-canopy*roundf((p.z-startLit)/canopy));
     lamp=(.683+.364f*expf(-.363f*z*z))*(.943f+.077f*window);
   }
   float lipSpec=0.f,nailSpec=0.f,eyeSpec=0.f;
   bool isOral=false,isNail=(mat.k==FINGERS&&mat.tex==-10);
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
     oc=(1-.27f*socket-.165f*orbital-.17f*naso-.29f*nasaldark-.215f*underlip-.125f*phil-.19f*corner-.12f*browline);
     oc*=1-(isMan?.20f:.255f)*above-.18f*side-(isMan?.32f:.225f)*lowerjaw;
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
       beard=sat(k*(.693f+.34f*pores+.16f*(tonal-.5f)));
       A=mix(A,rgb(0x221b18),beard);
       oc*=1.f-.076f*socket-.127f*naso-.094f*orbital-.11f*nasaldark;
       oc*=1.f-.124f*bell((y-44.f)/24.7f)*S(12,53,x);
       hairWeight=beard;
     }
     if(!isMan){
        float breakF=.68f+.32f*noise(V(u*.18f,v*.22f,11.4f));
        float forehead=(bell((y-34-.0018f*x*x+1.73f*cosf(x*.157f))/1.48f)+.50f*bell((y-42+.048f*x)/1.18f))*breakF;
        float crows=bell((x-49.6f)/8.63f)*(bell((y+4.18f+.367f*(x-45))/1.38f)+.66f*bell((y+.95f-.133f*(x-45))/1.18f))*breakF;
        float cheeks=bell((y+13.2f+.014f*sq(x-32.f))/3.2f)*bell((x-34.f)/16.f);
        float underEye2=bell((y+18.4f+.012f*sq(x-32.f))/2.8f)*bell((x-33.f)/14.f);
        oc*=1-.135f*forehead*bell(x/35)-.155f*crows-.13f*orbital-.115f*cheeks-.075f*underEye2-.185f*naso-.085f*lowerjaw;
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
     if(isNail){
       // Curved glossy fingernail plate: pale lunula, rosy translucent bed, ivory free edge.
       float arc=sinf(pi*clamp(u,0.f,1.f));
       float lunula=S(.28f*arc+.04f,.12f*arc,v);
       float freeEdge=S(.79f,.89f,v);
       float edgeAO=1.f-.28f*max(S(.18f,0.f,u),S(.82f,1.f,u))-.22f*S(.16f,0.f,v);
       V nailBed=mix(A,rgb(0xdc9b88),.48f);
       V nailCol=mix(nailBed,rgb(0xf0d6c4),lunula*.52f);
       nailCol=mix(nailCol,rgb(0xe8d5be),freeEdge*.58f);
       A=nailCol;
       oc=edgeAO;
       gloss*=.9f;
       nailSpec=1.0f;
     }else{
       float nGrain=value(p*211.f);
       float vein=S(.55f,.88f,value(p*43.f+V(3.f,7.f,11.f)));
       oc=(.86f+.10f*N.y)*(.95f+.08f*nGrain);
       gloss*=.36f;
       A=A*V(1.045f+.03f*vein,.985f,.975f-.02f*vein);
       sssTint=V(.24f,.06f,.025f)*bell(dot(N,keydir)*2.0f)*.32f;
     }
   }
   if(!bounce&&h.t<14.f&&mat.k!=LOCKS&&mat.k!=SHIRT){
     V start=p+.00126f*N;
     if(shadow(start,start+keydir*.113f,.003f,false))lam*=.576f;
     if(shadow(start,start+unit(cooldir+N*.43f)*.066f,.003f,false))oc*=.804f;
     if(shadow(start,start+unit(backdir+N*.45f)*.12f,.003f,false))reverse*=.34f;
   }
   V fill=V(.21,.213,.227)*(.76f+.24f*N.y)+V(.146,.198,.243)*env;
   V lit=(k0*(lam*.647f+wrap*.197f)+fill+V(1,.564,.287)*reverse*.553f)*lamp;
   V spec=V(.053,.039,.027)*gloss*(1-.71f*hairWeight);
   spec+=V(.067,.054,.046)*powf(rim,3.48f)*(.074f+.676f*reverse+.411f*env);
   if(mat.k==LOCKS){
      // Soft anisotropic-style hair glint catching warm carriage & cool station light.
      float c=powf(sat(dot(N,unit(E+backdir))),8.8f);
      float c2=powf(sat(dot(N,unit(E+keydir))),14.f);
      float sheenMask=.32f+.68f*value(p*452.1f);
      spec*=.46f;
      spec+=V(.082,.054,.032)*c*sheenMask+V(.036,.028,.024)*c2*sheenMask;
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
        if(mat.k==FACE)spec+=V(.018,.0068,.0048)*powf(rim,2.73f)*sat(N.y+.57f);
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
       V nailGlint=study::specularGGX(N,E,keydir,.16f,W*.042f);
       V nailRim=study::specularGGX(N,E,cooldir,.22f,W*.036f);
       spec=spec*.45f+nailGlint*.95f+nailRim*.38f;
     }
     if(mat.k==GAZE){
       // Wet corneal dome catches crisp warm carriage & cool station reflections.
       V corneaKey=study::specularGGX(N,E,unit(V(-.722f,.542f,.98f)),.058f,W*.038f);
       V corneaFill=study::specularGGX(N,E,unit(V(.55f,.42f,.85f)),.12f,V(.020f,.028f,.036f));
       spec=spec*.35f+corneaKey*1.15f+corneaFill*.52f;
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
        spec+=warmEdge*powf(rim,2.4f)*(.31f*back+.016f);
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
            spec+=study::specularGGX(N,E,platform,.18f,W*.038f)*.85f;
          }else{
            oc*=(1-.54f*neck)*under;lit*=.868f;
            A*=.92f+.134f*noise(V(p.x,p.y,p.z-carZ)*139.f);
            spec*=.48f;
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
        float f=powf(sat(dot(N,unit(E+tube))),6.2f);
        spec=spec*.37f+warmEdge*(scalp*(.105f*f+.151f*back*sq(rim)));
        spec+=V(.018,.017,.017)*powf(sat(dot(unit(E+platform),N)),13.4f)*scalp;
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
   return atmosphere(o,d,h.t,(lit*A+spec)*oc);
 }
