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
 proc->setCurrentProgram(48);proc->keys.reset();proc->level=0;
 std::unique_ptr<AudioProcessorEditor> ui(proc->createEditor());
 auto img=ui->createComponentSnapshot(ui->getLocalBounds(),true,1.25f);
 File file=File::getCurrentWorkingDirectory().getChildFile("Muistikuva.png");
 file.deleteFile();FileOutputStream stream(file);
 return PNGImageFormat().writeImageToStream(img,stream)?0:5;
}
