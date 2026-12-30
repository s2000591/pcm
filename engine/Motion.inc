// Included inside namespace pcm. Build once per bank, outside audio rendering.
struct VectorBank {
    static constexpr int N=256;
    std::array<std::array<double,N>,4> table{};
    explicit VectorBank(const Rom& rom,std::array<int,4> sources={flute,vln,horn,voice}){
        for(int i=0;i<4;i++){
            int id=sources[i];
            if(id<0 || id>=int(std::size(waves)))throw std::invalid_argument("vector wave");
            auto w=rom.table[id];
            // Analyse five cycles with a Hann window. Align partial phases across corners.
            int len=std::min(w.n,int(5*22050/w.hz));
            int start=std::max(0,(w.loop>=0?w.loop:0)+(w.n-std::max(0,w.loop)-len)/2);
            auto& t=table[i];
            for(int h=1;h<=24 && h*w.hz<11025;++h){
                double re=0,im=0;
                for(int j=0;j<len;j++){
                    double a=tau*j*h*w.hz/22050;
                    double x=rom.get(w,start+j)*(.5-.5*std::cos(tau*j/(len-1)));
                    re+=x*std::cos(a);im+=x*std::sin(a);
                }
                double amp=std::hypot(re,im);
                for(int j=0;j<N;j++)t[j]+=amp*std::sin(tau*h*j/N);
            }
            double power=1e-12;
            for(double x:t)power+=x*x;
            for(double& x:t)x*=.21*std::sqrt(N/power);
        }
    }
    double at(double phase,double x,double y)const{
        double p=phase*N;
        int j=int(p);
        auto sample=[&](int i){
            auto& t=table[i];
            return t[j]+(p-j)*(t[(j+1)%N]-t[j]);
        };
        return (1-y)*((1-x)*sample(0)+x*sample(1))+y*((1-x)*sample(2)+x*sample(3));
    }
};
struct Point {double x,y;};
struct Motion {
    int target=-1;               // crossfade to a sustained wave
    double start=.12,duration=.8;
    double wander=0,hz=.3;       // continuous blend of period-spaced loop taps
    unsigned mask=0;             // XOR on local sample address only
    double fault=0;
    const VectorBank* bank=nullptr;
    double seconds=5;
    std::array<Point,4> path{{{0,0},{1,0},{1,1},{0,1}}};
};
struct Reader {
    double fixedOffset=-1,offsetDelta=0;
    double dest=0,step=0,phase=0,cycles=0;
    void init(const Motion& m,double frequency,const Wave* table=waves){
        cycles=frequency/rate;
        if(m.target>=0){
            if(m.target>=int(std::size(waves))||table[m.target].loop<0)
                throw std::invalid_argument("sustained target required");
            dest=table[m.target].loop;
            step=cycles*22050/table[m.target].hz;
        }
    }
    static double smooth(double u){
        u=std::clamp(u,0.,1.);return u*u*(3-2*u);
    }
    double tick(const Rom& r,const Motion& m,Wave w,double& pos,double inc,double t){
        if(m.bank){
            double s=t*4/std::max(.01,m.seconds);
            int i=int(std::fmod(s,4.));
            double f=smooth(s-std::floor(s));
            auto a=m.path[i],b=m.path[(i+1)%4];
            double v=m.bank->at(phase,std::clamp(a.x+(b.x-a.x)*f,0.,1.),
                                       std::clamp(a.y+(b.y-a.y)*f,0.,1.));
            phase+=cycles;phase-=std::floor(phase);return v;
        }
        double x=r.read(w,pos,inc);
        double p=std::max(0.,pos-inc);
        if(m.wander>0 && w.loop>=0 && p>=w.loop){
            double period=22050/w.hz;
            double span=(w.n-w.loop)/period;
            double d=fixedOffset>=0 ? fixedOffset : .5*(1-std::cos(tau*m.hz*t))*std::min(1.,m.wander)*span*.75;
            auto tap=[&](int k){
                double q=p+k*period;
                if(q>=w.n)q-=w.n-w.loop;
                if(q>=w.n)q=w.loop+std::fmod(q-w.loop,w.n-w.loop);
                return r.read(w,q,0);
            };
            double first=tap(int(d));
            x+=(first+(tap(int(d)+1)-first)*smooth(d-int(d))-x)
                *smooth((p-w.loop)/period)*smooth((w.n-p)/period);
        }
        if(fixedOffset>=0)fixedOffset=std::max(0.,fixedOffset+offsetDelta);
        if(m.mask && m.fault>0 && p<w.n){
            auto bit=[&](unsigned j){
                if(j>=unsigned(w.n))j=w.loop<0?w.n-1:w.loop;
                unsigned k=j^m.mask;
                return r.get(w,k<unsigned(w.n)?k:j);
            };
            unsigned j=unsigned(p);
            double z=bit(j)+(bit(j+1)-bit(j))*(p-j);
            x+=std::min(1.,m.fault)*(z-x);
        }
        if(m.target>=0 && t>=m.start){
            double y=r.read(r.table[m.target],dest,step);
            x+=(y-x)*smooth((t-m.start)/std::max(.001,m.duration));
        }
        return x;
    }
};
