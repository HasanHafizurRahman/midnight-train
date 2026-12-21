"""Validate the four MP4s. Check timing, silence, picture pairing and plate changes."""
from pathlib import Path
import subprocess as sp,sys,json
import numpy as np
folder=Path(sys.argv[1] if len(sys.argv)>1 else 'delivery')
def capture(*args):
 return sp.check_output(args,stdin=sp.DEVNULL)
def decode(p,*args):
 return capture('ffmpeg','-v','error','-xerror','-nostdin','-threads','2','-i',str(p),*args,'-')
heard=[]
for orientation,w,h in [('Portrait',1080,1920),('Landscape',1920,1080)]:
 if len(sys.argv)>2 and not orientation.lower().startswith(sys.argv[2]):continue
 code=None
 for suffix in ('','_ASMR'):
  p=folder/('Kulaura_'+orientation+suffix+'.mp4')
  info=json.loads(capture('ffprobe','-v','error','-show_streams','-show_format','-of','json',str(p)))
  v,s=info['streams']
  assert v['codec_name']=='h264' and v['pix_fmt']=='yuv420p' and v['color_space']=='bt709'
  assert (v['width'],v['height'])==(w,h)
  assert int(v['nb_frames'])==1008 and v['avg_frame_rate']=='24/1'
  assert s['codec_name']=='aac' and int(s['sample_rate'])==48000 and s['channels']==2
  assert max(abs(float(x['duration'])-42) for x in (v,s,info['format']))<.002
  assert p.read_bytes().find(b'moov')<200
  y=decode(p,'-map','0:v','-c','copy','-f','hash')
  if code is None:
   code=y
   im=np.frombuffer(decode(p,'-map','0:v','-an','-filter_threads','1','-vf','scale=160:90:flags=area,format=gray','-f','rawvideo'),dtype='u1').reshape(-1,90,160)
   assert len(im)==1008
   brightness=im.mean((1,2))
   assert brightness[0:920].min()>10 and brightness[961:].max()<1.3
   delta=np.abs(np.diff(im.astype('f4'),axis=0)).mean((1,2))
   cuts=np.array([168,312,456,606,684,816])
   assert delta[cuts-1].min()>5
   print('Changes at six edit points',np.round(delta[cuts-1],1))
   for i,j in zip([0,*cuts],[*cuts,920]):
    print(i,j,'mean motion %.3f'%delta[i:j-1].mean(),'max %.2f'%delta[i:j-1].max())
  else:assert y==code
  pcm=np.frombuffer(decode(p,'-vn','-f','f32le'),dtype='<f4').reshape(-1,2)[:42*48000]
  assert len(pcm)==42*48000 and np.isfinite(pcm).all() and np.abs(pcm).max()<.991
  x=20*np.log10(np.mean(pcm.reshape(42,48000,2)**2,axis=(1,2))**.5+1e-8)
  assert x.min()>-55 and x[-1]<x[20]-6
  print(p.name, p.stat().st_size,'bytes | peak %.2f dBFS | final second %.1f dBFS'%(20*np.log10(np.abs(pcm).max()),x[-1]))
  heard.append(pcm)
 assert np.std(heard[-2][9*48000:23*48000]-heard[-1][9*48000:23*48000])>.02
if len(heard)==4:
 assert np.array_equal(heard[0],heard[2]) and np.array_equal(heard[1],heard[3])
print('Passed')
