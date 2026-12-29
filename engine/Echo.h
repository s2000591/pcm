#pragma once
#include "Voice.h"
#include <optional>
namespace pcm {
struct Tap {double time; int interval; double gain; Patch patch;};
// One fixed-size group per key press. Note-off travels with each event.
struct Echo {
    std::array<std::optional<Voice>,4> voices;
    std::array<int,4> delay{};
    int age=0,release=-1;
    Echo(const Rom& r,int note,double velocity,const std::array<Tap,4>& taps){
        for(int i=0;i<4;i++){
            const auto& t=taps[i];
            delay[i]=int(rate*std::clamp(t.time,0.,10.));
            if(t.gain>0)voices[i].emplace(r,t.patch,note+t.interval,velocity*t.gain);
        }
    }
    void noteOff(){if(release<0)release=age;}
    std::array<double,2> tick(){
        std::array<double,2> out{};
        for(int i=0;i<4;i++){
            if(!voices[i]||age<delay[i])continue;
            if(release>=0 && age-delay[i]==release)voices[i]->noteOff();
            auto s=voices[i]->tick();
            for(int j=0;j<2;j++)out[j]+=s[j];
        }
        ++age;return out;
    }
};
}
