import numpy as np, scipy.signal as s, json,subprocess
def read(k):
 y=np.frombuffer(subprocess.check_output(['ffmpeg','-loglevel','error','-i','src/'+k+'.wav','-ac','1','-ar','44100','-f','f32le','-']),'<f4').astype(float)
 y/=max(abs(y)); y=y[max(0,np.argmax(abs(y)>.035)-180):]
 return y
if __name__=='__main__':
 for k in json.load(open('files.json')):
  y=read(k); u=y[4800:33000];f=abs(np.fft.rfft(u*np.hanning(len(u)),441000));i=s.find_peaks(f,distance=300)[0];print(k,len(y)/44100,np.round(i[np.argsort(-f[i])[:7]]/10,1),[round(np.std(y[j:j+4410]),3) for j in range(0,44000,4410)])
