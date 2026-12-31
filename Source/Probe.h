int probe(){
 ScopedJuceInitialiser_GUI gui;
 auto proc=std::make_unique<Memory>();
 proc->prepareToPlay(48000,512);
 proc->setCurrentProgram(48);proc->put(168,48);
 MemoryBlock state;proc->getStateInformation(state);proc->setCurrentProgram(7);
 proc->setStateInformation(state.getData(),int(state.getSize()));
 if(proc->value(168)!=48||proc->getCurrentProgram()!=48)return 2;
 AudioBuffer<float> data(2,512);MidiBuffer b;b.addEvent(MidiMessage::noteOn(1,60,0.8f),50);
 float peak=0;
 for(int k=0;k<120;k++){
    proc->processBlock(data,b);
    if(!k&&data.getMagnitude(0,50)!=0)return 3;
    peak=std::max(peak,data.getMagnitude(0,512));
 }
 if(!(peak>.0001f&&peak<1))return 4;
 // Exercise the real JUCE binary resources and a round trip across ROMs.
 if(proc->getNumPrograms()!=384)return 6;
 for(int program:{64,72,80,88,96,104,112,120,127,128,136,144,152,160,168,176,184,191,192,200,208,216,224,232,240,248,255,256,264,272,280,288,296,304,312,319,320,328,336,344,352,360,368,376,383,48,64,128}){
    proc->setCurrentProgram(program);
    proc->put(168,31);
    MemoryBlock saved;proc->getStateInformation(saved);
    proc->setCurrentProgram(program>=64?0:64);
    proc->setStateInformation(saved.getData(),int(saved.getSize()));
    if(proc->getCurrentProgram()!=program||proc->value(168)!=31)return 7;
    proc->prepareToPlay(48000,512);
    b.clear();b.addEvent(MidiMessage::noteOn(1,60,0.8f),50);
    peak=0;
    for(int k=0;k<50;k++){
        proc->processBlock(data,b);
        if(!k&&data.getMagnitude(0,50)!=0)return 8;
        peak=std::max(peak,data.getMagnitude(0,512));
    }
    if(!(peak>.0001f&&peak<1)||proc->active!=proc->engines[program/64])return 9;
 }
 proc->setCurrentProgram(192);proc->keys.reset();proc->level=0;
 std::unique_ptr<AudioProcessorEditor> ui(proc->createEditor());
 auto img=ui->createComponentSnapshot(ui->getLocalBounds(),true,1.25f);
 File file=File::getCurrentWorkingDirectory().getChildFile("Muistikuva.png");
 file.deleteFile();FileOutputStream stream(file);
 return PNGImageFormat().writeImageToStream(img,stream)?0:5;
}
