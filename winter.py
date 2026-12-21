"""After the Train • Kulaura • night air, quiet station activity and cloth.
No field recordings. All coordinates are heard from the camera's point of view."""
from studio import *
air=new()
# Pressure changes in the gaps between the ticket office and the train.
# High tree canopy and the wind in the wires form a much wider stereo image.
gust=sm(T,1,3)*sm(T,8,3.2)*.16+sm(T,17.6,22.14)*sm(T,26.25,22.39)*.357
gust+=win(T,27.3,29.45,31.8,34.53)*.29+win(T,34.47,37.91,38.6,41.44)*.311
gust+=.63+.128*si(.945*T+.85*si(T*.731))+.071*wob(T,.87)
gust=np.clip(gust,.27,1.37)
cross=np.tanh(.72*si(.547*T)+.25*wob(T,.774))*.56
# shared body below, diffuse above
body=shape(noise(T,44,250),38,139,1)
put(air,0,body*gust*.00526,cross)
for j in range(2):
 low=noise(T,74,192)*.00326+noise(T,154,409)*.00186
 mid=noise(T,260,628)*.000883+noise(T,663,1456)*.000535
 skirt=shape(noise(T,1469,4873),0,3166,1)*.000327
 leafs=noise(T,1470,6031)*.00018+noise(T,958,2298)*.00016
 z=gust*(1+.11*wob(T,1.81)+.071*wob(T,4.911))
 air[:,j]+=low*z+mid*z**1.52+skirt*z+leafs*np.maximum(z,0.)**3
del low,mid,skirt,leafs,body
for freq,amp,p in [(319,.00016,-.671),(471,.00013,.44),(192,.00022,-.321)]:
 x=shape(noise(T,freq*.94,freq*1.06,3),freq*.952,freq*1.033,2)
 put(air,0,x*amp*gust**2*(.8+.17*wob(T,1.29)),p)
# Fluorescent ballast and a transformer far down the line. Their low harmonics
# stay almost still when the rushing train masks them.
for h,k in [(50,.00046),(100,.000841),(200,.000172),(300,.000147),(400,.000134),(650,.00005)]:
 ph=osc(h*(1+.000047*wob(T,.41)+.000023*wob(T,5.71)))
 put(air,0,si(ph+.143*si(.811*T))*k*(.814+.071*wob(T,1.89)),r(-.614,-.217))
# Isolated distant insect trills in the trees, short and well back.
for a,side in [(1.07,-.73),(4.88,-.46),(6.04,.56),(26.49,.48),(28.74,.678),(32.401,-.74),(33.64,.63),(37.416,-.68),(39.01,-.492),(41.06,.45)]:
 q=r(2410,3230)
 for j in range(int(r(2,5))):
  t=frag(.215);f=q*r(.992,1.009)
  u=win(t,.004,.035,.094,.192)*(.584+.416*si(2*pi*r(44,50)*t))
  ph=osc(f*(1+.022*si(t*36)+.003*wob(t,34)))
  put(air,a+j*.229,u*(si(ph)+.25*si(ph*1.783)+noise(t,2383,3355)*.231)*r(.00029,.000633),side)
air*=line(T,0,1,5.776,.967,7.38,.68,12.81,.591,13.22,.411,18.614,.611,19.287,.718,22.59,.756,25.128,.89,28,.847,29.523,1.06,34,1,37,.97,42,.91)[:,None]
save('wind',air)
del air
station=new()
# Rattle from the thin corrugated lip above the bench.
def roof(a,f,g,p):
 t=frag(1.24)
 y=modal(t,[(96*f,.42,.17),(201*f,.64,.138),(308*f,.62,.23),(513*f,.31,.134),(611*f,.119,.07),(1123*f,.176,.085),(1701*f,.084,.095)],.0023)
 y+=(noise(t,166,1221)+.361*noise(t,1732,4127))*np.exp(-t*37)*onset(t,.004)*.688
 near(station,a,y*g,p)
for when,p,g in [(.273,-.747,.0051),(5.417,-.364,.0033),(20.896,.33,.0068),(22.407,-.295,.0048),(31.28,.474,.0042),(38.572,-.614,.0037)]:
 roof(when,1,g,p);roof(when+.088,.981,g*.72,p*.876)
# A tea glass touches a saucer, a duller answer from a spoon. A distant kettle.
for a,k,g,p in [(.49,1,.0157,-.49),(.651,.989,.0067,-.43),(4.48,1.147,.0085,-.686),(19.796,.925,.0116,-.546),(20.34,1.09,.0089,-.48),(34.318,.984,.0063,-.342),(34.442,1.004,.0045,-.314)]:
 t=frag(.805)
 u=modal(t,[(586*k,.296,.023),(1394*k,.326,.14),(1953*k,.836,.087),(1991*k,.479,.098),(3246*k,.312,.154),(4022*k,.127,.069)],.0006)
 u+=.281*noise(t,1607,4685)*onset(t,.0003)*np.exp(-t*215)
 near(station,a,shape(u,0,3862)*g,p)
steam=(noise(T,631,1709)+.49*noise(T,1561,5117))*(.81+.094*wob(T,7.87))
steam*=line(T,0,.00043,6.69,.00036,7.47,.00013,12,.00017,14,0,18.8,0,19.4,.0012,24.93,.00109,26,.00024,31,.000065,34.01,.000427,35.748,.000485,36.39,0)
near(station,0,steam,-.481)
# A two-part switch moving mechanically then electrically.
roof(36.154,1.74,.00431,-.545)
for a,g in [(36.216,.0147),(36.295,.0083)]:
 t=frag(.264)
 u=modal(t,[(220,.73,.049),(472,.594,.036),(1126,.429,.014),(2137,.285,.017)],.00054)
 near(station,a,(u+.73*noise(t,744,4125)*np.exp(-t*294)*onset(t,.00064))*g,-.407)
# Distant dog bark with descending laryngeal pulse, reflected farther away.
for at,fund,amp in [(5.724,192,.00211),(32.356,174,.00301),(32.809,181,.00177)]:
 t=frag(.597)
 ph=osc(fund*(1+sm(t,0,.052)*.24-.542*sm(t,.066,.309)+.024*wob(t,47)))
 x=np.tanh((si(ph)+.65*si(ph*2)+.476*si(ph*3.01)+.23*si(ph*4.04))*2)
 x+=.307*noise(t,172,916)
 y=shape(x,189,1175)*win(t,0,.044,.09,.287)**.847*amp
 near(station,at,y,.456)
 near(station,at+.22,shape(y,0,826)*.421,-.441)
station=echo(station,[.055,.08,.161,.238],[-.624,.72,-.567,.481],[.361,.27,.167,.14])
save('yard',hall(station,1.658,.49,2921))
del station
foley=new()
# Dead leaves blowing across the concrete, from near the left shoe of
# the bench to the edge of the platform. Transient clusters, not a noise loop.
def scrape(a,d,p,q,g):
 t=frag(d)
 texture=np.zeros_like(t)
 for k in range(int(d*157)):
  i=int(r(0,len(t)-.04*S))
  h=int(r(.0021,.023)*S)
  texture[i:i+h]+=np.hanning(h)*r(.063,1.)**1.37
 y=texture*(noise(t,1581,6711)*.38+noise(t,518,2266)*.62+noise(t,4136,9438)*.21)
 x=win(t,0,d*.24,.49*d,d)*(.69+.19*wob(t,6.83))
 put(foley,a,(y*.293+.136*noise(t,964,3701)+.082*noise(t,433,873))*x*g,p+(q-p)*sm(t,0,d))
for q in [(.049,1.101,-.86,-.21,.00481),(3.337,.734,-.524,-.131,.00341),(6.04,.476,-.57,-.129,.00298),
 (19.94,1.13,-.66,.38,.00564),(22.132,.716,-.31,.74,.00742),(23.016,.684,-.016,.217,.00472),
 (29.912,1.497,.79,-.174,.00472),(31.596,.43,.22,-.27,.00486),
 (35.167,.614,-.214,.12,.0041),(37.761,1.279,-.849,.114,.00622),(39.368,.566,-.041,.246,.00424),(40.249,.744,.21,.54,.00383)]:
 scrape(*q)
# Hand at the heart, a wool fold at the neck, and glass bangles settling.
for a,d,p,g in [(7.39,.673,.319,.00275),(8.315,.439,-.218,.00353),(10.34,.426,.382,.00242),
 (13.267,.578,-.24,.00317),(16.97,.471,-.215,.00287),(24.387,.74,-.293,.00263),
 (25.183,1.284,-.155,.00587),(26.225,.716,.038,.00511),(27.215,.623,.161,.00355),(27.864,.544,-.089,.00339)]:
 t=frag(d)
 y=(noise(t,232,651)*.63+noise(t,898,2591)*.64+noise(t,1966,5612)*.54)
 y*=win(t,0,.371*d,.397*d,d)**.879*(.821+.171*wob(t,24)+.17*si(t*61))
 near(foley,a,y*g*.68,p)
for a,g,p in [(7.704,.0083,.36),(8.111,.00787,.301),(13.639,.00687,-.126),(24.967,.00511,-.21),
 (25.624,.01468,.151),(25.707,.00849,.113),(26.086,.0061,-.184),(27.597,.00711,-.12)]:
 t=frag(.42)
 u=modal(t,[(1741,.496,.038),(1750,.281,.043),(2578,.669,.057),(2594,.288,.041),(4164,.385,.027),(5681,.144,.031)],.00037)
 near(foley,a,(u+.49*noise(t,768,3315)*onset(t,.0005)*np.exp(-t*136))*g,p)
# Breath in the cold, aligned to the small condensation volumes in weather.h.
for a,d,g,p in [(8.217,.723,.0017,.327),(13.61,.877,.0028,-.214),(16.878,1.012,.00243,-.173),(25.321,.911,.00327,-.237),(27.51,1.203,.00521,.082)]:
 t=frag(d);env=win(t,.004,.248*d,.339*d,d)**1.73
 y=noise(t,213,597)*.62+noise(t,784,1171)*.33+noise(t,1017,2213)*.39+noise(t,2413,4822)*.14
 near(foley,a,g*y*env*(.943+.055*wob(t,7.332)),p)
save('cloth',hall(foley,.713,.157,5133,.023))
