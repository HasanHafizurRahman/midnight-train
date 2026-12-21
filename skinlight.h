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
   if(mat.k==FACE){
     float fwd=S(72,49,x);
     float beard=0.f;
     float pores=value(V(u*.91f,v*.901f,37.184f));
     float tonal=noise(V(.114f*u,.131f*v,19.68f));
     float side=bell((x-58.f)/12.76f);
     float socket=bell((x-31.f)/21.2f)*bell((y-3.f)/11.48f);
     float apple=bell((x-38.f)/17.96f)*bell((y+23.4f)/13.85f);
     float nose=bell(x/8)*bell((y+20)/16);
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
     oc=(1-.314f*socket-.189f*orbital-.194f*naso-.316f*nasaldark-.237f*underlip-.138f*phil-.209f*corner-.137f*browline);
     oc*=1-(isMan?.216f:.469f)*above-.211f*side-.378f*lowerjaw;
     A=A*V(1.f+.111f*apple+.066f*nose,1-.087f*apple-.066f*nose,1-.095f*nose+.082f*orbital);
     A*=.881f+.158f*tonal+.079f*pores;
     float warmSkin=.062f*apple+.038f*nose+.037f*orbital;
     A=A*V(1.00f+warmSkin,1.019f-.206f*warmSkin,1.045f-.37f*warmSkin);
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
        float forehead=bell((y-34-.0018f*x*x+1.73f*cosf(x*.157f))/1.39f)+.56f*bell((y-42+.048f*x)/1.09f);
        float crows=bell((x-49.6f)/8.63f)*(bell((y+4.18f+.367f*(x-45))/1.33f)+.71f*bell((y+.95f-.133f*(x-45))/1.141f));
        float cheeks=bell((y+13.9f+.016f*sq(x-32.f))/2.93f)*bell((x-35)/17.f);
        oc*=1-.19f*forehead*bell(x/35)-.238f*crows-.142f*orbital-.18f*cheeks-.266f*naso-.121f*lowerjaw;
        A=mix(A,W*(.276f*A.x+.623f*A.y+.101f*A.z),.096f+.018f*pores);
        // Mottling follows the skin in head space. Soft highlights on the brow and cheeks.
        float pigment=value(V(u*.501f,v*.439f,2.74f));
        float wrinkle=bell((x-46.7f)/8.74f)*bell((y+7.f)/4.14f);
        oc*=1.f-.163f*S(.691f,.932f,pigment)*(apple+.31f*jaw)-.106f*wrinkle;
        gloss*=.781f+.269f*apple+.371f*nose;
        A+=V(.016f,.007f,.004f)*(socket+apple*.69f+orbital*.41f);

     }
     gloss*=.92f+.85f*nose+.37f*glabella+.74f*apple;
   }else if(mat.k==MOUTH){oc=.847;gloss*=1.171;}
   else if(mat.k==LOCKS){hairWeight=1;oc=.82f;}
   else if(mat.k==LIDS){oc=.693f;gloss*=.233f;}
   else if(mat.k==GAZE){oc=.84f;gloss*=.586f;}
   else if(mat.k==FINGERS){
     oc=(.851f+.103f*N.y)*(.963f+.084f*value(p*211));
     gloss*=.314f;
     A=A*V(1.041f,.987f,.981f);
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
      float c=powf(sat(dot(N,unit(E+backdir))),8.2f);
      spec*=.485f;
      spec+=V(.072,.049,.029)*c*(.291f+.62f*value(p*452.1f));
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
     V small=study::specularGGX(N,E,keydir,.534f,V(.023,.017,.013));
     V bounceFill=V(.172,.266,.34)*study::wrapDiffuse(N,cooldir,.36f);
     lit=lit*V(.791,.833,.896)+V(.315,.238,.163)*shot+bounceFill;
     lit+=V(.29,.081,.047)*back;
     spec=spec*.624f+small*.414f;
     if(mat.k==FACE||mat.k==LIDS||mat.k==MOUTH){
       float sheen=expf(-sq((x-33.f)/19.7f)-sq((y+14.f)/18.3f));
       spec+=V(.37,.153,.076)*(sq(1.f-hero)*sat(dot(N,backdir)))+small*.34f*sheen;
       lit+=V(.173,.115,.101)*(.2f+.86f*window)*(.23f+.65f*hero);
     }
     if(mat.k==GAZE){
       spec+=study::specularGGX(N,E,unit(V(-.722,.542,.98)),.292f,W*.029f)*.56f;
       lit*=1.114f;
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
        lit+=V(.279,.069,.026)*study::translucency(N,E,tube,.251f,2.58f,.64f);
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
        if(mat.k==FINGERS){
          oc*=(1-.54f*neck)*under;lit*=.868f;
          A*=.92f+.134f*noise(V(p.x,p.y,p.z-carZ)*139.f);
          spec*=.48f;
        }else lit+=V(.126,.096,.084)*(.33f+.61f*sat(dot(N,E)));
        V edge=unit(V(.21f,.638f,-.827f));
        float kicker=sat(dot(N,edge));
        spec+=V(.108f,.078f,.051f)*(sq(kicker)*(.163f+.66f*sq(rim)));
        lit+=V(.31f,.162f,.075f)*kicker;
        if(mat.k==FINGERS){
          // Fluorescent light on the forearm as it reaches the rail.
          float rimlight=S(1.268f,1.436f,p.x)*S(2.526f,2.303f,p.y);
          lit+=V(.123f,.201f,.264f)*rimlight*bounce;
          spec+=V(.036f,.039f,.041f)*rimlight*sq(sat(dot(N,unit(E+platform))));
        }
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
