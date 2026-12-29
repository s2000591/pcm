#include "Source/Synth.h"
#include <iostream>
#include <memory>
int main(){
 auto rom=std::make_unique<pcm::Rom>("bank/ROM02.bin");
 mk::Synth s(*rom);
 for(auto fs:{44100,48000,96000}){
    s.init(fs);
    for(int id=0;id<64;id++){
        s.p=mk::program(id);
        for(int i=0;i<mk::count;i++)if(s.p[i]<mk::def(i).lo||s.p[i]>mk::def(i).hi)return 1;
        s.down(60,.85,0);s.down(67,.78,0);
        double energy=0;
        for(int j=0;j<fs*.72;j++){
            if(j==fs/2){s.up(60,0);s.up(67,0);}
            for(double x:s.tick()){if(!std::isfinite(x)||std::abs(x)>1)return 2;energy+=x*x;}
        }
        if(energy<.001){std::cerr<<id;return 3;}
        s.init(fs);
    }
    std::cout<<fs<<" OK"<<std::endl;
 }
}
