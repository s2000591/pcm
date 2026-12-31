#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <string>
namespace pcm {
constexpr double rate=48000, tau=6.283185307179586;
struct Wave { int offset,n,loop; double hz; };
#include "Waves.inc"
#include "EuroWaves.inc"
#include "ChoirWaves.inc"
#include "DreamWaves.inc"
#include "WorldWaves.inc"
#include "BrokenWaves.inc"
struct Rom {
    std::array<unsigned char,524288> data{};
    const Wave* const table;
    Rom(const void* bytes,size_t size,const Wave* map=waves):table(map){if(size!=data.size())throw std::runtime_error("ROM size");std::copy_n(static_cast<const unsigned char*>(bytes),size,data.begin());}
    explicit Rom(const std::string& path,const Wave* map=waves):table(map){
        std::ifstream f(path,std::ios::binary);
        f.read(reinterpret_cast<char*>(data.data()),data.size());
        if(((map!=waves||f.gcount()!=131072) && f.gcount()!=524288)||f.peek()!=EOF)
            throw std::runtime_error("Expected a 128 or 512 KiB Muistikuva ROM");
    }
    double get(const Wave& w,int i)const{
        auto b=data.data()+w.offset+(i/2)*3;
        int n=(i&1)? (b[1]>>4)+16*b[2] : b[0]+256*(b[1]&15);
        return (n>=2048?n-4096:n)/2048.;
    }
    double read(const Wave& w,double& phase,double speed)const{
        if(phase>=w.n){
            if(w.loop<0)return 0;
            phase=w.loop+std::fmod(phase-w.loop,w.n-w.loop);
        }
        int i=int(phase);
        double a=get(w,i),b=i+1<w.n?get(w,i+1):w.loop>=0?get(w,w.loop):0;
        double v=a+(phase-i)*(b-a);phase+=speed;return v;
    }
};
#include "Motion.inc"
struct Layer {
    int wave=-1;
    double level=0,st=0,pan=0,attack=.005,decay=0,release=.6;
    Motion motion{};
};
struct Patch {
    const char* name;
    std::array<Layer,4> layers;
    double weave=0, imprint=0, cutoff=8000;
};
#include "Patches.inc"
struct Voice {
    const Rom& rom;
    Patch patch;
    struct Part {double phase=0,inc=0,env=0,fall=1,rel=1,att=1;};
    std::array<Part,4> parts{};
    std::array<Reader,4> readers{};
    double split[3]{},memory[4]{},colour[4]{1,1,1,1},filters[2][3]{},low[2]{};
    double speed,lp;
    int64_t frame=0;
    bool released=false;
    static constexpr int hold=4320;
    Voice(const Rom& r,Patch p,int note,double vel):rom(r),patch(p){
        double hz=440*std::exp2((std::clamp(note,0,127)-69)/12.);
        speed=(.45+2.6*vel)*tau/rate;
        lp=1-std::exp(-tau*p.cutoff*(.58+.42*vel)/rate);
        for(int i=0;i<4;i++){
            auto& a=patch.layers[i];if(a.wave<0)continue;
            auto& v=parts[i];
            a.level*=vel;
            v.inc=22050./rate*hz/rom.table[a.wave].hz*std::exp2(a.st/12.);
            readers[i].init(a.motion,hz*std::exp2(a.st/12.),rom.table);
            v.fall=a.decay>0?std::exp(-1./(rate*a.decay)):1;
            v.rel=std::exp(-5./(rate*a.release));
            v.att=1./std::max(1.,a.attack*rate);
        }
    }
    void noteOff(){released=true;}
    // Three parallel single-pole lowpasses. The four differences sum to the input.
    static std::array<double,4> bands(double x,double* z){
        constexpr double k[]={.04479,.14536,.40713};
        for(int j=0;j<3;j++)z[j]+=k[j]*(x-z[j]);
        return {z[0],z[1]-z[0],z[2]-z[1],x-z[2]};
    }
    std::array<double,2> tick(){
        double weave=patch.weave*std::tanh(3*std::sin(speed*frame));
        double attack[2]{},body[2]{};
        for(int i=0;i<4;i++){
            auto& a=patch.layers[i];if(a.wave<0)continue;
            auto& v=parts[i];
            if(released)v.env*=v.rel;
            else if(frame==0||frame<rate*a.attack)v.env=std::min(1.,v.env+v.att);
            else v.env*=v.fall;
            double x=readers[i].tick(rom,a.motion,rom.table[a.wave],v.phase,v.inc,frame/rate)*v.env;
            if(i==0 && frame<hold){
                auto b=bands(x,split);
                double sum=0;
                for(int j=0;j<4;j++){memory[j]+=std::abs(b[j]);sum+=memory[j];}
                if(sum>.001)for(int j=0;j<4;j++)
                    colour[j]=.12+std::min(2.9,4.*memory[j]/sum);
            }
            x*=a.level*(i==1?1.+weave:i==2?1.-weave:1.);
            double* y=i==0?attack:body;
            y[0]+=x*(1.-a.pan);y[1]+=x*(1.+a.pan);
        }
        for(int c=0;c<2;++c){
            auto b=bands(body[c],filters[c]);
            for(int j=0;j<4;j++)body[c]+=patch.imprint*(colour[j]-1.)*b[j];
            low[c]+=lp*(body[c]+attack[c]-low[c]);
        }
        ++frame;return {low[0],low[1]};
    }
};
}
