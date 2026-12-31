#include "Source/Synth.h"
#include <iostream>
#include <memory>
#include <set>
#include <cstdlib>

static_assert(mk::programCount==384);
static_assert(std::size(pcm::dreamWaves)==128 && std::size(pcm::dreamNames)==128);
static_assert(std::size(pcm::worldWaves)==128 && std::size(pcm::worldNames)==128);
static_assert(std::size(pcm::brokenWaves)==128 && std::size(pcm::brokenNames)==128);
void check(bool ok,const char* why,int id){
 if(!ok){std::cerr<<why<<" at "<<id<<std::endl;std::exit(1);}
}
int main(){
 std::set<std::string> seen,waveData;
 std::set<mk::State> states;
 for(int c=3;c<6;c++){
    const auto& card=mk::cards[c];
    auto rom=std::make_unique<pcm::Rom>(std::string("bank/ROM")+std::string(card.label,2)+".bin",card.table);
    int end=0;
    for(int i=0;i<128;i++){
        auto w=rom->table[i];
        check(w.offset==end&&w.n>1&&w.n%2==0&&w.loop>=0&&w.loop<w.n-1&&w.hz>0,"layout",i);
        end+=w.n/2*3;
        check(end<=int(rom->data.size()),"bounds",i);
        check(waveData.emplace(rom->data.begin()+w.offset,rom->data.begin()+end).second,"duplicate wave",i);
        double cycles=(w.n-w.loop)*w.hz/22050;
        check(std::abs(cycles-std::round(cycles))<1e-6,"loop tuning",i);
        double power=0,steps=0;
        for(int j=w.loop;j<w.n;j++){
            double x=rom->get(w,j);power+=x*x;
            if(j>w.loop)steps+=std::pow(x-rom->get(w,j-1),2);
        }
        check(power>1,"silent loop",i);
        auto jump=rom->get(w,w.loop)-rom->get(w,w.n-1);
        check(std::abs(jump)<1.5*std::sqrt(steps/(w.n-w.loop-1)),"loop seam",i);
    }
    mk::Synth synth(*rom);
    for(int id=c*64;id<(c+1)*64;id++){
        auto p=mk::program(id);
        check(seen.insert(mk::programName(id)).second&&states.insert(p).second,"duplicate program",id);
        for(int i=0;i<mk::count;i++)
            check(p[i]==std::round(p[i])&&p[i]>=mk::def(i).lo&&p[i]<=mk::def(i).hi,"parameter",id);
        if(c==3)check(p[0]<16&&p[1]>0&&p[10]==0&&p[31]==0&&p[161]>0,"bell",id);
        for(int fs:{44100,48000,96000}){
            synth.init(fs);synth.p=p;synth.down(60,.85,0);
            double energy=0;
            for(int t=0;t<fs;t++)for(double x:synth.tick()){
                check(std::isfinite(x)&&std::abs(x)<1,"output",id);energy+=x*x;
            }
            check(energy>1,"silence",id);
        }
        if(id%8==0){
            constexpr int fs=44100;
            synth.init(fs);synth.p=p;
            for(int key:{36,60,84})synth.down(key,.88,0);
            double held=0,tail=0;
            for(int t=0;t<13*fs;t++){
                if(t==6*fs)for(int key:{36,60,84})synth.up(key,0);
                for(double x:synth.tick()){
                    check(std::isfinite(x)&&std::abs(x)<1,"chord",id);
                    if(t>5*fs&&t<6*fs)held+=x*x;
                    if(t>=12*fs)tail+=x*x;
                }
            }
            check(tail<.01&&(c!=5||held>1),"release or ghosts",id);
        }
    }
    std::cout<<card.label<<" OK"<<std::endl;
 }
}
