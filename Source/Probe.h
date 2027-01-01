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
 auto& panel=static_cast<Panel&>(*ui);
 auto capture=[&](String name){
    auto img=ui->createComponentSnapshot(ui->getLocalBounds(),true,1.25f);
    File file=File::getCurrentWorkingDirectory().getChildFile(name+".png");
    file.deleteFile();FileOutputStream stream(file);
    return PNGImageFormat().writeImageToStream(img,stream);
 };
 if(!capture("Muistikuva"))return 5;
 if(panel.browser.resultCount()!=384)return 10;
 panel.browser.step(-1);
 if(proc->getCurrentProgram()!=191)return 11;
 panel.browser.step(1);
 if(proc->getCurrentProgram()!=192)return 12;
 proc->put(1,11);panel.compare();panel.compare();
 if(proc->value(1)!=11)return 13;
 panel.solos=2;panel.monitor();if(proc->audible!=2)return 14;
 panel.mutes=2;panel.monitor();if(proc->audible!=0)return 15;
 proc->setCurrentProgram(48);panel.syncProgram();
 if(proc->audible!=15)return 16;
 panel.browse(false);
 if(!capture("Muistikuva-Browser"))return 17;
 panel.browser.setVisible(false);
 panel.keysVisible=false;panel.page=1;panel.layer=1;
 if(!capture("Muistikuva-Graphs"))return 18;
 for(int page=0;page<8;page++)for(int layer=0;layer<4;layer++){
    panel.page=page;panel.layer=layer;
    for(int i=0;i<8;i++)if(panel.idx(i)!=(page<5?layer*40+page*8+i:160+(page-5)*8+i))return 19;
 }
 proc->watch=1;
 b.clear();b.addEvent(MidiMessage::noteOn(1,60,0.8f),0);
 for(int i=0;i<60;i++)proc->processBlock(data,b);
 int first=proc->cursor.load();
 for(int i=0;i<35;i++)proc->processBlock(data,b);
 if(first<0||proc->cursor<0||proc->cursor==first)return 20;
 return 0;
}
