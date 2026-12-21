"""The platform brass bell, then the pressure and return of a distant locomotive horn."""
from studio import *
bell=new();brass=new()
# Tune the beating partial pairs independently. Each pair decays at a slightly different rate.
def strike_bell(start,a,p,h):
 t=frag(6.331);z=np.zeros_like(t)
 for f,g,d,w in [(353,.43,1.299,1.086),(693,.701,1.137,2.437),(868,.273,.838,2.938),(1121,.206,.814,3.81),(1416,.92,.71,4.16),(1867,.279,.552,4.629),(2353,.483,.38,7.221),(2799,.186,.283,4.381),(3502,.275,.181,11.819),(4617,.122,.111,15.067),(5395,.061,.081,9.45),(7064,.073,.052,17.171)]:
  for side in [1,-1]:
   ff=f+side*w/2
   fall=d*(1+side*.077)
   phi=tau*ff*t+.168*si(t*11.7+side*.392)+r(-.1,1.3)
   z+=si(phi)*g*r(.86,1.13)*np.exp(-t/fall)*((1-h)+h*f/1661)
 z+=noise(t,330,5883)*np.exp(-t*271)*1.48+noise(t,137,950)*np.exp(-t*56)*.617
 z*=sm(t,0,.0018)
 z*=win(t,-.103,0,5.89,6.323)
 # Early stone reflections and shadowed direct image
 near(bell,start,z*a,p)
 near(bell,start+.0215,z*a*.24,p*.28)
 near(bell,start+.0487,shape(z,0,4550)*a*.182,-.72*p)
 near(bell,start+.13,shape(z,0,2938)*a*.119,-p)
for q in [(1.169,.0184,-.384,.079),(2.033,.0069,-.338,.057)]:
 strike_bell(*q)
bell=hall(echo(bell,[.131,.182,.251,.404,.539],[-.723,.692,-.505,.478,-.287],[.248,.22,.124,.11,.09],.74),2.21,.513,4627)
save('ghonta',bell)
def horn(time,duration,level,p,velocity,limit,warmth):
 t=frag(duration+.349)
 e=win(t,0,.113,duration*.934,duration+.192)
 air=wob(t,18.45)
 signal=np.zeros_like(t)
 # pressure bends upward on onset. The diaphragms break off at slightly different times.
 for i,(f,m,a) in enumerate([(293.17,.91,.003),(347.96,1.0,.041),(442.24,.583,.018)]):
  start=a*r(.794,1.061)
  at=win(t,start,start+r(.099,.177),duration-start*.966,duration+.081+start*1.273)
  cents=-.85*(1-sm(t,.005,.153))-.731*sm(t,duration-.155,duration+.141)-.151*sm(t,.37*duration,duration)+.044*si(30*t+i*2.37)+.041*wob(t,18)+.041*air+.021*wob(t,55)
  fr=f*(2**(cents/12))*343/(343-velocity)
  phase=osc(fr)
  q=0.
  for k,dbs in enumerate([.997,.829,.951,.721,.534,.629,.323,.312,.155,.33,.166,.187,.16,.082,.046,.032],1):
   q+=dbs*si(k*phase+r(-1.3,.9)+.046*k*si(t*15.63+i))*at**(.59+k*.094)*(1+.124*wob(t,29))*(warmth**(k-1))
  q+=noise(t,f*.7,f*1.51)*.187*at+noise(t,802,3183)*.185*at**2
  signal+=m*np.tanh(.714*q)*(.91+.064*air+.084*wob(t,11))
 signal+=noise(t,254,1083)*.114*e
 signal+=noise(t,751,3913)*win(t,duration-.03,duration+.068,duration+.081,duration+.348)*.069
 signal=shape(signal,138,limit,3)
 near(brass,time,level*signal,p)
 # Delayed low reflections reach the opposite bank before falling away.
 for dt,pan,damping in [(1.272,-.627,.068),(1.582,.414,.051),(.051,.629,.342),(.0781,-.843,.298),(.167,.273,.187),(.2328,-.73,.242),(.381,.81,.16),(.579,-.649,.118),(.79,.551,.083),(1.008,-.139,.067)]:
  near(brass,time+dt,shape(signal,0,limit/(1+dt*4))*level*damping,pan)
# Air horn call at the far end of the consist. A lower, more distant answer
# comes back across the rails as the last two lamps lose their shape.
horn(3.67,1.967,.01413,.276,-.91,1874,.913)
horn(22.305,2.425,.00916,.197,-5.48,1173,.857)
horn(30.289,1.574,.00325,-.346,-7.05,759,.746)
brass=hall(brass,4.531,.862,1962,.096)*sm(T,35.32,33.07)[:,None]
save('horn',brass)
