#include "Source/Synth.h"
#include <iostream>
#include <memory>
#include <set>

static_assert(std::size(pcm::euroWaves)==128 && std::size(pcm::euroNames)==128);
int main(){
    auto rom=std::make_unique<pcm::Rom>("bank/ROM03.bin",pcm::euroWaves);
    int end=0;
    for(const auto& w:pcm::euroWaves){
        if(w.offset!=end||w.n<=1||w.n%2||w.loop>=w.n||w.loop< -1||!(w.hz>0))return 1;
        end+=w.n/2*3;
        if(end>int(rom->data.size()))return 2;
        double power=0;
        for(int i=0;i<w.n;i++){auto a=rom->get(w,i);power+=a*a;}
        if(power<1)return 3;
        if(w.loop>=0){
            double phase=w.n;
            if(rom->read(w,phase,1)!=rom->get(w,w.loop))return 4;
        }
    }
    mk::Synth s(*rom);
    std::set<std::string> seen;
    for(const auto& v:mk::euroPresets)if(!seen.insert(v.name).second)return 5;
    for(int fs:{44100,48000,96000}){
        for(int id=64;id<128;id++){
            s.p=mk::program(id);
            for(int i=0;i<mk::count;i++){
                float value=s.p[i];
                if(value!=std::round(value)||value<mk::def(i).lo||value>mk::def(i).hi){
                    std::cerr<<id<<" illegal parameter "<<i<<" = "<<value<<std::endl;return 6;
                }
            }
            bool kit=id>=120;
            for(int k=0;k<(kit?4:1);k++){
                s.init(fs);
                int key=kit?60+k:id/8==9?48:60;
                s.down(key,.85,0);
                double energy=0,peak=0;
                for(int t=0;t<fs;t++){
                    if(t==fs*3/4)s.up(key,0);
                    for(double x:s.tick()){
                        if(!std::isfinite(x)||std::abs(x)>1)return 7;
                        energy+=x*x;peak=std::max(peak,std::abs(x));
                    }
                }
                if(fs==48000)std::cout<<id<<" "<<k<<" "<<peak<<" "<<std::sqrt(energy/(2*fs))<<" "<<mk::euroPresets[id-64].name<<std::endl;
                if(energy<.001||peak<.005){std::cerr<<"Silent "<<id<<" "<<k<<std::endl;return 8;}
            }
        }
        std::cout<<fs<<" Eurodance OK"<<std::endl;
    }
}
