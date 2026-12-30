"""MK-128 Eurodance cartridge. No input files. Python 3 + NumPy."""
import json
from pathlib import Path
import numpy as np

R = 22050
rng = np.random.default_rng(1994)
blob = bytearray()
waves = {}
sin, cos, exp = np.sin, np.cos, np.exp
tau = 2*np.pi

def add(name, x, hz, start=None):
    assert name not in waves and len(x)%2 == 0
    if start is None:
        x -= x.mean()
        x[-120:] *= np.linspace(1,0,120)**2
    else:
        x -= x[start:].mean()
    q = np.rint(x * (1802 / np.max(abs(x)))).astype(int)
    note = 69 + 12*np.log2(hz/440)
    waves[name] = dict(offset=len(blob),samples=len(q),root=round(note),
                       tune=round(100*(round(note)-note)),hz=hz,loopStart=start,
                       loopEndExclusive=len(q) if start is not None else None)
    a,b = (q & 4095).reshape(-1,2).T
    blob.extend(np.column_stack([a&255,(a>>8)|((b&15)<<4),b>>4]).astype('uint8').tobytes())

groups = [
 'Flyygeli HousePiano Kide Puu Lasivasara NeonPiano Saluuna Hopea Ivory Hammer Kuori Helmi Digipiano Kellot Vase Huopa',
 'Sub Drawbar Nokka Jalka Putki Klonk Quinto Positiivi Kumibasso Neliö Taajuus Kovakumi JunoHumu Kolo Porras Särö',
 'Messinki Torvet Paraati Kupari Raita Ruutu Radio Saha Orkesteri Tutti Kaikuisku Huuto Säde Kuuma Räpsäys Salama',
 'Soihtu Viilto Huilusaha Laseri Tappi Merisaha Leveä Kapea Kidepulssi Vihellys Kaksonen Synkka Jääpuikko Reuna Vinku Kajo',
 'Yöjuna Pouta Valssi Sumu Kuulas Satelliitti Terassi Aamu Hohde KuoroA KuoroU KuoroI Narut Katsomo Ranta Talvi',
 'Kipinä Laserharppu Tina Kaikuavain Plink Tähti Kello Pullo Siru Marimba Kitka Kimalle Kimalainen Tippa Vesi Sade',
]
# Append one exact periodic sustain, with a different transient before it.
for g, names in enumerate(groups):
    assert len(names.split()) == 16
    for j,name in enumerate(names.split()):
        n = (4100,1200,1800,1200,3600,1400)[g]
        period = 200 if g==1 else 100
        start = (3100,400,1000,400,400,800)[g]
        i = np.arange(n)
        u = np.minimum(i/start,1)
        p = tau*i/period
        decay = (1-u)**2
        noise = rng.normal(size=n)
        if g == 0:
            # Hammer, stretched string partials relaxing into a tuned sustain.
            x = .18*noise*exp(-i/55)*decay
            for h in range(1,27):
                gain = (1-.76*cos(h*(.55+.048*j)))/h**(.78+.14*(j%4))
                x += gain*(.42+1.7*exp(-i*h/2700)*decay)*sin(h*p+.12*h*j+.003*h*h*j*decay)
            if j>=8:
                x += .8*sin(p+.9*sin((j%5+2)*p)*(1+decay))
        if g == 1:
            if j<8:
                parts = (1,.44+.06*j,.10*j,.12*(j%4),0,.19*(j%3),0,.13*(j%2))
                x = sum(a*sin((k+1)*p) for k,a in enumerate(parts))
                x += decay*.57*sin((6+j)*p)
            else:
                x = np.tanh((1+j%4)*sin(p+.48*sin((j-7)*p+decay)))+.46*sin(2*p)
                x += .18*decay*noise
        if g == 2:
            x = sum(sin(h*(p-(.2+.06*j)*decay)+h*h*(.012*j)) *
                    (1+.9*sin(h*(j+1)))*(1+decay*h*.18)/h**.92 for h in range(1,25))
            x += noise*.19*decay
        if g == 3:
            width = .09+.025*j
            x = sum(sin(h*p+j*.007*h*h) *
                    (1 if j<6 else sin(np.pi*h*width) if j<12 else cos(h*j*.4))
                    / h**(.8+.09*(j%5)) for h in range(1,29))
            x += .46*sin(p+decay*(j%4)*sin(2*p))
        if g == 4:
            # Whole sideband cycles fit into the 3200-frame loop.
            q = tau*i/3200
            x = sum(sin(h*p+.28*cos(q*(1+h%3)+j)+j*h*h*.32) *
                    (.9/h**1.25+.36*exp(-((h-3-j%7)/1.8)**2)+
                     .13*exp(-((h-10-j%5)/2.4)**2)) for h in range(1,24))
        if g == 5:
            x = sin(p+(1+j%3)*(.32+decay)*sin((2+j%6)*p))
            x += .56*sin((2+j%4)*p)+.38*decay*sin((3.47+j/2)*p)
        add(name,x,R/period,start)

# Eight keyboard splits. MIDI 60..63 play at original rate in the kit patches.
kits = [
 ('Club', 'KSCH'),('Rave','KSCO'),('Talo','KSHP'),('Yö','KSTO'),
 ('Taputus','CCSS'),('Pelti','HHOO'),('Tomit','TTTP'),('Kone','PPFX')]
for b,(name,kinds) in enumerate(kits):
    for j,k in enumerate(kinds):
        n = dict(K=6900,S=4200,C=3800,H=1800,O=5600,P=2400,T=4000,F=6200,X=6300)[k]
        t = np.arange(n)/R
        noise = rng.normal(size=n)
        bright = np.diff(noise,prepend=0)
        def drop(f,amount,speed):
            return sin(tau*(f*t+amount*(1-exp(-speed*t))/speed))
        if k=='K':
            x = np.tanh((1.3+b*.47)*drop([52,48,59,46][b],186+26*b,65+9*b)*exp(-t*(12+2*b)))
            x += .21*bright*exp(-620*t)
        if k=='S':
            x = drop(162+17*b+9*j,125,94)*exp(-t*30)+(.37+.06*j)*noise*exp(-t*(18+2*b))
        if k=='C':
            burst = sum(exp(-420*np.maximum(0,t-a))*(t>=a) for a in [0,.009,.017,.027+j*.002])
            x = (noise-np.roll(noise,4))*(burst+.39*exp(-20*t))
        if k in 'HO':
            metal=sum(np.sign(sin(tau*t*f*(1+b*.009))) for f in [3130,4071,5583,6382,8081])
            x = (bright+.13*metal)*exp(-t*((72+22*j) if k=='H' else 12+j))
        if k=='T':
            x=drop(84+j*36+b*5,120,54)*exp(-t*18)+.08*noise*exp(-t*55)
        if k=='P':
            x=(sin(tau*(450+j*113)*t)+sin(tau*(1021+40*b)*t)+.19*noise)*exp(-t*(42+9*j))
        if k=='F':
            x=(.5*bright+sin(tau*(140*t+6300*t*t)))*(t/t[-1])**2
        if k=='X':
            x=drop(98,1700,13)*exp(-t*9)+.32*bright*exp(-14*t)
        add(name+str(j+1),x,440*2**(-9/12))

assert len(waves)==128 and len(blob)<=524288, len(blob)
Path('bank/ROM03.bin').write_bytes(blob+bytes(524288-len(blob)))
Path('bank/map03.json').write_text(json.dumps(dict(rate=R,usedBytes=len(blob),waves=waves),
                                              indent=2,ensure_ascii=False)+'\n',encoding='utf8')
with open('engine/EuroWaves.inc','w',encoding='utf8') as f:
    print('// Generated by eurodance.py\ninline constexpr Wave euroWaves[] = {',file=f)
    for name,w in waves.items():
        loop=w['loopStart'] if w['loopStart'] is not None else -1
        print('    {%d, %d, %d, %.10f}, // %s'%(w['offset'],w['samples'],loop,w['hz'],name),file=f)
    print('};\ninline constexpr const char* euroNames[]='+json.dumps(list(waves),ensure_ascii=False).replace('[','{').replace(']','}')+';',file=f)
print(len(waves),'waves,',len(blob),'bytes')
