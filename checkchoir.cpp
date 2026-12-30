#include "Source/Synth.h"
#include <iostream>
#include <memory>
#include <set>
#include <cstdlib>

static_assert(std::size(pcm::choirWaves)==128 && std::size(pcm::choirNames)==128);
static void require(bool ok,const char* why,int id){
    if(!ok){std::cerr<<why<<" at "<<id<<std::endl;std::exit(1);}
}
int main(){
    auto rom=std::make_unique<pcm::Rom>("bank/ROM04.bin",pcm::choirWaves);
    int end=0;
    for(int id=0;id<128;id++){
        auto w=rom->table[id];
        require(w.offset==end&&w.n>1&&w.n%2==0&&w.loop>=0&&w.loop<w.n-1&&w.hz>0,"layout",id);
        end+=w.n/2*3;
        require(end<=int(rom->data.size()),"bounds",id);
        double cycles=(w.n-w.loop)*w.hz/22050;
        require(std::abs(cycles-std::round(cycles))<1e-6,"loop tuning",id);
        double power=0,steps=0;
        for(int i=w.loop;i<w.n;i++){
            double x=rom->get(w,i);power+=x*x;
            if(i>w.loop)steps+=std::pow(x-rom->get(w,i-1),2);
        }
        require(power>1,"silent loop",id);
        auto jump=rom->get(w,w.loop)-rom->get(w,w.n-1);
        require(std::abs(jump)<1.5*std::sqrt(steps/(w.n-w.loop-1)),"loop seam",id);
        double phase=w.n-.5;
        auto y=rom->read(w,phase,.5);
        require(y==.5*(rom->get(w,w.n-1)+rom->get(w,w.loop))&&
                rom->read(w,phase,1)==rom->get(w,w.loop),"wrap interpolation",id);
    }
    mk::Synth s(*rom);
    std::set<std::string> seen;
    for(auto name:mk::choirPrograms)require(seen.insert(name).second,"duplicate",0);
    for(int fs:{44100,48000,96000}){
        for(int id=128;id<192;id++){
            s.init(fs);s.p=mk::program(id);
            for(int i=0;i<mk::count;i++){
                auto v=s.p[i];
                require(v==std::round(v)&&v>=mk::def(i).lo&&v<=mk::def(i).hi,"parameter range",id);
            }
            s.down(60,.85,0);
            double energy=0,peak=0;
            for(int t=0;t<fs;t++){
                for(double x:s.tick()){
                    require(std::isfinite(x)&&std::abs(x)<1,"invalid output",id);
                    energy+=x*x;peak=std::max(peak,std::abs(x));
                }
            }
            require(energy>1&&peak>.01,"silent preset",id);
            if(fs==48000)std::cout<<id<<" "<<peak<<" "<<std::sqrt(energy/(2*fs))<<" "<<mk::choirPrograms[id-128]<<std::endl;
        }
        std::cout<<fs<<" ROM 04 OK"<<std::endl;
    }
    // Chord, sustain, wheel, key release, pedal release and tail for each family.
    constexpr int fs=44100;
    for(int id:{128,136,144,152,160,168,176,184}){
        s.init(fs);s.p=mk::program(id);
        for(int key:{45,52,60,67})s.down(key,.79,0);
        s.sustain(true,0);
        double peak=0,energy=0,tail=0;
        for(int t=0;t<22*fs;t++){
            if(t==3*fs)for(int key:{45,52,60,67})s.up(key,0);
            if(t==5*fs)s.wheel[0]=.55;
            if(t==13*fs)s.sustain(false,0);
            for(double x:s.tick()){
                require(std::isfinite(x)&&std::abs(x)<1,"chord",id);
                peak=std::max(peak,std::abs(x));
                if(t>=12*fs&&t<13*fs)energy+=x*x;
                if(t>=21*fs)tail+=x*x;
            }
        }
        require(energy>1&&tail<.01,"sustain or release",id);
        std::cout<<"Chord "<<id<<" peak "<<peak<<" held RMS "<<std::sqrt(energy/(2*fs))<<" tail RMS "<<std::sqrt(tail/(2*fs))<<std::endl;
    }
}
