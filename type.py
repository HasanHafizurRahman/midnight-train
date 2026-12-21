"""Make printed lettering and gauges for the 3D props from local fonts."""
from PIL import Image,ImageDraw,ImageFont
from pathlib import Path
import math,struct
root='/usr/share/fonts/truetype/'
fonts=[root+p+'.ttf' for p in ['noto/NotoSansBengali-Bold','dejavu/DejaVuSansCondensed-Bold','noto/NotoSansBengali-Regular','dejavu/DejaVuSansMono','dejavu/DejaVuSerif-Bold']]
def start(w,h,c):
 global im,g
 im=Image.new('RGB',(w,h),c);g=ImageDraw.Draw(im)
def rounded(box,r,c,w):g.rounded_rectangle(box,r,outline=c,width=w)
def label(x,y,w,h,text,c,font=0):
 # Shape printed runs at their intended point size before baking.
 ft=ImageFont.truetype(fonts[font],int(h))
 box=g.textbbox((0,0),text,font=ft)
 s=min((w-1)/(box[2]-box[0]),(h-1)/(box[3]-box[1]))
 ft=ImageFont.truetype(fonts[font],max(1,int(h*s)))
 a,b,u,v=g.textbbox((0,0),text,font=ft)
 g.text((x-(a+u)/2,y-(b+v)/2),text,c,font=ft)
def done(k):
 Path('decals').mkdir(exist_ok=True)
 Path('decals/'+str(k)+'.tex').write_bytes(struct.pack('ii',*im.size)+im.tobytes())
ink='#0d1818';ivory='#e8e2c8';ver='#0f4536';red='#9b291c';gold='#ffc742'
start(1664,638,'#eeeae0')
label(832,198,1564,304,'কুলাউড়া জংশন','#101322')
label(832,487,1501,198,'KULAURA JUNCTION','#101322',1)
done(0)
start(1400,286,'#0a4439');rounded((10,10,1389,275),4,'#acb594',5)
label(700,144,1314,187,'বাংলাদেশ রেলওয়ে',ivory);done(1)
start(1680,375,'#eee4c3');rounded((15,15,1664,359),6,red,10)
label(840,129,1539,162,'উপবন এক্সপ্রেস',red)
label(451,274,656,70,'সিলেট  —  ঢাকা',ink);label(861,275,38,58,'/',ink,1);label(1224,279,619,58,'SYLHET  –  DHAKA',ink,1);done(2)
start(1230,430,'#682219');rounded((12,12,1217,416),4,'#febb60',6)
label(615,155,1124,202,'চা ঘর','#ffe1a0')
label(615,331,1079,79,'গরম চা   •   বিস্কুট   •   পাউরুটি','#ffdd9f');done(3)
for k,t,w in [(4,'টিকিট ঘর',500),(5,'প্রতীক্ষালয়',670),(6,'স্টেশন মাস্টার',750),(7,'দুধ চা  ১৫ টাকা',560),(8,'বের হবার পথ   →',612),(9,'পানীয় জল',482),(10,'বিশ্রামাগার',600)]:
 start(w,174,ver if k!=7 else red);rounded((4,4,w-5,169),5,ivory,4);label(w//2,82,w-44,101,t,ivory);done(k)
for k,d,bgc,fgc,fc in [(11,'২৯১৬',ink,ivory,0),(12,'2916',ink,ivory,1),(13,'BR', '#164358','#efba49',4),(14,'বাংলাদেশ রেলওয়ে','#0a4336',ivory,0),(15,'শোভন চেয়ার','#155441','#f1deb0',0),(16,'৭৪০',red,'#fff9df',0),(17,'বাংলাদেশ রেলওয়ে','#194465','#fecc68',0),(18,'BANGLADESH   RAILWAY','#0a4336',ivory,1),(19,'২৬৩৮','#0d4c39',ivory,0),(20,'গ',ivory,ver,0),(21,'১',ver,'#fffad6',0),(22,'ঢাকা',red,ivory,0)]:
 w=[470,465,302,1624,928,336,1280,1840,459,181,181,487][k-11];start(w,180,bgc);label(w/2,89,w-27,139,d,fgc,fc);done(k)
for k,m in [(23,41),(24,44)]:
 start(800,800,ivory)
 for i in range(60):
  v=i*math.pi/30
  def at(r):return 400+r*math.sin(v),400-r*math.cos(v)
  g.line([at(336 if i%5==0 else 355),at(381)],ink,width=11 if i%5==0 else 4)
  if i%5==0:label(*at(274),110,70,str(i//5 or 12),ink,1)
 label(400,526,221,44,'বাংলাদেশ রেলওয়ে','#432b1e')
 for x,l,w in [(5+m/12,196,25),(m,304,15)]:
  v=x*math.pi/30;g.line([at(-47),at(l)],ink,width=w)
 g.ellipse((376,376,424,424),fill=ink);done(k)
start(1200,634,'#d8cb9c');rounded((18,18,1180,615),20,'#4c3020',7)
label(600,91,948,80,'বাংলাদেশ রেলওয়ে',red)
label(600,191,1070,51,'BANGLADESH   RAILWAY',ink,3)
g.line((49,246,1152,246),ink,width=4)
label(600,327,1081,92,'কুলাউড়া   —   ঢাকা',ink)
label(600,450,1072,62,'৭৪০   উপবন এক্সপ্রেস',red)
label(600,546,1080,34,'KULAURA   >   DHAKA      01:44       740',ink,3);done(25)
start(1440,360,'#0b110e')
label(174,176,273,158,'৭৪০','#ffa03d')
label(753,172,724,124,'উপবন এক্সপ্রেস','#ffd16b')
label(1285,173,234,119,'ঢাকা','#ffc34b')
for i in range(0,1440,7):g.line((i,0,i,360),ink,width=2)
for j in range(0,360,7):g.line((0,j,1440,j),ink,width=2)
done(26)
for k in range(4):
 base,other,txt=[('#d8bc66','#194234','কুলাউড়াের চা'),('#c4c4a0','#971920','রেলপথে ভ্রমণ'),('#be4431','#ecd29b','চায়ের দেশ'),('#257075','#ffde9a','নিরাপদ যাত্রা')][k]
 start(355,525,base)
 label(175,67,322,88,txt,other)
 g.ellipse((118,141,258,270),fill=other)
 for j in range(4):
  g.polygon([(0,370+j*26)]+[(x,212+j*36+45*math.sin(x*.014+2*j)) for x in range(360)]+[(359,370+j*26)],fill=[base,other][j%2])
 for j in range(4):g.line((24,463+j*11,313-j*37,463+j*11),other,width=3)
 done(27+k)

# Upaban carriage nameboard, painted enamel panels and two-line alphanumeric display.
for number,line,width in [(31,'সিলেট   –   ঢাকা',1300),(32,'উপবন এক্সপ্রেস',1376)]:
 start(width,210,'#ece2ca')
 g.rectangle((0,0,width-1,209),outline='#a89e88',width=6)
 label(width/2,100,width-95,139,line,'#992821')
 for xx in [20,width-20]:
  for yy in [22,188]:g.ellipse((xx-5,yy-5,xx+5,yy+5),fill='#564e45')
 done(number)
start(1200,308,'#290e0f')
label(600,87,1074,132,'উপবন এক্সপ্রেস','#ff9776')
label(600,232,1096,101,'Sylhet to Dhaka','#ffad8c',1)
done(33)
start(602,140,'#135537')
label(301,70,560,84,'WECJCTT','#cec8ad',1)
done(34)

start(1360,370,'#143858');rounded((6,6,1354,364),8,'#c1c2ba',7)
label(680,173,1247,275,'কুলাউড়া','#fffde9');done(35)
start(810,320,'#141f65')
label(302,114,521,128,'প্ল্যাটফর্ম','#fffdf5')
label(665,153,232,243,'১','#fffdf5');done(36)
start(840,298,'#e4dabb');rounded((5,5,834,292),6,ink,6)
label(420,146,764,207,'কুলাউড়া জং',ink);done(37)
