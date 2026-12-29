#include "engine/Echo.h"
#include <vector>
using namespace pcm;
Patch solo(int wave,double pan=0,double att=.015,double decay=0){
    return {"Solo",{{{wave,.62,0,pan,att,decay,.95}}}};
}
std::array<Tap,4> program(int id,bool on,const VectorBank& bank){
    std::array<Tap,4> taps{};
    taps[0]={0,0,1,solo(flute)};
    auto& p=taps[0].patch;
    if(id==0){
        p=solo(harp,0,.002);
        if(on){
            auto& m=p.layers[0].motion;
            m.target=voice;m.start=.04;m.duration=.36;
        }
    }else if(id==1){
        p=solo(vln,0,.19);
        if(on)p.layers[0].motion.wander=.85;
    }else if(id==2){
        p=patches[1];
        if(on){
            taps[1]={.47,7,.55,solo(harp,-.45,.002,.5)};
            taps[2]={.94,12,.37,solo(bell,.45,.002,.26)};
            taps[3]={1.41,4,.27,solo(voice,.1,.18,.7)};
        }
    }else if(id==3){
        p=solo(flute,0,.1);
        auto& m=p.layers[0].motion;
        m.bank=&bank;m.seconds=4.2;
        if(!on)m.path.fill({0,0});
    }else if(id==4){
        p=solo(tine,0,.003,1.15);
        auto& m=p.layers[0].motion;
        m.mask=32;m.fault=on?.36:0;
        p.cutoff=4300;
    }else{
        p=patches[5];p.layers[0].decay=0;
        auto& m=p.layers[0].motion;
        m.target=flute;m.start=.06;m.duration=.33;
        p.layers[1].motion.bank=&bank;
        p.layers[1].motion.seconds=6.4;
        p.layers[2].motion.wander=.56;
        taps[1]={.52,12,.22,solo(bell,.55,.005,.35)};
        taps[2]={1.04,7,.17,solo(voice,-.55,.29,.69)};
    }
    return taps;
}
int main(){
    Rom r("bank/Muistikuva.rom");VectorBank bank(r);
    for(int id=0;id<6;id++){
        std::vector<std::array<float,2>> out(int(rate*(id==5?14:11)));
        auto play=[&](double start,int key,double gate,bool on){
            Echo e(r,key,.82,program(id,on,bank));
            int first=int(start*rate);
            for(int j=first;j<(id<5&&start<5.5?int(5.5*rate):int(out.size()))&&j-first<int((gate+3)*rate);j++){
                if(j-first==int(rate*gate))e.noteOff();
                auto s=e.tick();
                for(int c=0;c<2;c++)out[j][c]+=float(s[c]*.35);
            }
        };
        if(id<5){
            for(int n=0;n<2;n++){
                double t=n*5.5;
                play(t,60,id==2?.59:4.48,n);
                if(id==0||id==4){play(t+1.25,67,2.7,n);play(t+2.5,64,1.65,n);}
                if(id==2)play(t+2.35,55,.6,n);
            }
        }else{
            int arp[]={55,60,64,60};
            for(int i=0;i<4;i++)play(i*1.1,arp[i],1.45,true);
            for(int k:{48,55,60,64})play(5.1,k,6.35,true);
        }
        std::ofstream f("motion"+std::to_string(id)+".f32",std::ios::binary);
        f.write(reinterpret_cast<const char*>(out.data()),out.size()*sizeof(out[0]));
        if(!f)return 1;
    }
}
