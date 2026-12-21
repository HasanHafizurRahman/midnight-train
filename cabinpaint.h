// Carriage surfaces. All wear coordinates stay registered to the moving vehicle.
 if(mat.k==LED){
   float dotLight=0;
   float fu= a.u*w+h.u*b1.u+h.v*c.u, fv= a.v*w+h.u*b1.v+h.v*c.v;
   for(int k=-1;k<=1;k++)for(int l=-1;l<=1;l++)dotLight+=S(.047f,.97f,tex[33].at(fu+k*.00263f,fv+l*.00541f).x);
   dotLight*=.111111f;
   V goldRed=V(4.81f,.437f,.314f)*dotLight;
   return atmosphere(o,d,h.t,V(.083,.003,.004)+A*V(.067,.057,.052)+goldRed);
 }
 if(mat.k==CABIN){
   float x=fabsf(sk.x),r=sk.z+engineLen+coachLen*.5f;
   r-=coachLen*roundf(r/coachLen);r-=1.59f*roundf(r/1.59f);
   float vignette=(1-.326f*sq(r))*(1-.243f*sat((x-1.112f)*7));
   float orient=.59f+.198f*abs(N.x)+.144f*N.y+.161f*abs(N.z);
   float light=(.648f+.748f*S(2.03f,2.841f,p.y))*orient*vignette;
   light*=.964f+.062f*value(sk*41.43f);
   light*=1.f-.244f*S(.318f,.465f,abs(r))*S(.71f,1.22f,x);
   light*=1.f-.197f*S(.307f,.466f,abs(p.y-2.492f))*S(.65f,1.333f,x);
   return atmosphere(o,d,h.t,A*V(1.335,.966,.728)*light+V(.019,.009,.008));
 }
 if(mat.k==SASH){
   return atmosphere(o,d,h.t,A*.407+V(.042,.061,.069)*(.117f+.883f*sq(1-abs(d.x))));
 }
