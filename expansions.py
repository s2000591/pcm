"""Generate Muistikuva cards 05, 10 and 14. Python 3 + NumPy, no source recordings."""
from pathlib import Path
import json
import numpy as np

SR, SIZE, PRE, N = 22050, 524288, 400, 2304
families = {
    '05': ('Dream', 'Halo Chime|Silk Bell|Glass Key|Ice Tine|Cloud|Mist|Air Choir|Velvet|Dawn Brass|Star Horn|Pearl|Harp|Rotor|Sweep|Cinema|Horizon'),
    '10': ('World', 'Bone String|Hollow Rib|Reed Pipe|Peat Air|Stone Wire|Slate Box|Wind Bow|Gust|Dark Pipe|Shadow Reed|Glass Wire|Crystal Box|Copper Beak|Crane Throat|Wing String|Chitin'),
    '14': ('Broken', 'Felt Key|Lost Loop|String Desk|Bent Reel|Organ|Address|Choir|Sign Flip|Mallet|Bad Step|Drone|Ghost Page|Lead|Foldback|Warm Pad|Last Sector')
}
# Modal ratios of each instrument and its companion body, grouped in pairs.
modes = [
    [1,2.01,3.04,4.14,5.3,7.36], [1,1.51,2.08,2.82,4.29],
    [1,3,5,7,9], [1,2,2.97,4.92,7.01],
    [1,2.04,3.1,4.27,5.55], [1,2.69,4.12,6.83,9.12],
    [1,2,3,4,5,6,7,8,9,10,11], [1,2.01,3.02,4,5.02,6.98],
    [1,2,3,4,6], [1,1.5,2,3,4.5,5],
    [1,2,3.01,4.05,5.11,6.2], [1,2.34,4.33,6.77,9.55],
    [1,2,3,4,5,6,7], [1,1.97,3.04,4.07,5.1],
    [1,2,3,5,8,13], [1,2.91,4.38,6.1,8.22,11.21]
]

def render(card, family, j):
    g, alternate = divmod(family, 2)
    rng = np.random.default_rng(int(card)*10000+family*100+j)
    cycles = 20 + (family*5+3*j)%15
    hz = cycles*SR/N
    bins = np.zeros(N//2+1, complex)
    def tone(r, a, shift=0):
        k = round(r*cycles)+shift
        if 0 < k < N*0.42:
            bins[k] += a*np.exp(1j*rng.uniform(0,2*np.pi))
    def air(strength, centre):
        for k in range(cycles, min(740, cycles*18)):
            tone(k/cycles, strength*np.exp(-((k/cycles-centre)/2.3)**2))
    b = j/7
    if card == '05':
        # FM sidebands around a stable carrier. Bells use non-integer ratios.
        ratio = [1.414,2.71,2,3,1,1,2,1,1,2,2,3,1.5,1,1,2][family]
        strength = [.46,.33,.31,.35,.15,.11,.14,.12,.48,.43,.32,.28,.26,.23,.17,.13][family]
        tone(1,1)
        for k in range(1,10):
            for sign in (-1,1):
                r = abs(1+sign*ratio*k)
                if r > 1:
                    tone(r, strength*(.67+.55*b)*(.42+.24*b)**(k-1))
        if g == 0:
            tone(2.01+.12*b,.19)
            tone(5.4+.85*b,.13)
        if g in (2,3,6,7):
            air(.012 if g==3 else .004, 3.5+3*b)
            for k in range(2,8):
                tone(k,.36/k,(-1)**k*(1+alternate))
        if g in (4,5,6):
            for k in range(2,16):
                tone(k,(.4+b)*abs(np.sin(k*(.27+.11*j)))/k**.85)
    elif card == '10':
        for k,r in enumerate(modes[family]):
            weight = 1 if not k else (.32+.57*b)*(.6+.4*np.cos(k*(1.9+b)))/r**.56
            tone(r,weight)
            if g in (3,6,7) and k:
                tone(r,.3*weight,1 if k%2 else -1)
        if g in (1,3,6,7):
            air([.0,.019,0,.009,0,0,.014,.006][g]*(.45+b),3+alternate*3+b)
    else:
        power = [1.55,1.12,.93,1.65,2.1,1.8,.89,1.42][g]
        for k in range(1,19):
            formant = np.exp(-((k-(3+4*b))/1.4)**2)
            a = (1 if k==1 else (.54+b)*(1+(3 if g==3 else .55)*formant))/k**power
            tone(k,a)
            if g in (1,5,7) and k>1: tone(k,.36*a,1)
        if g==4: tone(3.71+.1*b,.24)
    x = np.fft.irfft(bins,n=N)
    x /= np.max(abs(x))
    if card=='14' and alternate:
        # Simulate damaged playback on a parallel path, always within this loop.
        i = np.arange(N)
        step = 3+j
        if g==0: bad=x[(i%(cycles+5*j+77))*3%N]
        if g==1: bad=x[(i+np.rint((2+j)*np.sin(2*np.pi*i/N)).astype(int))%N]
        if g==2: bad=x[(i^(1<<(j+1)))%N]
        if g==3: bad=x-np.sign(x)
        if g==4: bad=x[i//step*step]
        if g==5: bad=np.roll(x[::-1],171*j)*np.sin(2*np.pi*i/N)**4
        if g==6: bad=2*np.abs((x*(2+b*4)+1)%2-1)-1
        if g==7: bad=np.where((i//(32+step*8))%3,x,np.roll(x[::-1],499))
        x = .72*x+(.20+.27*b)*bad
    x -= x.mean()
    x /= np.std(x)
    seam = np.argmin(.05*abs(x)+4*abs(x-np.roll(x,1)))
    x = np.roll(x,-seam)
    t = np.arange(PRE)/SR
    # Short excitation outside the loop, matched to the continuation at PRE.
    strike = np.sin(2*np.pi*hz*(3.25+3*b+alternate)*t)
    breath = rng.standard_normal(PRE)
    noisy = card=='10' and g in (1,3,6,7)
    excite = (.55*breath if noisy else .53*strike+.07*breath)
    attack = x[-PRE:]+excite*(1-np.arange(PRE)/PRE)**3
    attack *= np.minimum(1,np.arange(PRE)/(155 if noisy else 19))
    return np.rint(1930*np.tanh(.27*np.r_[attack,x])).astype(int), hz

def generate(card, prefix, labels):
    blob, mapping, seen = bytearray(), {}, set()
    for family,label in enumerate(labels.split('|')):
        for j in range(8):
            name = label+' '+str(j+1)
            q,hz = render(card,family,j)
            note = 69+12*np.log2(hz/440)
            mapping[name] = dict(offset=len(blob),samples=len(q),root=round(note),
                tune=round(100*(round(note)-note)),hz=hz,loopStart=PRE,loopEndExclusive=len(q))
            a,b = (q & 4095).reshape(-1,2).T
            data = np.column_stack([a&255,(a>>8)|((b&15)<<4),b>>4]).astype('uint8').tobytes()
            seen.add(data)
            blob.extend(data)
    assert len(mapping)==len(seen)==128 and len(blob)<=SIZE
    Path('bank/ROM'+card+'.bin').write_bytes(blob+bytes(SIZE-len(blob)))
    Path('bank/map'+card+'.json').write_text(json.dumps(dict(rate=SR,usedBytes=len(blob),waves=mapping),
        indent=2)+'\n',encoding='utf8')
    with open('engine/'+prefix+'Waves.inc','w',encoding='utf8') as out:
        print('// Generated by expansions.py\ninline constexpr Wave '+prefix.lower()+'Waves[] = {',file=out)
        for name,w in mapping.items():
            print('    {%d, %d, %d, %.10f}, // %s'%(w['offset'],w['samples'],PRE,w['hz'],name),file=out)
        print('};\ninline constexpr const char* '+prefix.lower()+'Names[] = {',file=out)
        for name in mapping: print('    '+json.dumps(name)+',',file=out)
        print('};',file=out)
    print(card,len(mapping),len(blob))

if __name__=='__main__':
    for card,args in families.items(): generate(card,*args)
