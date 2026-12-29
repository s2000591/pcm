#include "engine/Voice.h"
using namespace pcm;
int main(){
    Rom r("bank/Muistikuva.rom");
    for(auto w:waves)
        if(w.n<=0 || w.loop>=w.n || w.loop< -1 || w.offset<0 ||
           w.offset+3*((w.n+1)/2)>int(r.data.size()) || !(w.hz>0)) return 1;
    for(auto p:patches) for(int n:{24,60,96}){
        for(auto a:p.layers) if(a.wave>=int(std::size(waves)))return 2;
        Voice v(r,p,n,.85);
        p.weave=p.imprint=0;
        Voice dry(r,p,n,.85);
        double energy=0,delta=0;
        for(int i=0;i<96000;++i){
            if(i==72000){v.noteOff();dry.noteOff();}
            auto x=v.tick(),y=dry.tick();
            for(int j=0;j<2;++j){
                if(!std::isfinite(x[j]+y[j])) return 3;
                energy+=x[j]*x[j]; delta+=std::abs(x[j]-y[j]);
            }
        }
        if(energy<.001 || ((v.patch.weave || v.patch.imprint) && delta<.001))return 4;
    }
}
