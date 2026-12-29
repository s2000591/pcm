import numpy as np,subprocess
from pathlib import Path
Path('mp3').mkdir(exist_ok=True)
subprocess.run(['./motion'],check=True)
for i in range(6):
    x=np.fromfile(f'motion{i}.f32',dtype='<f4').reshape(-1,2)
    assert np.isfinite(x).all()
    if i<5:
        a,b=np.split(x,2)
        assert np.max(abs(a-b))>.001
        print(i, np.std(b-a)/np.std(a))
    for part in np.split(x,2 if i<5 else 1):
        part[-9600:]*=np.linspace(1,0,9600)[:,None]
        part*=.083/np.sqrt(np.mean(part**2))
    x*=min(1,.79/np.max(abs(x)))
    subprocess.run(['ffmpeg','-loglevel','error','-y','-f','f32le','-ar','48000','-ac','2','-i','-','-b:a','320k',f'mp3/Muistikuva-02-{i:02}.mp3'],input=x.tobytes(),check=True)
