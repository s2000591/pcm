#include "engine/Echo.h"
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
    VectorBank bank(r);
    for(int id=0;id<4;id++){
        auto p=patches[6];
        auto& m=p.layers[0].motion;
        if(id==0)m.target=voice;
        if(id==1)m.wander=1;
        if(id==2){m.bank=&bank;m.seconds=.27;}
        if(id==3){m.mask=1024;m.fault=.5;}
        Voice a(r,p,72,.8),b(r,patches[6],72,.8);
        double diff=0;
        for(int i=0;i<96000;i++){
            double x=a.tick()[0],y=b.tick()[0];
            if(!std::isfinite(x))return 5;
            diff+=std::abs(x-y);
        }
        if(diff<1)return 6;
    }
    std::array<Tap,4> taps{};
    taps[2]={.25,7,.5,patches[6]};
    Echo echo(r,60,1,taps);
    Voice ref(r,patches[6],67,.5);
    for(int i=0;i<48000;i++){
        if(i==1000)echo.noteOff();
        if(i==13000)ref.noteOff();
        if(echo.tick()!=(i<12000?std::array<double,2>{}:ref.tick()))return 7;
    }
}
