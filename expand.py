# Reuse the original quantiser, first eleven waves and unpadded data.
from build import *
pitches=[220,58.3,441,219.6,219.4,220,233.2,233.3,440,349.5,65.2,527,58.4,1043]
for i,k in enumerate(json.load(open('extra.json'))):
    hz=pitches[i] if i<14 else 261.625565
    x=s.resample_poly(read(k),1,2)
    x=s.sosfilt(s.butter(2,32,fs=R,btype='high',output='sos'),x)
    n=12100 if i<14 else 5200
    x=x[:n].copy()
    if i<14 and k!='Xylo':
        # Crossfade to a pitch-matched loop.
        cycles=round(.21*hz)
        L=round(R*cycles/hz)
        w=1350
        L=min(range(L-28,L+29),key=lambda q:np.mean((x[-w:]-x[-w-q:-q])**2))
        hz=round(hz*L/R)*R/L
        x[-w:]+=np.sin(np.linspace(0,np.pi/2,w))**2*(x[-w-L:-L]-x[-w:])
    else:
        L=None
        x[-800:]*=np.cos(np.linspace(0,np.pi/2,800))**2
    add(k,x,hz,L)
families=['Vowel','Wire','Phase','Pulse','Pipe','Glass','Pluck','Alloy','Breath','Strike','Circuit','Water']
for g,name in enumerate(families):
    for j in range(8):
        n=600 if g<6 else 800
        u=np.arange(n)/n
        t=u*2*np.pi*(n//100)
        noise=np.random.randn(n)
        if g==0:x=sum(np.sin(t*h)*(.18/h+np.exp(-((h-j-2)/1.45)**2)+.55*np.exp(-((h-17+j)/2)**2)) for h in range(1,28))
        if g==1:x=np.sin(t+(1+j/3)*np.sin((2+j)*t))+.28*np.sin(2*t)
        if g==2:x=np.cos(2*np.pi*(t/(2*np.pi)%1)**(.3+.23*j))
        if g==3:x=np.tanh(5*(np.sin(t)-.119*j))
        if g==4:x=np.sin(t)+.5*np.sin((j+2)*t)+.19*np.sin((j+3)*t)
        if g==5:x=np.sin(t)+.6*np.sin((2.1666666666666665+j)*t)+.23*np.sin((4.3+j)*t)
        if g==6:x=sum(np.sin(h*t+.25*h)*np.exp(-u*(h*.22+j*.38+1))/h**.65 for h in range(1,23))
        if g==7:x=np.sin(t)+.5*np.sin((1.41+j/3)*t)+.27*np.sin(4.93*t)*np.exp(-3*u)
        if g==8:x=s.sosfilt(s.butter(2,[300+j*440,1250+j*650],fs=R,btype='band',output='sos'),noise)*np.sin(u*np.pi)
        if g==9:x=(noise*.39+np.sin(t*(1+j*.21)+4*np.sqrt(u)))*np.exp(-u*6)
        if g==10:x=np.sign(np.sin(t)+np.sin(t*(1.15+j*.11))*.95)*np.exp(-u*2)
        if g==11:x=np.sin(t*(.7+u*(.29+j*.08)))*np.sin(np.pi*u)**2
        if g>=6:x[-320:]*=np.linspace(1,0,320)
        add(name+str(j+1),x,220.5,n if g<6 else None)
print(len(blob),len(D))
assert len(blob)<=524288 and len(D)==128
Path('bank/ROM02.bin').write_bytes(blob+bytes(524288-len(blob)))
json.dump(dict(rate=R,usedBytes=len(blob),waves=D),open('bank/map02.json','w'),indent=2)
with open('engine/Waves.inc','w') as f:
 print('enum Index { '+', '.join(D)+' };\ninline constexpr Wave waves[] = {',file=f)
 for k,x in D.items():print('    {%s, %s, %s, %.10f}, // %s'%(x['offset'],x['samples'],x['loopStart'] if x['loopStart']!=None else -1,x['hz'],k),file=f)
 print('};\ninline constexpr const char* names[]={'+','.join(json.dumps(k) for k in D)+'};',file=f)
