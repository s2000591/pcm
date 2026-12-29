from read import *
from scipy.io import wavfile
from pathlib import Path
Path("bank/PCM").mkdir(parents=True,exist_ok=True)
import math
R=22050; F=44100
np.random.seed(1988)
sources=json.load(open('files.json'))
D={};blob=bytearray()
def add(k,x,hz,loop=None):
 x=x-np.mean(x); x=x/np.max(np.abs(x))*.88
 q=np.rint(x*2048).astype(np.int16)
 if len(q)%2:q=q[:-1] if loop is None else np.r_[0,q].astype(np.int16)
 peak=69+12*np.log2(hz/440)
 D[k]=dict(offset=len(blob),samples=len(q),root=round(peak),tune=int(round(100*(round(peak)-peak))),hz=hz,loopStart=len(q)-loop if loop else None,loopEndExclusive=len(q) if loop else None)
 v=q.astype(int)&4095
 pairs=np.column_stack([v[::2]&255,(v[::2]>>8)|((v[1::2]&15)<<4),v[1::2]>>4])
 blob.extend(pairs.astype('uint8').tobytes())
 wavfile.write('bank/PCM/'+k+'.wav',R,q*16)
for k,(hz,dur,cycles,offset) in dict(flute=(522.6,.49,96,0),horn=(261.2,.56,54,0),vln=(263,.69,63,.58),bell=(1053.7,.32,0,0),harp=(130.6,.57,0,0),mar=(524.6,.34,0,0),metal=(523.25,.094,0,0)).items():
 y=read(k); y=s.sosfilt(s.butter(2,55,fs=F,btype='high',output='sos'),y)
 x=s.resample_poly(y[int(F*offset):int(F*(offset+dur+.06))],1,2)
 n=int(dur*R)//2*2
 x[:120]*=np.linspace(0,1,120) if offset else 1
 L=None
 if cycles:
  w=int(.065*R); est=int(cycles*R/hz)
  a=x[n-w:n]
  L=min(range(est-int(.021*est),est+int(.021*est)),key=lambda l:np.mean((a-x[n-w-l:n-l])**2))
  u=.5-.5*np.cos(np.linspace(0,np.pi,w))
  x[n-w:n]=a*(1-u)+x[n-w-L:n-L]*u
  freq=np.abs(np.fft.rfft(x[n-L:n])); measured=round(hz*L/R); cycles=max(range(measured-4,measured+5),key=lambda j:freq[j]+freq[2*j]); hz=cycles*R/L
 else:x[n-950:n]*=np.cos(np.linspace(0,np.pi/2,950))**2
 add(k,x[:n],hz,L)
# Original periodic synthesis, 100 cycles for the FM piano and formant table.
for k in ['silk','voice','tine','reed']:
 n=5000 if k=="tine" else 600;ph=2*np.pi*np.arange(n)/100
 if k=='silk':x=sum(np.sin(i*ph+.42*i*i)/i**1.25 for i in range(1,28))
 if k=='voice':
  x=sum((.12/i+.45*np.exp(-((i-3)/1.1)**2)+.32*np.exp(-((i-5)/1.3)**2)+.13*np.exp(-((i-12)/2)**2))*np.cos(i*ph+i*.8) for i in range(1,25))
 if k=='tine':x=np.sin(ph+.55*np.sin(3*ph))+.09*np.sin(7.02*ph)
 if k=='reed':x=sum(np.sin(ph*i)/(i**1.15) for i in range(1,20,2))
 add(k,x,220.5,n)
print(len(blob),[(k,round(v['hz'],2),v['tune']) for k,v in D.items()])
assert len(blob)<=131072
Path('bank/Muistikuva.rom').write_bytes(blob+bytes(131072-len(blob)))
json.dump(dict(rate=R,usedBytes=len(blob),format="PCM signed 12-bit mono, two samples per 3 bytes, least significant bits first",waves=D),open('bank/map.json','w'),indent=2)
with open('engine/Waves.inc','w') as f:
 print('enum Index { '+', '.join(D)+' };\ninline constexpr Wave waves[] = {',file=f)
 for k,x in D.items():print('    {%s, %s, %s, %.10f}, // %s'%(x['offset'],x['samples'],x['loopStart'] if x['loopStart']!=None else -1,x['hz'],k),file=f)
 print('};',file=f)
