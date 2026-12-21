 if(mat.k==ENAMEL||mat.k==BRUSH){
  float x=abs(N.x),face=abs(dot(E,N));
  float v=sk.z+engineLen+.5f*coachLen;v-=roundf(v/coachLen)*coachLen;
  float g=abs(v),band=abs(p.y-3.20f),k=1-face;
  
  
  float streak=close?value(V(sk.z*128,sk.y*1.53f,11.57f)):.49f;
  float streak2=close?value(V(sk.z*334,sk.y*2.7f,5.19f)):.56f;
  float brushed=close?value(sk*V(94,818,5.2)):.6f;
  if(mat.k==ENAMEL){
    float patina=S(.72,.91,streak)*(.013+.24*S(.58,.885,streak2));
    float shadow=1.f-.68f*expf(-sq((p.z-1.94f)*1.94f)-sq((p.y-1.736f)*1.75f))*S(19.03f,21.38f,sec);
    float under=1-.18f*S(1.28,1.12,p.y);
    float ao=1-.348f*expf(-sq((p.y-2.47f)*2.067f)-sq((v-1.59f*roundf(v/1.59f))/.535f));
    ir=(ir*.43f+V(.476,.508,.49)*(.54f+.512f*sat(N.y+.301f)))*under*shadow*ao;
    ir*=.877+.124*S(1.37,3.07,p.y);
    glint*=.618;
    A*=.989f-.083f*streak-.207f*patina+.077f*streak2;
    if(close){
      float wash=S(.698,.945,streak)*S(.59,.913,streak2);
      A*=1.02-.325*wash;
      float drip=S(.796f,.997f,streak)*S(.411f,.917f,streak2);
      glint+=V(.031,.035,.031)*drip;
      A*=1.f-.125f*drip;
      A+=V(.015,.016,.011)*S(.758,.997,value(sk*V(154,1.149,3.21)));
    }
    
    if(x>.83){
     float q=p.z+(3.774f-p.y)*d.z/abs(d.x);
     q-=startLit-2.f;q-=canopy*roundf(q/canopy);
     float bump=(streak-.45f)*.06f+(streak2-.5f)*.016f;
     float lane=abs(p.z-1.46f+canopy*roundf((1.46f-p.z)/canopy));
     float cone=expf(-sq((p.y-3.071f+bump)*9.54f)-sq((q+bump)*3.38f));
     glint+=V(.261,.334,.311)*cone*(.57f+brushed*.59f);
     glint+=V(.099,.083,.067)*expf(-sq((p.y-3.42f+bump)*15.f)-sq((lane+.033f)*2.38f));
     glint+=V(.014f,.009f,.006f)*expf(-sq((p.y-2.421f)*3.1f)-sq(lane*.613f));
     glint+=V(.023f,.031f,.035f)*sq(k)*sat(.562f+(p.y-2.1f)*.851f)*(.74f+.45f*streak);
     glint+=V(.079,.004,.002)*S(.877,.492,g)*S(.332,.153,band);
    }
  }else{
   ir=ir*.538f+V(.448f,.476f,.49f)*(.519f+.667f*sat(.387f+N.y));
   A*=.799f+.252f*brushed;
   glint+=V(.158,.162,.134)*sq(k)*(.629f+.739f*brushed);
   glint+=V(.083,.055,.038)*sq(sat(N.y));
  }
 }
 if(car&&mat.k==DECAL&&mat.tex>=31)ir=ir*.594+V(.168,.172,.177);
