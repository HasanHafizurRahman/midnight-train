 if((mat.k==SARI||mat.k==WRAP)&&h.s==&live){
   float u=w*a.u+h.u*b1.u+h.v*c.u,v=w*a.v+h.u*b1.v+h.v*c.v;
   float specular=0;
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
    float grain=.847f+.223f*value(V(u*732,v*453,19));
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
   glint+=V(.88f,.61f,.21f)*specular*study::specularGGX(N,E,unit(V(-.882,.48,.646)),.472f,W*.078f);
   glint+=V(.013,.007,.009)*edge*(.43f+.57f*fold);
   glint+=V(.065,.032,.017)*specular*sq(edge)*(.81f+.19f*fold);
   if(p.y<1.57)ir*=.581f+.403f*S(.79,1.54,p.y);
   if(mat.k==WRAP)ir*=.578f+.506f*fold;
 }
