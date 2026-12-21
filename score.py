"""After the Train. Soft-pedal felt piano, dampers and a dark room."""
from studio import *
from functools import lru_cache
keys,strings,wood=new(),new(),new()
def peak(x,width):return np.exp(-(x/width)**2)
@lru_cache(maxsize=64)
def note(k):
 # The second string picks up sympathetically. Stiffer, shorter strings have greater inharmonicity.
 f=hz(k)*2**(.00009*(k-58));l=8.94-.079*(k-40)
 t=frag(l)
 q=np.zeros_like(t)
 B=.00019+.0000087*(k-53)+max(0,k-64)*.000011
 tone=1.11-.025*(k-60)
 for j in range(1,15):
  freq=f*j*math.sqrt(1+B*j*j)
  if freq>7205:break
  w=(1-.34*math.cos(j*1.241))*.793
  amp=w*(j**-.734)*math.exp(-freq/2918)*math.exp(-j*.121)
  if j==1:amp=1 if k>51 else .69
  if j==2:amp*=1.06
  if j%7==0:amp*=.114
  # Differing decay of vertical and horizontal vibration planes
  delta=.00063+.000129*si(2.73*k+j)
  ph=freq*tau*t-.1*j*np.exp(-t*19.763)
  decay=(.452+.072*j+.0061*j*j)/tone
  phase=r(-.42,.42)
  y=.676*si(ph+phase)*np.exp(-t*(decay+.31+.04*j))
  y+=.309*si(ph*(1-delta)+phase-.052)*np.exp(-t*(decay*.768))
  y+=.294*si(ph*(1+delta)+phase+.072)*np.exp(-t*decay)
  q+=amp*y
 q*=onset(t,.0043)*sm(t,l,l-.5)
 q+=noise(t,112,393)*np.exp(-t*28)*.118*onset(t,.008)
 q+=noise(t,624,3162)*np.exp(-t*71)*.076*onset(t,.002)
 for formant,w in [(156,.041),(247,.036),(513,.022),(771,.014)]:
  q+=si(tau*formant*t)*np.exp(-t*14)*w*onset(t,.006)
 return q
def play(a,k,w,hold=5):
 pos=np.clip((k-56)/63,-.48,.49)
 y=note(k)
 t=np.arange(len(y))/S
 sig=y*sm(t,hold+.71,hold-.013)
 keyNoise=noise(t,332,1276)*np.exp(-t*132)*sm(t,0,.003)
 near(keys,a-.008,keyNoise*w*.00219,pos-.126)
 put(keys,a,sig*(.042*w),pos)
 # Soundboard arriving at the second mic, pedal and felt damper
 put(keys,a+.00347,shape(sig,0,2876)*(.012*w),-.57*pos)
 if hold<4:
  put(keys,a+hold,noise(t,156,631)*np.exp(-t*61)*sm(t,0,.014)*.00172*w,pos)
def broken(a,voicing,stretch,weight=.84):
 for j,k in enumerate(voicing):
  play(a+[0,.24,.804,1.347,1.933,2.71][j]*stretch+r(-.014,.015),k,weight*[.924,.631,.592,.827,.541,.639][j],min(stretch*4.287,6.357))
# Off the grid. Echo the paired wheel strikes, then leave ever wider spaces.
for chord in [
 (7.182,[38,45,53,57],1.107,.696),
 (11.147,[34,41,50,57],1.142,.657),
 (14.767,[36,43,52,55,64],1.384,.754),
 (18.878,[33,41,48,55],1.121,.664),
 (22.103,[34,41,50],.911,.568),
 (24.782,[33,45,52,61],.813,.513),
 (27.568,[38,45,53,57],1.167,.612)]:broken(*chord)
for event in [
 (7.482,65,.799,2.163),(8.692,64,.647,1.869),(9.866,62,.623,4.173),
 (12.619,57,.379,2.211),(13.866,62,.587,2.541),(15.114,60,.508,2.732),
 (16.092,55,.464,2.636),(17.949,64,.553,2.116),
 (19.575,60,.664,3.128),(21.866,57,.489,3.482),(23.222,53,.43,2.666),
 (26.01,52,.429,1.591),(27.972,57,.478,2.943),
 (29.071,65,.491,3.312),(30.586,64,.427,2.527),(31.827,62,.321,4.02)]:
 play(*event)
keys=shape(keys,56,5337)
save('felt',hall(echo(keys,[.029,.058,.109,.162],[-.78,.719,.406,-.493],[.36,.261,.188,.124]),3.912,.689,4114,.049))
