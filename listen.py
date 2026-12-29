from read import *
from pathlib import Path
Path("mp3").mkdir(exist_ok=True)
F=48000
def render(i):
 path='out'+str(i)+'.f32'
 subprocess.run(['./render','bank/Muistikuva.rom',str(i),path],check=True)
 a=np.fromfile(path,dtype='<f4').reshape(-1,2).astype(float)
 assert np.isfinite(a).all() and np.max(abs(a))>.01
 return a
def level(x,target=.1):
 return x*(target/np.sqrt(np.mean(x*x)))
def wet(x,i):
 rng=np.random.default_rng(108)
 y=x.copy();t=np.arange(len(x))/F
 for c in range(2):
  d=.015+.0025*np.sin(t*2*np.pi*.37+c*2.7)
  a=np.interp((t-d)*F,np.arange(len(t)),x[:,1-c],left=0)
  y[:,c]+=a*.25
  q=np.arange(100000)/F
  h=s.sosfilt(s.butter(2,[290,6300],fs=F,btype='bandpass',output='sos'),rng.normal(size=len(q))*np.exp(-q*3.6))
  h[:1680]=0;h/=np.linalg.norm(h)
  y[:,c]+=s.fftconvolve(h,x.mean(axis=1))[:len(t)]*(.13 if i==1 else .27)
 return y
def save(i,y):
 y=level(y,.087)
 y*=min(1,.79/np.max(abs(y)))
 y[-12000:]*=np.linspace(1,0,12000)[:,None]
 print(i,len(y)/F,np.round(20*np.log10(np.max(abs(y))),2),np.round(10*np.log10(np.mean(y*y)),2))
 subprocess.run(['ffmpeg','-y','-loglevel','error','-f','f32le','-ar','48000','-ac','2','-i','-','-b:a','320k','-c:a','libmp3lame','mp3/Muistikuva-01-%02d.mp3'%i],input=y.astype('<f4').tobytes(),check=True)
for i in range(6):save(i,wet(render(i),i))
for i in (7,8):
 a=render(i)
 save(i-1,np.vstack([level(a[:6*F]),level(a[6*F:])]))
a=np.repeat(s.resample_poly(read('flute'),160,147)[:3*F,None],2,axis=1)
a[-4800:]*=np.linspace(1,0,4800)[:,None]
save(8,np.vstack([level(a),np.zeros((F,2)),level(render(6))]))
