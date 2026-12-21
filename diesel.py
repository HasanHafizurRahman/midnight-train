"""Diesel engine, coach joints, pressure valves and wheel friction, locked to the camera cuts."""
from studio import *
rail=new(); idle=new()
# Physical railway coordinates, metres and seconds. Hero is the centre
# of the penultimate coach. Same continuously accelerating path as views.h.
u=T-7
zhero=1.33+.404*u+.015*u*u+.229*np.maximum(T-12.6,0.)**2-.159*np.maximum(T-21.6,0.)**2
v=.404+.03*u+.458*np.maximum(T-12.6,0.)-.318*np.maximum(T-21.6,0.)
z=zhero+15.75+18.37*5.5
camz=line(T,0,-18.3,6.796,-18.3,7.217,6.341,12.811,7.6,13.22,4.77,18.82,18.18,19.176,-6.6,24.991,-7.82,25.49,7.38,28.328,7.358,28.687,-5.319,33.663,-5.779,34.181,-18.3)
camx=line(T,0,3.012,6.75,3.012,7.181,4.31,12.819,5.03,13.18,1.681,18.819,1.662,19.16,1.845,25,.84,25.43,-1.71,28.277,-1.03,28.61,4.68,33.71,4.101,34.18,3.01)
moving=win(T,12.855,13.172,18.878,19.136)
camz+=moving*(zhero+.126-camz)
rel=z-camz-6.233
dist=np.hypot(rel,camx)
dop=1-np.tanh(rel*.139)*v/343
pre=(97.3/(7.166+dist))**.773
gain=pre*line(T,0,.098,3.28,.112,6.94,.124,8.3,.127,11.617,.133,14.421,.162,18.814,.128,19.579,.107,21.696,.071,25,.054,27,.029,32,.0074,36,0)
pos=line(T,0,.491,6.739,.451,7.218,-.507,12.796,-.472,13.219,-.372,18.763,-.358,19.225,.412,21.71,.373,24,.17,26,.26,29,-.378,35,.128)
rpm=line(T,0,534,2.12,541,4.94,551,8.111,595,11.182,636,13.131,723,17.73,762,20.3,803,23,815,33,699)*dop
phase=osc(rpm/60*(1+.0041*wob(T,7.4)+.00174*wob(T,27.61)))
vib=np.zeros(N)
for k,level in [(.5,.1),(1,.176),(1.5,.122),(2,.148),(3,.246),(4,.428),(5,.39),(6,.924),(7,.337),(8,.227),(9,.302),(10,.148),(11,.1),(12,.618),(13,.153),(15,.171),(16,.082),(18,.44),(20,.134),(22,.107),(24,.26),(30,.171),(36,.136),(54,.077),(66,.044)]:
 vib+=si(phase*k+.151*si(phase*.5+k*.366)+.219*wob(T,6.2)+r(0,tau))*level
vib=np.tanh(vib*1.16)*(.844+.118*si(phase*4)+.063*wob(T,4.4))
puff=np.maximum(0,si(phase*6+.159*si(.5*phase)))**2
case=noise(T,69,252)*.362+noise(T,361,1197)*.202+noise(T,42,156)*.557+noise(T,771,2309)*.088
whine=osc((.67+rpm/1478)*(385+v*34.78)+wob(T,1.92)*1.463)
put(idle,0,(vib*.109+case*(.591+.956*puff)*.042)*gain,pos)
put(idle,0,(si(whine)+.338*si(whine*2.377))*gain*.00369,pos*.438)
print('motor',rms(idle),flush=True)
# Energy follows the closest coach. The tail and horn recede at different rates.
clatter=line(T,0,.172,4.81,.187,6.76,.228,7.28,.269,11.44,.327,12.81,.42,13.21,.39,15.85,.486,18.796,.642,19.316,.733,20.846,.772,21.433,.671,22.691,.395,24,.176,25.239,.124,27,.076,30,.032,34.72,0)
for j in range(2):
 y=noise(T,44,160)*.0211+noise(T,216,749)*.0118+noise(T,723,1677)*.0054+noise(T,1607,4302)*.0042
 y*=clatter*(.917+.092*wob(T,3.916)+.192*si(osc(v*1.429)+j))
 rail[:,j]+=y
axles=[2.871+i*1.379 for i in range(-1,2)]+[12.433+i*1.379 for i in range(-1,2)]
for j in range(7):
 axles.extend([15.75+9.185+18.37*j+k*6.11+u*.984 for k in [-1,1] for u in [-1,1]])
def clang(a,level,pan):
 if a<0 or a>=67:return
 t=frag(.438);h=r(.922,1.079)
 impact=modal(t,[(74*h,.794,.063),(147*h,.634,.081),(391*h,.398,.063),(764,.304,.046),(1048,.188,.067),(1746.6,.21,.031),(2952,.163,.022)],.00136)
 impact+=noise(t,102,1432)*np.exp(-51.9*t)*.84+noise(t,775,6472)*np.exp(-121*t)*.411
 put(rail,a,impact*level,pan)
# Solve axle crossings in the starting and final rolling shots.
for joint in np.arange(-66.,81.,9.05):
 for axle in axles:
  k=joint+axle
  if k<z[0] or k>z[int(33*S)-1]:continue
  a=np.interp(k,z[::48],T[::48])
  j=int(a*S)
  dx=(joint-camz[j]);dist=np.hypot(camx[j],dx)
  g=clatter[j]*(1+(dist/8.52)**2)**-.914
  if g<.015:continue
  a+=dist/343
  p=pos[j]+.176*np.tanh(dx*.119)
  clang(a,g*r(.051,.091),p)
  clang(a+r(.019,.033),g*r(.017,.042),p+.056)
# Wide-band air moving past the camera. The slipstreams begin before each nose is in shot.
for a,d,p,l in [(-1.53,7.36,.551,.00103),(12.315,6.571,-.585,.0066),(18.26,5.948,.672,.0111),(21.252,4.213,-.37,.0047)]:
 t=frag(d);w=win(t,0,d*.415,d*.592,d)
 near(rail,a,(noise(t,106,377)+noise(t,633,1574)*.379)*w*(.93+.152*wob(t,6))*l,p)
def escape(a,d,p,g):
 t=frag(d)
 e=win(t,0,.024*d,.189*d,d)**1.342
 s=noise(t,521,1501)*.437+noise(t,983,4941)*.674+noise(t,3174,10356)*.219
 near(rail,a,g*s*e*(1+.117*wob(t,13.6)),p)
for args in [(1.832,1.27,.574,.00294),(7.246,1.03,-.532,.00413),(11.93,1.002,-.44,.0053),(20.812,1.667,.501,.0093)]:
 escape(*args)
for a,g,p in [(.267,.0102,.514),(.625,.0067,.48),(3.624,.0091,.324),(3.863,.0063,.237),(7.594,.014,-.409),(7.831,.011,-.26),(12.311,.021,-.336),(12.49,.015,-.41)]:
 clang(a,g,p)
# Wheel flange resonances.
for a,d,f,g,p in [(.172,2.935,442,.00117,.43),(7.102,2.316,617,.00198,-.231),(11.611,3.731,1141,.0022,-.426),(19.112,3.369,693,.00236,.314)]:
 t=frag(d);q=osc(f*(1+.011*wob(t,4)+.0026*si(t*39)+.028*si(1.76*t)+.003*wob(t,31)))
 h=np.clip(.629+.472*wob(t,3.87),.18,1.3)*np.sin(pi*t/d)**1.186
 x=si(q)+si(q*1.975)*.41+si(q*3.123)*.255+noise(t,1297,3011)*.447
 put(rail,a,x*h*g,p)
# A change in acoustic perspective as we cut inside the open window.
# The short gaps in the inner rail make a second, softer cadence.
# Trace the same two-axle bogies over joints staggered by 4.73 metres.
for joint in np.arange(-59.12,68.,9.05):
 for axle in axles[-12:]:
  k=joint+axle
  if k<z[0] or k>z[round(30*S)]:continue
  a=np.interp(k,z[::48],T[::48])
  i=round(a*S)
  d=np.hypot(joint-camz[i],camx[i])
  hit=clatter[i]*(1+(d/7.993)**2)**-.913
  if hit<.028:continue
  t=frag(.476)
  pitch=r(.948,1.039)
  y=modal(t,[(99*pitch,.934,.107),(166*pitch,.635,.077),(298*pitch,.476,.092),(566*pitch,.336,.121),(1101,.168,.057),(2343,.138,.021)],.0012)
  y+=noise(t,217,2328)*onset(t,.0022)*np.exp(-t*69)*.873
  near(rail,a+d/343,y*hit*.064,pos[i]*.896)
# Underframe chatter driven by periodic deviations in wheel roundness.
cycle=osc(v*tau**-1/.414)
chatter=(.354+.646*(.5+.5*si(cycle*4))**3)*(.622+.378*si(cycle*12+.2*si(cycle*3)))
yy=noise(T,174,269)*.008+noise(T,437,516)*.009+noise(T,1001,1288)*.007
put(rail,0,chatter*clatter*yy,pos)
z=rail+shape(idle,33,1470,2)
z+=(shape(z,0,1046)*.814-z)*sm(T,22.211,27.95)[:,None]
z+=(shape(z,51,1845)*.823-z)*moving[:,None]
put(z,0,(noise(T,69,318)+.35*noise(T,617,1652))*.00298*moving,-.51)
z=echo(z,[.026,.074,.116,.245,.412],[-.813,.796,-.374,.613,-.19],[.296,.227,.16,.101,.0868],.68)
# Last two bogies carried back by the rail. The far end of the platform
# attenuates the higher partials first. The last seconds have only the wind.
for a,f,g in [(30.286,1,.0033),(30.489,.987,.0021),(31.358,.94,.0017),(31.542,.939,.00104)]:
 t=frag(.542)
 cl=modal(t,[(121*f,.79,.102),(182*f,.71,.069),(471*f,.51,.047),(779*f,.38,.021)],.0034)
 cl+=noise(t,94,773)*onset(t,.0017)*np.exp(-t*23)*.296
 near(z,a,cl*g,.318)
save('wheels',hall(z,1.86,.288,3376)*sm(T,35.94,33.668)[:,None])

