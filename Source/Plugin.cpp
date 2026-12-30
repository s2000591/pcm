#include <juce_audio_utils/juce_audio_utils.h>
#include "BinaryData.h"
#include "Synth.h"
using namespace juce;
class Memory final: public AudioProcessor {
public:
 pcm::Rom rom{BinaryData::ROM02_bin,BinaryData::ROM02_binSize};
 pcm::Rom euro{BinaryData::ROM03_bin,BinaryData::ROM03_binSize,pcm::euroWaves};
 pcm::Rom choir{BinaryData::ROM04_bin,BinaryData::ROM04_binSize,pcm::choirWaves};
 mk::Synth factory{rom},dance{euro},singers{choir};
 mk::Synth* active=nullptr;
 MidiKeyboardState keys;
 std::atomic<bool> panic{false};
 std::atomic<int> selected{48};
 std::atomic<float> level{0};
 std::array<AudioParameterInt*,mk::count> param{};
 Memory():AudioProcessor(BusesProperties().withOutput("Out",AudioChannelSet::stereo(),true)){
    auto values=mk::program(48);
    for(int i=0;i<mk::count;i++){
        auto s=mk::def(i);
        auto title=(i<160?"Tone "+String(i/40+1)+" ":"Master ")+String(s.title);
        if(i<160&&i%40>=16&&i%40<24)title="VCF "+title;
        addParameter(param[i]=new AudioParameterInt(ParameterID{"mk"+String(i),1},title,int(s.lo),int(s.hi),int(values[i])));
    }
 }
 const String getName() const override{return "Muistikuva";}
 bool acceptsMidi()const override{return true;}
 bool producesMidi()const override{return false;}
 bool isMidiEffect()const override{return false;}
 double getTailLengthSeconds()const override{return 12;}
 int getNumPrograms()override{return 192;}
 int getCurrentProgram()override{return selected.load();}
 const String getProgramName(int i)override{return isPositiveAndBelow(i,192)?String::fromUTF8(i<64?mk::presets[i].name:i<128?mk::euroPresets[i-64].name:mk::choirPrograms[i-128]):String();}
 void changeProgramName(int,const String&)override{}
 int value(int i)const{return param[i]->get();}
 void put(int i,int v){
    auto* a=param[i];a->setValueNotifyingHost(a->convertTo0to1(float(jlimit(int(mk::def(i).lo),int(mk::def(i).hi),v))));
 }
 void setCurrentProgram(int i)override{
    if(!isPositiveAndBelow(i,192))return;
    auto values=mk::program(i);for(int j=0;j<mk::count;j++)put(j,int(values[j]));selected=i;
 }
 void getStateInformation(MemoryBlock& b)override{
    MemoryOutputStream out(b,false);out.writeInt(0x4d4b3033);out.writeInt(selected);
    for(auto* a:param)out.writeInt(a->get());
 }
 void setStateInformation(const void* data,int bytes)override{
    if(bytes!=4*(mk::count+2))return;
    MemoryInputStream in(data,size_t(bytes),false);
    if(in.readInt()!=0x4d4b3033)return;
    int saved=jlimit(0,191,in.readInt());
    for(int j=0;j<mk::count;j++)put(j,in.readInt());
    selected=saved;
 }
 bool isBusesLayoutSupported(const BusesLayout& l)const override{return l.getMainOutputChannelSet()==AudioChannelSet::stereo();}
 void prepareToPlay(double fs,int)override{factory.init(fs);dance.init(fs);singers.init(fs);active=nullptr;keys.reset();}
 void releaseResources()override{factory.reset();dance.reset();singers.reset();}
 void processBlock(AudioBuffer<float>& b,MidiBuffer& midi)override{
    ScopedNoDenormals no;
    int id=selected.load();
    auto& synth=id>=128?singers:id>=64?dance:factory;
    if(active!=&synth){
        synth.reset();synth.clearTails();active=&synth;
    }
    if(panic.exchange(false))synth.reset();
    for(int i=0;i<mk::count;i++)synth.p[i]=float(value(i));
    int len=b.getNumSamples();keys.processNextMidiBuffer(midi,0,len,true);
    int pos=0;float peak=0;
    auto run=[&](int end){while(pos<end){
        auto y=synth.tick();
        for(int c=0;c<2;c++){b.setSample(c,pos,float(y[c]));peak=std::max(peak,float(std::abs(y[c])));}
        pos++;
    }};
    for(auto meta:midi){
        run(jlimit(0,len,meta.samplePosition));
        auto m=meta.getMessage();int c=m.getChannel()-1;
        if(!isPositiveAndBelow(c,16))continue;
        if(m.isNoteOn())synth.down(m.getNoteNumber(),m.getFloatVelocity(),c);
        else if(m.isNoteOff())synth.up(m.getNoteNumber(),c);
        else if(m.isPitchWheel())synth.bend[c]=(m.getPitchWheelValue()-8192)/8192.;
        else if(m.isControllerOfType(1))synth.wheel[c]=m.getControllerValue()/127.;
        else if(m.isControllerOfType(64))synth.sustain(m.getControllerValue()>=64,c);
        else if(m.isAllNotesOff()||m.isAllSoundOff())synth.reset();
    }
    run(len);midi.clear();level.store(std::max(peak,.94f*level.load()));
 }
 bool hasEditor()const override{return true;}
 AudioProcessorEditor* createEditor()override;
};
AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new Memory;}
#include "Panel.h"
AudioProcessorEditor* Memory::createEditor(){return new Panel(*this);}
#ifdef PANEL_TEST
#include "Probe.h"
#endif
