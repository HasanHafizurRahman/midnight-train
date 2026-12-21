"""A small bowed ensemble and a single bent-note bamboo flute."""
from studio import *
strings=new();flute=new()
def section(a,d,k,g,family=0):
 t=frag(d)
 for j in (-1,1):
  rate=r(4.45,5.55)
  # Bow hair, left-hand drift and small differences between two desks
  form=.041*wob(t,3.26)+.009*wob(t,9.74)
  cents=.033*j+r(-.021,.021)+form+(.068+.027*wob(t,1.81))*si(tau*rate*t+1.641*si(2.873*t)+r(0,6.28))
  F=hz(k)*2**(cents/12)
  ph=osc(F)
  env=win(t,0,d*r(.267,.413),d*r(.558,.698),d)**.856
  env*=.86+.139*si(3.621*t+j)+.047*wob(t,7)+.092*wob(t,1.8)
  # Cavity, front and back plate modes; high bow noise sits well below pitched harmonics.
  total=np.zeros_like(t)
  for n in range(1,14):
   f=hz(k)*n
   b=.416+1.38*np.exp(-((f-251)/106)**2)+.54*np.exp(-((f-468)/124)**2)+.628*np.exp(-((f-970)/319)**2)+.36*np.exp(-((f-1870)/454)**2)
   q=(1 if n==1 else b/(n**.934))*np.exp(-f/2007)
   total+=q*si(n*ph+r(0,tau)+.16*si(t*8.26+n))*(.967+.034*si(14.22*t+n))
  total+=.052*noise(t,648,2341)+noise(t,1577,4812)*.016
  loc=(-.10 if family else .131)+.273*j+r(-.073,.074)
  put(strings,a+r(-.052,.069),g*.0154*total*env,loc)
# chord changes breathe across the image edits
for a,b,loud,ch in [
 (7.471,13.144,.514,[38,45,53,64]),(10.81,16.37,.607,[34,41,50,57]),
 (13.863,20.27,.743,[36,43,52,55]),(17.887,23.514,.622,[33,41,48,55]),
 (21.126,26.339,.433,[34,41,50,57]),(23.876,29.023,.517,[33,40,49,55]),
 (26.393,33.86,.372,[38,45,53,64])]:
 for j,k in enumerate(ch):section(a+.093*j,b-a,k,loud*[.806,.625,.672,.511][j],j>=2)
save('bows',hall(shape(strings,51,3872),3.737,.857,3819))
del strings
# A through-composed meend between note centres, with breathy attacks, lip noise and staggered release
def flute_line(at,phrases,level,side):
 d=sum(el[1] for el in phrases)
 t=frag(d)
 cents=np.full_like(t,float(phrases[0][0]))
 x=0;accent=np.ones_like(t)
 for i,(n,w,bend) in enumerate(phrases):
  if i:
   u=sm(t,x-min(bend*.424,w*.31),x+bend*.61)
   cents+=(n-phrases[i-1][0])*u
   accent-=.19*np.exp(-((t-x)/max(.018,bend*.57))**2)
   if n<phrases[i-1][0] and w>.61:
    cents-=.197*np.exp(-((t-x-bend*.67)/.066)**2)
    accent-=.064*np.exp(-((t-x-.126)/.081)**2)
  else:cents-=bend*(1-sm(t,.003,.296))
  x+=w
 p=wob(t,3.916)
 release=sm(t,d-.483,d)
 cents+=.057*p+.021*wob(t,9)+.013*wob(t,23)-.419*release
 v=si(tau*5.03*t+1.56*si(1.771*t)+.129*wob(t,4.76))
 cents+=(.089+.028*wob(t,3.417))*v*win(t,.118,.528,d-.29,d)
 F=hz(cents)
 env=win(t,.031,.306,d-.586,d-.041)**.858*accent*(.862+.116*si(2.121*t)+.08*p+.041*v+.061*wob(t,6.87))
 ph=osc(F)
 air=noise(t,496,3027)*.057+noise(t,733,4856)*.042+noise(t,222,779)*.078
 breath=shape(air,0,3641)*win(t,0,.072,d-.137,d)
 low=si(ph+.29)+(.235+.059*wob(t,4))*si(2*ph+.438)+.121*si(3*ph+.73)+.061*si(4*ph+.816)+.028*si(5*ph+.932)
 reed=low*env+breath*(.696*env+.284)+.068*noise(t,1432,2798)*win(t,.006,.148,.163,.383)
 put(flute,at,reed*level,side+.069*si(.8171*t))
 # unvoiced intake
 y=frag(.384)
 near(flute,at-.296,noise(y,821,4417)*win(y,0,.192,.229,.382)*level*.067,side)
# A line across the moving window, leaving air between the two breaths.
flute_line(10.124,[(65,.811,.922),(69,1.273,.402),(72,.157,.108),(69,.498,.174),
 (67,1.290,.355),(65,.487,.218),(64,1.113,.212)],.01387,-.161)
flute_line(16.804,[(67,.549,.743),(69,.762,.271),(72,.922,.412),(69,.723,.274),
 (67,.233,.163),(65,1.552,.268)],.01495,-.223)
# Returning in the lower register, one altered note and a much longer exhale.
flute_line(25.918,[(57,.713,.882),(62,1.266,.327),(64,.246,.204),(65,1.119,.171),
 (67,.156,.129),(65,.491,.162),(64,1.549,.488)],.01183,-.211)
save('bamboo',hall(echo(flute,[.076,.113,.246,.475],[.724,.178,-.664,.406],[.263,.211,.196,.11],.817),3.871,.821,2783))
