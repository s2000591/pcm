#include "engine/Voice.h"
#include <vector>
#include <iostream>
using namespace pcm;
int main(int argc,char** argv){
    if(argc!=4){std::cerr<<"render ROM index output.f32\n";return 1;}
    Rom r(argv[1]);int id=std::stoi(argv[2]);
    if(id<0||id>8)return 2;
    Patch p=patches[id<7?id:id-4];
    std::vector<std::array<float,2>> out(size_t(rate*(id==6?3.5:12.5)));
    auto play=[&](int n,double start,double gate,double vel){
        Voice v(r,p,n,vel);
        size_t t=size_t(rate*start);
        for(int i=0;t<out.size()&&i<rate*(gate+1.6);++i,++t){
            if(i==int(rate*gate))v.noteOff();
            auto x=v.tick();
            for(int j=0;j<2;++j)out[t][j]+=float(.25*x[j]);
        }
    };
    if(id==6)play(72,0,3,1);
    else if(id>6){
        auto original=p;p.weave=p.imprint=0;play(60,0,4.7,.85);
        p=original;if(id==7)p.imprint=0;play(60,6,4.7,.85);
    }else{
        play(60,.12,2.1,.84);
        play(55,3,.94,.76);play(60,3.8,.94,.82);play(64,4.6,.94,.88);play(60,5.4,1.3,.73);
        for(int n:{48,55,60,64})play(n,7.35,3.25,.67);
    }
    std::ofstream file(argv[3],std::ios::binary);
    for(auto x:out)file.write(reinterpret_cast<const char*>(x.data()),2*sizeof(float));
    return file?0:3;
}
