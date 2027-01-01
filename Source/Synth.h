#pragma once
#include "Programs.h"
#include <vector>
namespace mk {
using Stereo=std::array<double,2>;
inline double limit(double x,double l=0,double h=1){return std::clamp(x,l,h);}
struct FX {
 std::vector<Stereo> buf;
 std::array<std::vector<double>,4> tank;
 double sr=48000,gate=0,phase=0,z[4]{};
 int pos=0,idx[4]{};
 void init(double fs){
    sr=fs;buf.assign(int(fs)+8,{});pos=0;gate=phase=0;
    for(int i=0;i<4;i++){tank[i].assign(int(fs*std::array<double,4>{.0311,.0377,.0433,.0503}[i])|1,0);idx[i]=0;z[i]=0;}
 }
 Stereo run(Stereo x,const State& p){
    phase+=tau/sr;if(phase>=tau*100)phase-=tau*100;
    auto read=[&](double t,int c){
        double d=t*sr;int i=int(d),k=pos-i;if(k<0)k+=int(buf.size());
        return buf[k][c]+(buf[k?k-1:int(buf.size())-1][c]-buf[k][c])*(d-i);
    };
    double y[4]{},sum=0;gate=std::max(gate*.9996,std::abs(x[0])+std::abs(x[1]));
    for(int i=0;i<4;i++){
        auto& v=tank[i][idx[i]];z[i]+=.45*(v-z[i]);sum+=(y[i]=z[i]);
    }
    for(int i=0;i<4;i++){
        tank[i][idx[i]]=x[i%2]*.38+.81*(sum*.5-y[i]);
        if(++idx[i]>=int(tank[i].size()))idx[i]=0;
    }
    for(int c=0;c<2;c++){
        double d=read(.001*p[172],1-c);
        buf[pos][c]=x[c]+.39*d;
        double wet=d*p[171]*.01;
        if(p[168])wet+=p[168]*.006*read(.014+.0024*std::sin(.37*phase+c*2.7),c);
        if(p[169])for(int j=0;j<3;j++)wet+=p[169]*.003*read(.018+.003*std::sin(phase*(.51+.08*j)+2.1*j+c),c);
        if(p[170])wet+=p[170]*.005*(read(.029+.004*std::sin(.18*phase+c*3),1-c)+read(.022+.002*std::sin(.27*phase+c*2),c));
        wet+=(y[c]+y[2+c])*p[173]*.012*(1-p[174]*.01*(1-limit(gate*14)));
        x[c]+=wet;
    }
    if(++pos>=int(buf.size()))pos=0;
    double mid=(x[0]+x[1])*.5;
    for(auto& v:x){
        v=.92*std::tanh((mid+(v-mid)*.01*p[181])*p[167]*.006);
        if(p[175]<3){double q=std::array<double,3>{128,2048,32768}[int(p[175])];v=std::round(v*q)/q;}
    }
    return x;
 }
};
struct Tone {
 Reader r{}; Motion m{};
 double phase=0,env=0,fe=0,z1=0,z2=0,inc=0,freq=0,amp=0,pan=0,g=0,damp=0,rel=0,frel=0;
 int start=0,w=-1;
};
struct Note {
 Tone tone[4]{};
 int key=-1,channel=1,tap=0;
 int64_t frame=0,off=-1,stamp=0;
 bool held=false;
 double vel=0,mem[4]{},split[3]{},colour[4]{1,1,1,1},filt[2][3]{};
};
struct Synth {
 const Rom& rom;
 VectorBank vectors;
 State p=program(48);
 Note notes[32]{};
 unsigned audible=15;
 FX fx;
 double sr=48000,bend[16]{},wheel[16]{};
 bool pedal[16]{};
 int64_t serial=0;
 explicit Synth(const Rom& r):rom(r),vectors(r,cardFor(r.table).corners){}
 void clearTails(){
    std::fill(fx.buf.begin(),fx.buf.end(),Stereo{});
    for(auto& line:fx.tank)std::fill(line.begin(),line.end(),0.);
    for(auto& sample:fx.z)sample=0;
    fx.gate=0;fx.phase=0;
 }
 void reset(){for(auto& n:notes)n.key=-1;for(int i=0;i<16;i++){pedal[i]=false;wheel[i]=bend[i]=0;}}
 void init(double fs){sr=fs;fx.init(fs);reset();}
 void down(int key,double vel,int ch){
    for(int tap=0;tap<(p[162]>0?4:1);tap++){
        Note* n=notes;
        for(auto& a:notes){
            if(a.key<0){n=&a;break;}
            if((a.off>=0&&n->off<0)||((a.off>=0)==(n->off>=0)&&a.stamp<n->stamp))n=&a;
        }
        *n=Note{};n->channel=ch;n->stamp=++serial;n->key=key;n->vel=vel;n->tap=tap;
        for(int i=0;i<(tap?1:4);i++){
            auto a=p.data()+40*i;auto& v=n->tone[i];
            if(key<a[6]||key>a[7]||std::round(vel*127)<a[14]||std::round(vel*127)>a[15])continue;
            v.w=tap?std::array<int,4>{0,harp,bell,voice}[tap]:int(a[0]);
            v.start=int((tap?tap*p[163]:a[5])*.001*sr);
            auto& m=v.m;
            if(!tap){
                if(a[32]>0&&rom.table[int(a[32])-1].loop>=0)m.target=int(a[32])-1;
                m.start=.04;m.duration=.001*a[33];m.mask=1u<<int(a[37]);
                if(a[31])m.bank=&vectors;
            }
            v.r.init(m,440,rom.table);
        }
    }
 }
 void up(int key,int ch){
    for(auto& n:notes)if(n.key==key&&ch==n.channel&&n.off<0){
        if(pedal[ch])n.held=true;else n.off=n.frame;
    }
 }
 void sustain(bool on,int ch){
    pedal[ch]=on;if(!on)for(auto& n:notes)if(n.channel==ch&&n.held&&n.off<0)n.off=n.frame;
 }
 void mod(Note& n,Tone& v,const float* a,double t,int i){
    double vib=std::sin(t*tau*.01*a[24]),lfo=std::sin(t*tau*.01*a[26]);
    if(rom.table==choirWaves){
        // Desynchronise the singers in a held chord. The depth controls
        // still turn these motions completely off at zero.
        double phase=n.key*.73+i*1.83;
        double breath=std::sin(t*tau*(.113+.017*i+.002*(n.key%7))+phase);
        double drift=std::sin(t*tau*(.071+.009*i)+phase*1.7);
        vib=(.72*vib*(.8+.2*breath)+.28*drift)*(1-std::exp(-t*5));
        lfo=.57*lfo+.43*breath;
    }
    double source[]={vib,lfo,wheel[n.channel],n.vel,(n.key-60.)/60.,v.fe};
    double dest[5]{};
    for(auto ptr:{a+28,static_cast<const float*>(p.data()+164)})dest[int(ptr[1])]+=source[int(ptr[0])]*ptr[2]*.01;
    double semi=n.key-69+p[182]+(n.tap?std::array<int,4>{0,7,12,4}[n.tap]:a[2]+a[3]*.01)
       +bend[n.channel]*p[178]+a[12]*std::exp(-t*4600/a[13])+vib*a[25]*.01+dest[0]*2;
    v.freq=440*std::exp2(semi/12);v.inc=22050*v.freq/(sr*rom.table[v.w].hz);
    v.r.cycles=v.freq/sr;
    auto& m=v.m;
    if(m.target>=0)v.r.step=22050*v.r.cycles/rom.table[m.target].hz;
    m.wander=.01*a[34];m.hz=.01*a[35];m.fault=a[36]*.01;
    // Fault is the upper-register setting. Keep bass notes more stable.
    if(rom.table==brokenWaves)m.fault*=limit(.25+(n.key-36)/64.,.25,1.);
    auto w=rom.table[v.w];
    if(m.wander>0&&w.loop>=0){
        const double a=tau*m.hz,span=(w.n-w.loop)*w.hz/22050*.375*m.wander;
        v.r.fixedOffset=span*(1-std::cos(a*t));
        v.r.offsetDelta=(span*(1-std::cos(a*(t+16/sr)))-v.r.fixedOffset)/16;
    }
    double x=p[176]*.01+dest[4],y=p[177]*.01,depth=a[38]?a[39]*.005:0;
    m.seconds=std::max(.1,a[38]*.1);
    m.path={{{x-depth,y-depth},{x+depth,y-depth},{x+depth,y+depth},{x-depth,y+depth}}};
    double hz=a[16]*std::exp2((a[18]*v.fe+p[179]+a[23]*.01*(n.key-60)+dest[1]*36)/12);
    v.g=std::tan(.5*tau*limit(hz/sr,.0002,.42));v.damp=1.6-.015*a[17];
    v.pan=limit((n.tap?(n.tap==1?-.52:.48):a[4]*.01)+dest[3],-1,1);
    double weave=p[160]==0?0:std::sin(t*tau*(.45+n.vel*2.6))*p[160]*.01;
    v.amp=(n.tap?p[162]*.006*std::pow(.7,n.tap-1):a[1]*.01)*(1-(1-n.vel)*p[183]*.01)
        *limit(1+lfo*a[27]*.01+dest[2],0,2)*(i==1?1+weave:i==2?1-weave:1);
    v.rel=std::exp(-6900/(sr*(n.tap?830:a[11])));v.frel=std::exp(-6900/(sr*a[22]));
 }
 Stereo tick(){
    Stereo out{};
    for(auto& n:notes)if(n.key>=0){
        Stereo attack{},body{};bool alive=false;
        for(int i=0;i<4;i++){
            auto& v=n.tone[i];if(v.w<0)continue;
            auto f=n.frame-v.start;if(f<0){alive=true;continue;}
            auto a=p.data()+40*i;double t=f/sr;
            bool ending=n.off>=0&&f>=n.off;
            if(!(f&15))mod(n,v,a,t,i);
            auto env=[&](double& e,double att,double dec,double sus,double rel){
                if(ending)e*=rel;
                else if(t*1000<att)e=std::min(1.,e+1000/(sr*att));
                else e+=(sus*.01-e)*std::min(1.,5600/(sr*dec));
            };
            env(v.env,n.tap?3:a[8],n.tap?610:a[9],n.tap?0:a[10],v.rel);
            env(v.fe,a[19],a[20],a[21],v.frel);
            if(ending&&v.env<.0001){v.w=-1;continue;}
            alive=true;
            double x=v.r.tick(rom,v.m,rom.table[v.w],v.phase,v.inc,t);
            double b=(v.z1+v.g*(x-v.z2))/(1+v.g*(v.g+v.damp));
            double low=v.z2+v.g*b;v.z1=2*b-v.z1;v.z2=2*low-v.z2;
            x=low*v.env*v.amp;
            if(!i&&t<.09&&p[161]){
                auto bands=Voice::bands(x,n.split);double sum=.000001;
                for(int j=0;j<4;j++)sum+=(n.mem[j]+=std::abs(bands[j]));
                for(int j=0;j<4;j++)n.colour[j]=.12+std::min(2.9,4*n.mem[j]/sum);
            }
            if(!(audible & (1u<<i)))continue;
            auto& bus=i?body:attack;
            bus[0]+=x*(1-v.pan);bus[1]+=x*(1+v.pan);
        }
        for(int c=0;c<2;c++){
            if(p[161]){auto bands=Voice::bands(body[c],n.filt[c]);for(int j=0;j<4;j++)body[c]+=.01*p[161]*(n.colour[j]-1)*bands[j];}
            out[c]+=attack[c]+body[c]*p[180]/60.;
        }
        n.frame++;if(!alive)n.key=-1;
    }
    return fx.run(out,p);
 }
};
}
