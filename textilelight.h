 if((mat.k==SARI||mat.k==WRAP)&&h.s==&live){
   float u=w*a.u+h.u*b1.u+h.v*c.u,v=w*a.v+h.u*b1.v+h.v*c.v;
   float specular=0;
   float woolSheen=0;
   float edge=1.f-sat(abs(dot(N,d))),fold=sat(.52f+N.y);
   if(mat.k==SARI){
    auto dye=brocade(u,v,-mat.tex);
    A=dye.albedo*mat.col;
    specular=dye.gilt;
    if(!bounce&&h.t<14&&mat.tex!=-3){
      V start=p+N*.0017;
      if(shadow(start,start+unit(V(-.616,.741,.32)+N*.56)*.117f,.003f,false))A*=.794f;
      if(shadow(start,start+unit(N*.59+Y*.8f)*.07f,.003f,false))A*=.866f;
    }
   }else {
    // Twill warp/weft yarn weave + anti-aliased woven borders for headscarf and wool shawl.
    float uf=mat.tex==-2?u*640.f:u*520.f,vf=mat.tex==-2?v*420.f:v*390.f;
    float twill=.5f+.5f*sinf((uf+vf)*1.57f);
    float slub=value(V(uf*.18f,vf*.09f,13.f));
    float cross=value(V(uf*.08f,vf*.22f,29.f));
    float grain=.855f+.14f*value(V(u*732,v*453,19))+.075f*(twill-.5f)+.06f*(slub*cross-.25f);
    if(mat.tex==-2){
      // Smooth per-pixel woven winter shawl stripes & diamond selvedge (replaces blocky vertex stripes).
      float motif=fract(u*46.f);
      float dm=fabsf(motif-.5f);
      float bandTop=S(.802f,.812f,v)*(1.f-S(.842f,.852f,v));
      float bandBot=S(.930f,.940f,v);
      float goldBand=max(bandTop,bandBot);
      float stripeZone=S(.850f,.859f,v)*(1.f-S(.925f,.934f,v));
      float warpBeat=.5f+.5f*cosf(u*91.f*tau);
      float thinRule=expf(-sq((v-.768f)/.005f))+expf(-sq((v-.884f)/.005f));
      V bodyCol=mix(rgb(0x61192d),rgb(0x732135),.35f+.35f*slub+.25f*twill);
      V darkStripe=rgb(0x4b1227),crimsonStripe=rgb(0x963233);
      V borderZoneCol=mix(darkStripe,crimsonStripe,S(.35f,.72f,warpBeat));
      float diamond=S(.19f,.11f,fabsf(dm-.22f)+fabsf(v-.892f)*4.2f);
      borderZoneCol=mix(borderZoneCol,rgb(0xc18a5c),.52f*diamond);
      V goldCol=rgb(0xb67e56)*(.68f+.30f*S(.25f,.75f,warpBeat)+.16f*S(.2f,.05f,fabsf(dm-.12f)));
      A=mix(bodyCol,borderZoneCol,stripeZone);
      A=mix(A,goldCol,goldBand);
      A=mix(A,rgb(0x9f4936),sat(thinRule)*.72f);
      // Soft wool fiber fuzz catches grazing night light.
      woolSheen=.82f;
      if(!bounce&&h.t<14.f){
        V start=p+N*.0017f;
        if(shadow(start,start+unit(V(-.62,.74,.32)+N*.55)*.11f,.003f,false))A*=.81f;
      }
    }else if(mat.tex==-1){
      // Soft woven cotton-wool headscarf with fine micro-slub variation & subtle sheen.
      float fine=.94f+.08f*sinf(u*920.f+slub*2.f)*cosf(v*780.f);
      grain*=fine;
      woolSheen=.65f;
      if(!bounce&&h.t<14.f){
        V start=p+N*.0016f;
        if(shadow(start,start+unit(V(-.62,.74,.32)+N*.55)*.10f,.003f,false))A*=.82f;
      }
    }else{
      woolSheen=.48f;
    }
    A*=grain;
   }
   V drape=sunlight*(.359f+.809f*sat(dot(N,unit(V(-1,.73,.684)))));
   V key=V(.534,.506,.481)*(.703f+.297f*sat(N.y));
   ir=ir*.249f+key*.752f+drape*.674f;
   float pass=1.f-S(20.38f,22.56f,playhead);
   float stripe=windowSpill(p);
   float carLight=sat(dot(N,unit(V(-1.f, .316f, .571f))));
   ir=ir*mix(V(.573,.702,.864),V(.85,.823,.788),pass);
   ir+=V(.657,.313,.081)*stripe*(.231f+.97f*carLight);
   ir+=V(.042,.082,.118)*(1-pass)*(.211f+.86f*edge);
   float graz=powf(edge,3.41f);
   ir=ir*V(.804,.861,.955)+V(.135,.151,.184)*study::wrapDiffuse(N,unit(V(-.72,.684,-.8)),.492f);
   glint*=.113f;
   glint+=V(.097,.059,.041)*graz*(.233f+.48f*fold);
   if(woolSheen>0){
     float velvet=powf(edge,2.35f)*(.22f+.78f*fold);
     glint+=(A*1.35f+V(.042,.034,.032))*velvet*(.24f*woolSheen);
   }else{
     // Subtle silk grazing iridescence on the Jamdani sari.
     float silkRim=powf(edge,2.6f)*(.28f+.72f*fold);
     glint+=mix(A,V(.32,.26,.19),.35f)*silkRim*.22f;
   }
   glint+=V(.88f,.61f,.21f)*specular*study::specularGGX(N,E,unit(V(-.882,.48,.646)),.42f,W*.088f);
   glint+=V(.013,.007,.009)*edge*(.43f+.57f*fold);
   glint+=V(.065,.032,.017)*specular*sq(edge)*(.81f+.19f*fold);
   if(p.y<1.57)ir*=.581f+.403f*S(.79,1.54,p.y);
   if(mat.k==WRAP)ir*=.598f+.486f*fold;
 }
