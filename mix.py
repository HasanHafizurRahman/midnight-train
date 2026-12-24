"""Master stems in stereo. Preserve train perspective while shifting focus to distance, wind, and ticking time."""
from studio import *
from scipy.ndimage import maximum_filter1d,gaussian_filter1d
def control(signal,window_ms=50,threshold=-26,knee=6,ratio=2.39,release=.4,attack=.055):
 m=round(S*.005)
 env=np.sqrt((signal.reshape(-1,m,2)**2).mean(axis=(1,2))+1e-13)
 avg=gaussian_filter1d(env,window_ms/10)
 l=20*np.log10(avg+1e-8)-threshold
 excess=np.where(l>=knee/2,l,np.where(l<-knee/2,0,(l+knee/2)**2/(2*knee)))
 excess*=(1/ratio-1)
 result=excess.copy()
 for i in range(1,len(excess)):
  h=np.exp(-.005/(attack if excess[i]<result[i-1] else release))
  result[i]=h*result[i-1]+(1-h)*excess[i]
 result=gaussian_filter1d(result,2.7)
 return np.interp(T+.014,np.arange(len(result))*.005,10**(result/20))[:,None]
def station_clock(rng_local):
 """Distant mechanical 1 Hz escapement clock ticks, synced to (playhead+1.72) marks in life.h."""
 bus=new()
 def escapement(is_tick):
  t=frag(.11)
  p=1.0 if is_tick else .865
  # Softened pallet click, gentle brass tooth ring, and warm wooden case resonance.
  pallet=sosfilt(butter(2,[1150*p,3150*p],btype='band',fs=S,output='sos'),rng_local.standard_normal(len(t)))
  pallet=np.tanh(1.6*pallet/(np.std(pallet)+1e-7))*.62*np.exp(-t/.0065)*onset(t,.0012)
  brass=(.52*si(tau*1840*p*t)+.28*si(tau*2690*p*t))*np.exp(-t/.0135)*onset(t,.0014)
  wood=(.85*si(tau*420*p*t)+.48*si(tau*785*p*t))*np.exp(-t/.024)*onset(t,.0018)
  sig=pallet*.42+brass*.20+wood*.52
  # Air-absorbed distance bandpass under the corrugated platform canopy.
  sig=sosfilt(butter(2,[220,3350],btype='band',fs=S,output='sos'),sig)
  return sig*(1.0 if is_tick else .78)
 # Align ticks to 24.28, 25.28, 26.28, 27.28, 28.28, 29.28 (Shot 4 = 25.25..28.5s).
 for i,at in enumerate(np.arange(24.28,29.6,1.0)):
  sig=escapement(i%2==0)
  put(bus,at,sig,.18)
  # Soft canopy reflections so the clock sits physically inside the cold open station.
  refl=sosfilt(butter(1,1950,btype='low',fs=S,output='sos'),sig)
  put(bus,at+.055,refl*.26,-.24)
  put(bus,at+.118,refl*.14,.42)
  put(bus,at+.205,refl*.07,-.14)
 # Gentle fade so ticks bloom mainly during Shot 4 with soft bleed across 24..30s.
 bus*=win(T,23.9,24.85,29.1,30.1)[:,None]
 return bus*db(-55.8-rms(bus[int(25.25*S):int(28.5*S)]))
def horn_valley_echo(horn_stem,rng_local):
 """Far-off receding diesel horn echo across the cold valley during Shot 5 (29.6..33.0s)."""
 src=horn_stem.copy()
 # Isolate Call 2 (22.1..26.5s) and shift it +7.35s into 29.45..33.85s.
 src*=win(T,22.05,22.25,26.0,26.6)[:,None]
 ref_rms=np.maximum(1e-8,np.sqrt(np.mean(src[int(22.3*S):int(25.5*S)]**2)))
 shift=round(7.35*S)
 delayed=new()
 delayed[shift:]=src[:-shift]
 # Distance attenuation: low-pass ~950 Hz and remove sub-mud.
 far=shape(delayed,125,950,3)
 # Cross-bank fog reflections + wet valley decay tail.
 wet=new()
 put(wet,.48,far[:,1]*.34,-.28)
 put(wet,1.06,far[:,0]*.22,.28)
 ir_t=np.arange(round(3.8*S))/S
 for j in range(2):
  imp=sosfilt(butter(2,[140,860],btype='band',fs=S,output='sos'),rng_local.standard_normal(len(ir_t)))
  imp*=np.exp(-5.6*ir_t/3.8)*sm(ir_t,.045,.13)
  imp/=np.sqrt((imp*imp).sum()+1e-12)
  wet[:,j]+=fftconvolve(far[:,j]*.72+far[:,1-j]*.32,imp)[:N]
 # Match wet RMS to far before blending so convolution never over-amplifies sustained horn tones.
 far_rms=np.maximum(1e-8,np.sqrt(np.mean(far[int(29.6*S):int(33.0*S)]**2)))
 wet_rms=np.maximum(1e-8,np.sqrt(np.mean(wet[int(29.6*S):int(33.0*S)]**2)))
 wet*=far_rms/wet_rms
 out=(far*.35+wet*.65)*win(T,29.35,29.85,32.75,34.35)[:,None]
 # Scale explicitly to 0.15x of Call 2 horn stem RMS over 29.6..33.0s.
 out_rms=np.maximum(1e-8,np.sqrt(np.mean(out[int(29.6*S):int(33.0*S)]**2)))
 return out*(.15*ref_rms/out_rms)
def finish(x,name):
 x=shape(x,31,16630,2)
 x+=shape(x,154,477)*.076
 x-=shape(x,4914,13526)*.104
 x*=control(x,47,-32,8,2.18,.457,.071)
 x*=win(T,0,.056,41.378,42)[:,None]
 # Preserve the contrast at departure. No upward adjustment of the final silence.
 x*=db(-21.13-rms(x))
 v=np.max(np.abs(x.reshape(-1,192,2)),axis=(1,2))
 a=maximum_filter1d(v,12,mode='nearest')
 g=gaussian_filter1d(np.minimum(1,.816/(a+1.e-8)),2.5)
 x*=np.interp(T+.004,np.arange(len(g))*.004,g)[:,None]
 x=np.tanh(1.18*x)*.985
 save(name,x)
 return x
wind=load('wind')
yard=load('yard')
cloth=load('cloth')
rail=load('wheels')
horn=load('horn')
bell=load('ghonta')
rng_mix=np.random.default_rng(7042)
clock=station_clock(rng_mix)
valley_horn=horn_valley_echo(horn,rng_mix)
# Attenuate cloth drastically overall and suppress shawl/breath during Shot 4 clock cutaway.
cloth_env=.20*(1-.90*win(T,23.2,24.4,28.6,29.8))
# The train recedes with its own envelope; clock and distant valley echo anchor emptiness.
platform=wind*1.17+yard*1.11+cloth*cloth_env[:,None]+clock
locations=platform+rail*.889+horn*.922+valley_horn+bell*.852
locations*=control(locations,48,-29,5,1.839,.51,.084)
piano=load('felt')*.329
bow=load('bows')*.411
bamboo=load('bamboo')*.89
song=piano+bow+bamboo
# Delayed, sparser, quieter score so wind and station silence own the room.
space=line(T,0,0,9.2,0,10.0,.22,11.2,.58,14.5,.62,18.2,.65,20.4,.62,22.8,.48,25.25,.34,27.0,.30,28.5,.35,29.5,.42,31.4,.40,32.6,.20,33.8,0,42,0)
song*=space[:,None]
depth=line(T,0,1,9.2,1,13.5,.97,18.2,.95,21.5,.97,25,1,42,1)
mix=finish(locations*depth[:,None]+song,'master')
field=finish(locations,'field')
print('Sound levels over time. Wind, yard, clothing, clock, horn_echo, train, horn, score, film, field')
report([wind,yard,cloth*cloth_env[:,None],clock,valley_horn,rail,horn,song,mix,field])
print('Mono compatibility',np.corrcoef(mix.T)[0,1].round(3),np.corrcoef(field.T)[0,1].round(3))
