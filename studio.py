"""Kulaura Junction. Location sound and musical score are synthesised here from a seed."""
import math,sys,os
import numpy as np
from scipy.signal import butter,sosfilt,fftconvolve,lfilter
from scipy.io import wavfile
rng=np.random.default_rng(381610)
r=rng.uniform
S=48000;dur=int(os.getenv('CUE_LENGTH',42));N=dur*S
T=np.arange(N)/S
pi=np.pi;tau=2*pi
si=np.sin
def xfade(t):
 a=np.clip(t,0,1)
 return a*a*(3-2*a)
def sm(t,a,b):return xfade((t-a)/(b-a))
def win(t,a,b,c,d):return sm(t,a,b)*sm(t,d,c)
def line(t,*s):return np.interp(t,s[::2],s[1::2])
def wob(t,hz=5):
 u=np.arange(0,t[-1]+1,1/hz)
 return np.interp(t,u,rng.standard_normal(len(u)))
def noise(t,lo=0,hi=20000,n=2):
 a=rng.standard_normal(t.shape[0])
 if lo or hi<20000:a=sosfilt(butter(n, [lo,hi] if lo else hi, btype='band' if lo else 'low',fs=S, output='sos'),a)
 return a/(np.std(a)+1.e-7)
def osc(f):return tau/S*np.cumsum(f,dtype=np.float64)
def new():return np.zeros([N,2])
def pan(p):return np.sqrt(np.clip(.5+np.array([-1,1])*.5*p,0,1))
def put(bus,start,sig,pos=0):
 a=round(start*S);l=min(N-a,len(sig));skip=max(-a,0)
 if l<=skip:return
 if np.ndim(pos)==0:
  left,right=pan(pos)
 else:
  left=np.sqrt(.5-.5*pos[skip:l]);right=np.sqrt(.5+.5*pos[skip:l])
 y=sig[skip:l]
 bus[a+skip:a+l,0]+=y*left
 bus[a+skip:a+l,1]+=y*right
def echo(bus,times,pans,amps,wet=.7):
 out=new()
 for k,(t,p,a) in enumerate(zip(times,pans,amps)):
  s=bus[:,k%2]
  put(out,t,s*a,p)
 for j in range(2):out[:,j]=sosfilt(butter(2,[132,5183],btype='bandpass',fs=S,output='sos'),out[:,j])
 return bus+wet*out
def hall(bus,rt,wet,f=5800,early=.042):
 out=new()
 for j in range(2):
  t=np.arange(round(rt*S))/S
  imp=noise(t,154,f)*np.exp(-6.4*t/rt)*sm(t,early,early+.051)
  imp/=np.sqrt((imp*imp).sum())
  out[:,j]+=fftconvolve(bus[:,j]*.72+bus[:,1-j]*.31,imp)[:N]
 return bus+wet*out
def frag(seconds):return np.arange(round(seconds*S))/S
def modal(t,partials,a=.0018):
 s=np.zeros_like(t)
 for f,v,d in partials:s+=si(t*tau*f)*np.exp(-t/d)*v
 return s*sm(t,0,a)
def rms(a):return 20*np.log10(np.maximum(1.e-8,np.mean(a*a)**.5))

def shape(y,l,h,n=2):
 return sosfilt(butter(n,[l,h] if l else h,btype='band' if l else 'low',fs=S,output='sos'),y,axis=0)
def db(x):return 10.**(x/20.)
def norm(x,level=-18):return x*db(level-rms(x))
def onset(t,a=.0005):return 1-np.exp(-t/a)
def strike(t,seconds=.019):
 return noise(t,150,4313)*np.exp(-t*6/seconds)*sm(t,0,.0004)
def hz(n):return 440*2**((n-69)/12.)
def save(stem,x):
 assert np.isfinite(x).all()
 print(stem,'peak db',round(20*np.log10(np.abs(x).max()),2),'rms',round(rms(x),2),flush=True)
 wavfile.write(stem+'.wav',S,x.astype('float32'))
def load(stem):return wavfile.read(stem+'.wav')[1]
def near(b,a,x,p,face=1.0):
 # Time difference between the ears and head shadow at short distances
 if abs(p)<.03:return put(b,a,x)
 far=int(p<0)
 g=pan(p*.734)
 side=1-far
 def putch(y,start,c):
  k=round(start*S);j=max(0,-k);n=min(len(y),N-k)
  if n>j:b[k+j:k+n,c]+=y[j:n]*g[c]
 putch(x,a,side)
 putch(shape(x,0,14123-10208*abs(p)*face,1),a+abs(p)*.000613,far)
def ticks(ir,rate,scale,out,amount=1,power=1.6):
 pos=rng.integers(0,N,int(dur*rate))
 src=np.zeros(N);src[pos]=r(0,1,len(pos))**power
 y=fftconvolve(src,ir)[:N]
 out+=norm(y,scale)*amount
def report(channels):
 print('Level by second, dB')
 for s in range(0,dur,2):
  print(s,*[round(rms(b[s*S:(s+2)*S]),1) for b in channels])

