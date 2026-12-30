#pragma once
struct Panel final:AudioProcessorEditor,private Timer {
 using R=Rectangle<float>;
 Memory& p;
 int layer=0,page=0,drag=-1,initial=0,note=-1,prev=-1;
 float zoom=1;
 Image plate{Image::RGB,1240,680,true};
 static constexpr int ice=0xe0e4e6,pink=0xf16a94,teal=0x65ded4,ink=0x17342b;
 static Colour col(int c){return Colour(0xff000000u|unsigned(c));}
 static Font face(float h,bool bold=true,bool mono=false){
    return Font(FontOptions(mono?Font::getDefaultMonospacedFontName():Font::getDefaultSansSerifFontName(),h,bold?Font::bold:Font::plain));
 }
 static void label(Graphics& g,String s,float x,float y,float w,float h,int c=ice,float size=16,bool mono=false,int align=Justification::centred){
    g.setColour(col(c));g.setFont(face(size,true,mono));
    g.drawFittedText(s,R(x,y,w,h).toNearestInt(),Justification(align),1,.7f);
 }
 static void box(Graphics& g,R r,int c,float round=0){
    g.setColour(col(c));g.fillRoundedRectangle(r,round);
 }
 static void grad(Graphics& g,R r,int a,int b,float round=0,bool horiz=false){
    g.setGradientFill(ColourGradient(col(a),r.getX(),r.getY(),col(b),horiz?r.getRight():r.getX(),horiz?r.getY():r.getBottom(),false));
    g.fillRoundedRectangle(r,round);
 }
 static void disk(Graphics& g,float x,float y,float r,int a,int b){
    g.setGradientFill(ColourGradient(col(a),x-r*.36f,y-r*.6f,col(b),x+r*.5f,y+r*.9f,true));
    g.fillEllipse(x-r,y-r,2*r,2*r);
 }
 static void led(Graphics& g,float x,float y,int c,bool lit){
    disk(g,x,y,5,0x0b0c0e,0x555662);
    if(lit){g.setColour(col(c).withAlpha(.16f));g.fillEllipse(x-8,y-8,16,16);}
    disk(g,x,y,3.8f,lit?0xffffff:0x57585b,lit?c:0x12151c);
 }
 static void keycap(Graphics& g,R r,String s,bool on,int colour=teal,float font=17){
    grad(g,r.expanded(2),0x080a0e,0x555862,5);
    box(g,r,0x0e1016,4);
    auto top=r.reduced(2,2).withTrimmedBottom(on?1.f:4.f).translated(0,on?2.f:0.f);
    grad(g,top,on?(colour==pink?0x904360:0x36726f):0x555864,on?(colour==pink?0x642e46:0x234444):0x31343f,3);
    box(g,top.withHeight(1).reduced(3,0),on?colour:0x7d8089);
    label(g,s,top.getX(),top.getY()+1,top.getWidth(),top.getHeight(),on?0xffffff:ice,font);
 }
 static void screw(Graphics& g,float x,float y){
    disk(g,x,y,7,0x06080c,0x626471);disk(g,x,y,5,0x747684,0x1b1d22);
    g.setColour(col(0x121417));g.drawLine(x-3,y-2,x+3,y+2,1.8);g.drawLine(x-2,y+3,x+2,y-3,1.8);
 }
 void base(){
    Graphics g(plate);
    grad(g,{0,0,1240,680},0x383c46,0x181a21);
    Random rng(1979);
    for(int y=0;y<680;y++){
        g.setColour(Colours::white.withAlpha(rng.nextFloat()*.019f));g.drawHorizontalLine(y,0,1240);
    }
    for(int i=0;i<85000;i++){
        g.setColour((i%2?Colours::white:Colours::black).withAlpha(.043f));g.fillRect(rng.nextInt(1240),rng.nextInt(680),1,1);
    }
    for(float x:{0.f,1217.f}){
        grad(g,{x,0,23,680},0x15151c,0x090b0f,2,true);
        grad(g,{x+3,1,16,678},0x565866,0x262831,3,true);
        for(float y:{24.f,460.f})screw(g,x?1200:40,y);
    }
    box(g,{23,1,1194,2},0x626670);
    box(g,{54,22,248,3},pink);box(g,{54,27,178,2},0xdb88a7);
    g.setFont(face(40).italicised());g.setColour(col(0xf0f0ea));g.drawFittedText("MUISTIKUVA",51,35,255,48,Justification::centredLeft,1);
    label(g,"PCM  VECTOR  SYNTHESIZER",54,83,247,20,ice,16,false,Justification::centredLeft);
    label(g,"MK-128",54,110,99,30,pink,24,false,Justification::centredLeft);
    for(int i=0;i<13;i++)grad(g,{167.f+i*10,117,6,14},0x080a11,0x1d1f24,2);
    for(int i=0;i<4;i++)label(g,"TONE "+String(i+1),52+i*65,159,57,20,ice,14);
    grad(g,{321,20,479,132},0x15161d,0x666a73,9);
    box(g,{324,23,473,126},0x141820,7);
    label(g,"PROGRAM",330,158,90,20,ice,15);
    box(g,{424,168,590,1},0x6a6e78);
    label(g,"BANK SELECT",821,18,195,20,ice,15);
    label(g,"VECTOR CONTROL",1036,19,151,20,teal,15);
    disk(g,1112,128,79,0x090b11,0x656773);
    disk(g,1112,128,76,0x090b0d,0x32353e);
    for(int r=68;r>=16;r-=9){
        g.setColour(col(0x12151b));g.drawEllipse(1112-r,128-r,2*r,2*r,5);
        g.setColour(col(0x353942));g.drawEllipse(1112-r,129-r,2*r,2*r,1);
    }
    box(g,{24,237,1192,2},0x11131b);box(g,{24,239,1192,1},0x555963);
    for(int i=0;i<8;i++){
        float x=119+i*143;
        for(int k=0;k<=30;k++){
            float a=float((k-15)*pcm::tau/40),u=std::sin(a),v=-std::cos(a);
            float r=k%5?45:49;
            g.setColour(col(k%5?0x868893:ice));g.drawLine(x+u*41,385+v*41,x+u*r,385+v*r,k%5?1:2);
        }
        disk(g,x+3,390,39,0x171820,0x101117);
        disk(g,x,385,37,0x646976,0x0c0e14);
        for(int k=0;k<52;k++){
            float a=float(k*pcm::tau/52),u=std::sin(a),v=-std::cos(a);
            g.setColour(col(0x0c0e13));g.drawLine(x+u*30,385+v*30,x+u*36,385+v*36,1.8);
        }
        disk(g,x,385,31,0x757983,0x141620);disk(g,x,385,29,0x41444e,0x24262e);
        disk(g,x,385,26,0x363841,0x191b22);
    }
    grad(g,{23,476,1194,10},0x090a0d,0x42454e);
    box(g,{23,486,1194,194},0x111319);
    grad(g,{24,486,144,193},0x31343b,0x15171d);
    label(g,"OUTPUT",34,494,122,22,ice,15);
    label(g,"ATTIC",38,587,116,29,ice,23);label(g,"W O R K S H O P",39,613,114,20,ice,13);
    label(g,"v0.5.0",33,638,126,22,0xa9aeb6,14,true);
 }
 Panel(Memory& processor):AudioProcessorEditor(processor),p(processor){
    setOpaque(true);base();setResizable(true,true);setResizeLimits(930,510,1860,1020);
    if(auto* c=getConstrainer())c->setFixedAspectRatio(1240./680);
    setSize(1240,680);startTimerHz(24);
 }
 ~Panel()override{release();}
 int idx(int i)const{return page<5?40*layer+8*page+i:160+8*(page-5)+i;}
 int cartridge()const{return p.selected.load()/64;}
 bool euro()const{return cartridge()==1;}
 bool choir()const{return cartridge()==2;}
 const char* waveName(int i)const{return choir()?pcm::choirNames[i]:euro()?pcm::euroNames[i]:pcm::names[i];}
 bool looped(int i)const{return (choir()?pcm::choirWaves[i]:euro()?pcm::euroWaves[i]:pcm::waves[i]).loop>=0;}
 String display(int j){
    int v=p.value(j),k=j<160?j%40:j-120;
    if(k==0)return String::fromUTF8(waveName(v));
    if(k==32)return v?String::fromUTF8(waveName(v-1)):String("Off");
    if(k==31)return v?"On":"Off";
    if(k==28||k==44)return String(std::array<const char*,6>{"LFO 1","LFO 2","Wheel","Velocity","Key","Filter env"}[v]);
    if(k==29||k==45)return String(std::array<const char*,5>{"Pitch","Filter","Level","Pan","Vector X"}[v]);
    if(k==55)return String(std::array<const char*,4>{"8 bit","12 bit","16 bit","Clean"}[v]);
    if(k==16)return String(v)+" Hz";
    if(k==24||k==26||k==35)return String(v*.01,2)+" Hz";
    if(k==38)return v?String(v*.1,1)+" s":String("Manual");
    if(k==6||k==7)return MidiMessage::getMidiNoteName(v,true,true,4);
    return String(v);
 }
 void paint(Graphics& g)override{
    g.addTransform(AffineTransform::scale(zoom));g.drawImageAt(plate,0,0);
    label(g,choir()?"A":euro()?"PN":"FL",1031,48,27,20);label(g,choir()?"E":euro()?"LD":"VN",1166,48,27,20);
    label(g,choir()?"O":euro()?"BR":"HN",1031,192,27,20);label(g,choir()?"I":euro()?"AH":"VO",1166,192,27,20);
    int program=p.selected.load(),id=program%64;
    keycap(g,{431,154,117,25},"ROM 02  FACTORY",program<64,teal,13);
    keycap(g,{555,154,131,25},"ROM 03  EURODANCE",program>=64&&program<128,pink,13);
    keycap(g,{693,154,113,25},"ROM 04  KUORO",program>=128,teal,13);
    grad(g,{337,34,446,104},0x739c81,0xaacfa3,3);
    for(int y=35;y<138;y+=3){g.setColour(Colours::black.withAlpha(.054f));g.drawHorizontalLine(y,337,783);}
    grad(g,{338,34,444,4},0x405e4e,0x769980);
    String code=String::charToString('A'+id/8)+"0"+String(id%8+1);
    label(g,code+" "+p.getProgramName(program).toUpperCase(),350,41,306,30,ink,25,true,Justification::centredLeft);
    label(g,String::fromUTF8(program>=128?mk::choirBanks[id/8]:program>=64?mk::euroBanks[id/8]:mk::bankNames[id/8]),647,44,124,23,ink,17,true,Justification::centredRight);
    box(g,{350,74,418,1},ink);
    for(int i=0;i<4;i++){
        int j=i*40;float x=350+211*(i%2),y=79+(i/2)*26;
        if(layer==i)box(g,{x,y,203,24},ink,1);
        String s=String(i+1)+" "+(p.value(j+31)?String("VECTOR"):display(j)).toUpperCase();
        label(g,s,x+5,y,153,23,i==layer?0xa9d6a5:ink,17,true,Justification::centredLeft);
        label(g,String(p.value(j+1)),x+150,y,47,23,i==layer?0xa9d6a5:ink,16,true);
        keycap(g,{52.f+i*65,185,55,39},String(i+1),layer==i,pink);
    }
    for(int i=0;i<8;i++){
        keycap(g,{821.f+i%4*51,46.f+i/4*54,42,42},String::charToString('A'+i),id/8==i,pink);
        keycap(g,{332.f+i*86,185,75,39},"0"+String(i+1),id%8==i);
        static const char* tabs[]={"WAVE","ENV","FILTER","MOD","MOTION","MASTER","EFFECTS","SYSTEM"};
        float x=119+i*143;
        keycap(g,{x-62,255,124,37},tabs[i],page==i,page<5?pink:teal,16);
        int j=idx(i);auto s=mk::def(j);
        label(g,s.title,x-65,301,130,23,ice,18);
        float a=float(((p.value(j)-s.lo)/(s.hi-s.lo)-.5)*pcm::tau*.75);
        g.setColour(col(i==7&&page==5?pink:0xf8f2de));g.drawLine(x+std::sin(a)*14,385-std::cos(a)*14,x+std::sin(a)*30,385-std::cos(a)*30,3.3);
        box(g,{x-58,433,116,29},0x0e141b,4);
        label(g,display(j),x-56,434,112,26,teal,17,true);
    }
    float x=1112+(p.value(176)-50)*.85f,y=128+(p.value(177)-50)*.85f;
    g.setColour(col(0x14171c));g.drawLine(1112,128,x,y,16);g.setColour(col(0xabafb4));g.drawLine(1112,128,x,y,9);
    disk(g,x+3,y+6,21,0x111318,0x06070a);disk(g,x,y,21,0x858995,0x101219);disk(g,x,y,17,0x4d5260,0x191b22);
    disk(g,x,y,5,0xb7faf2,0x349b96);
    for(int i=0;i<10;i++)led(g,43+i*11.7f,534,i>7?pink:teal,p.level.load()>.003*std::pow(1.81,i));
    keycap(g,{48,552,94,28},"PANIC",false,pink,14);
    keyboard(g);
    if(program>=120&&program<128){
        for(int i=0;i<4;i++){
            // Mark MIDI 60, 61, 62 and 63 on the on-screen keyboard.
            float x=170+(14.5f+.5f*i)*step;
            led(g,x,i%2?573.f:618.f,teal,true);
        }
    }
 }
 static constexpr float step=1044.f/36;
 int white(int i)const{return 36+12*(i/7)+std::array<int,7>{0,2,4,5,7,9,11}[i%7];}
 int hit(float x,float y)const{
    if(x<170||x>=1214||y<490||y>678)return -1;
    float f=(x-170)/step;int k=int(f+.5);
    if(y<600&&k>0&&k<36&&std::abs(f-k)<.31&&white(k)-white(k-1)==2)return white(k)-1;
    return white(int(f));
 }
 bool active(int key)const{return p.keys.isNoteOnForChannels(65535,key);}
 void keyboard(Graphics& g){
    for(int i=0;i<36;i++){
        float x=170+i*step;
        bool on=active(white(i));
        grad(g,{x,490,step-1,186},0x736f6d,0xb3ada2,3);
        grad(g,{x,490,step-1,on?184.f:177.f},on?0x4c958f:0xb6b6b9,on?0x99e2d6:0xf8f5ed,3);
        box(g,{x+1,495,1,169},0xe4e3df);
        grad(g,{x,490,step-1,18},0x747376,on?0x4c958f:0xbdbdbf);
        if(!on)box(g,{x+2,664,step-5,2},0xfffef7,1);
        if(i%7==0)label(g,"C"+String(2+i/7),x,640,step,20,0x64666a,13);
    }
    for(int i=1;i<36;i++)if(white(i)-white(i-1)==2){
        float x=170+i*step;bool on=active(white(i)-1);
        for(int j=0;j<6;j++){g.setColour(Colours::black.withAlpha(.073f));g.fillRoundedRectangle(x-9-j*.42f,489,19+j*1.6f,112+j*1.3f,3);}
        grad(g,{x-9,489,18,111},0x12141a,0x08090c,3);
        grad(g,{x-7,491,14,on?105.f:98.f},0x0b0d12,on?0x3eaaa1:0x363841,2);
        box(g,{x-7,494,1,92},0x4b4d55);
        box(g,{x-6,on?595.f:588.f,12,1},0x74757b);
    }
    grad(g,{170,485,1044,6},0x07080b,0x22242a);
 }
 void resized()override{zoom=getWidth()/1240.f;}
 void timerCallback()override{
    int sum=layer*8+page+int(p.selected)*64;
    for(int i=0;i<mk::count;i++)sum+=p.value(i)*(i+1);
    if(prev!=sum){prev=sum;repaint();}
    else repaint(0,int(485*zoom),getWidth(),getHeight());
 }
 void silence(){if(note>=0)p.keys.noteOff(1,note,0);note=-1;}
 void play(float x,float y){
    int k=hit(x,y);if(k==note)return;silence();note=k;
    if(k>=0)p.keys.noteOn(1,k,float(mk::limit((y-450)/217,.35,1)));
 }
 void release(){
    silence();
    if(drag>=0)p.param[drag]->endChangeGesture();
    if(drag==-2)for(int j:{176,177})p.param[j]->endChangeGesture();
    drag=-1;
 }
 void set(int j,int v){p.param[j]->beginChangeGesture();p.put(j,v);p.param[j]->endChangeGesture();repaint();}
 void popup(int j){
    PopupMenu menu;
    int start=j%40==32?1:0;
    if(start)menu.addItem(1,"Off");
    for(int group=0;group<8;group++){
        PopupMenu m;
        for(int i=group*16;i<(group+1)*16;i++)if(!start||looped(i))
           m.addItem(i+start+1,String::fromUTF8(waveName(i)),true,p.value(j)==i+start);
        if(m.getNumItems())menu.addSubMenu(String::fromUTF8(waveName(16*group))+" ... "+String::fromUTF8(waveName(16*group+15)),m);
    }
    menu.showMenuAsync(PopupMenu::Options().withTargetComponent(this),[safe=Component::SafePointer<Panel>(this),j](int v){if(safe&&v)safe->set(j,v-1);});
 }
 void mouseDown(const MouseEvent& e)override{
    release();float x=e.position.x/zoom,y=e.position.y/zoom;
    if(y>=486){if(x<167){if(y>549&&y<583){p.keys.allNotesOff(0);p.panic=true;}}else{drag=-3;play(x,y);}return;}
    if(x>1030&&x<1195&&y>40&&y<218){drag=-2;for(int j:{176,177})p.param[j]->beginChangeGesture();mouseDrag(e);return;}
    if(y>=152&&y<181&&x>=431&&x<806){
        int next=x<551?0:x<690?1:2;
        if(next!=cartridge())p.setCurrentProgram(next?next*64:48);
        repaint();return;
    }
    if(x>=821&&x<1025&&y>=42&&y<151)p.setCurrentProgram(cartridge()*64+(int((x-821)/51)+(y>=96?4:0))*8+p.selected%8);
    if(y>=181&&y<229){
        if(x>=50&&x<310)layer=int((x-50)/65);
        if(x>=330&&x<1018)p.setCurrentProgram((p.selected/8)*8+int((x-330)/86));
    }
    if(x>=350&&x<772&&y>=79&&y<131)layer=int((x-350)/211)+2*int((y-79)/26);
    if(x>=48&&x<1192){
        int i=int((x-48)/143);
        if(y>=250&&y<298)page=i;
        if(y>=301&&y<465){
            int j=idx(i);
            if(j<160&&(j%40==0||j%40==32)){popup(j);return;}
            if(mk::def(j).hi==1){set(j,1-p.value(j));return;}
            if(e.mods.isPopupMenu()){set(j,int(mk::program(p.selected)[j]));return;}
            drag=j;initial=p.value(j);p.param[j]->beginChangeGesture();
        }
    }
    repaint();
 }
 void mouseDrag(const MouseEvent& e)override{
    float x=e.position.x/zoom,y=e.position.y/zoom;
    if(drag==-3)play(x,y);
    else if(drag==-2){p.put(176,roundToInt(50+(x-1112)/.85));p.put(177,roundToInt(50+(y-128)/.85));}
    else if(drag>=0){
        auto s=mk::def(drag);
        float speed=e.mods.isShiftDown()?1.f/5:(s.hi-s.lo)/155;
        p.put(drag,initial-roundToInt(e.getDistanceFromDragStartY()*speed/zoom));
    }
    repaint();
 }
 void mouseWheelMove(const MouseEvent& e,const MouseWheelDetails& w)override{
    float x=e.position.x/zoom,y=e.position.y/zoom;
    if(y<300||y>466||x<48||x>=1192||drag!=-1)return;
    int j=idx(int((x-48)/143));auto s=mk::def(j);
    int delta=(w.deltaY>0?1:-1)*(e.mods.isShiftDown()?1:std::max(1,int((s.hi-s.lo)/160)));
    int v=p.value(j)+delta;
    if(j<160&&j%40==32)while(v>0&&v<=128&&!looped(v-1))v+=delta;
    if(v>=s.lo&&v<=s.hi)set(j,v);
 }
 void mouseUp(const MouseEvent&)override{release();}
};
