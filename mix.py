"""Master stems in stereo. Preserve train perspective while limiting the level change at each entry."""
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
# The train recedes with its own envelope. The small sounds stay in place.
platform=wind*1.17+yard*1.11+cloth*1.426
locations=platform+rail*.889+horn*.922+bell*.852
locations*=control(locations,48,-29,5,1.839,.51,.084)
piano=load('felt')*.401
bow=load('bows')*.507
bamboo=load('bamboo')*.918
song=piano+bow+bamboo
space=line(T,0,0,7.117,0,7.59,.801,9.945,.84,14.11,.911,17.51,.967,20.46,1,22,.966,23.33,.79,24.86,.652,27.2,.842,29.68,.847,31.27,.693,32.53,.574,34,0)
song*=space[:,None]
depth=line(T,0,1,7,1,12.51,.963,16.32,.97,20.16,.909,23.19,.95,26,.98,28.51,.94,33.97,1,42,1)
mix=finish(locations*depth[:,None]+song,'master')
field=finish(locations,'field')
print('Sound levels over time. Wind, yard, clothing, train, horn, score, film, field')
report([wind,yard,cloth,rail,horn,song,mix,field])
print('Mono compatibility',np.corrcoef(mix.T)[0,1].round(3),np.corrcoef(field.T)[0,1].round(3))
