#pragma once
#include "../engine/Voice.h"
namespace mk {
using namespace pcm;
struct Spec {const char* title;float lo,hi,init;};
constexpr Spec spec[]={
 {"Wave",0,127,0},{"Level",0,100,60},{"Pitch",-36,36,0},{"Fine",-50,50,0},{"Pan",-100,100,0},{"Delay",0,2000,0},{"Key low",0,127,0},{"Key high",0,127,127},
 {"Attack",1,5000,10},{"Decay",5,5000,500},{"Sustain",0,100,75},{"Release",5,6000,800},{"Pitch env",-24,24,0},{"Pitch ms",5,2500,60},{"Vel low",1,127,1},{"Vel high",1,127,127},
 {"Cutoff",80,18000,8900},{"Reso",0,95,12},{"Env amt",-60,60,8},{"Attack",1,4000,18},{"Decay",5,5000,750},{"Sustain",0,100,40},{"Release",10,5000,650},{"Keytrack",0,100,28},
 {"LFO 1",1,1200,40},{"Vibrato",0,100,3},{"LFO 2",1,1200,23},{"Tremolo",0,100,6},{"Source A",0,5,0},{"To A",0,4,0},{"Amount A",-100,100,0},{"Vector",0,1,0},
 {"Cross",0,128,0},{"Fade ms",10,5000,500},{"Wander",0,100,0},{"Speed",1,400,29},{"Fault",0,100,0},{"Bit",0,12,5},{"XY time",0,200,0},{"XY depth",0,100,65},
 {"Lomitus",0,100,0},{"Imprint",0,100,0},{"Echo",0,100,0},{"Echo ms",80,1200,440},{"Source B",0,5,2},{"To B",0,4,1},{"Amount B",-100,100,15},{"Volume",0,100,70},
 {"Chorus",0,100,24},{"Ensemble",0,100,0},{"Symphonic",0,100,0},{"Delay",0,100,0},{"Time ms",40,900,365},{"Hall",0,100,20},{"Gate",0,100,0},{"DAC",0,3,2},
 {"X",0,100,50},{"Y",0,100,50},{"Bend",1,12,2},{"Brightness",-36,36,0},{"Body",0,100,60},{"Width",0,150,100},{"Transp",-24,24,0},{"Velocity",0,100,72}
};
constexpr int count=184;
inline const Spec& def(int i){return spec[i<160?i%40:40+i-160];}
using State=std::array<float,count>;
constexpr const char* bankNames[]={"Keys","Strings","Winds","Choir","Bells","Bass","Vector","Oddities"};
struct Recipe {const char* name;int w[4];};
constexpr Recipe presets[]={
 {"Kuparipiano",{5,9,7,3}},{"Salin seinat",{20,11,7,27}},{"Hotelli",{20,40,9,3}},{"Cembalo",{82,4,54,27}},{"Katedraali",{21,66,64,6}},{"Yövuoro",{42,9,21,29}},{"Kasettipiano",{20,36,45,97}},{"Kipinä",{22,20,47,2}},
 {"Saaristo",{4,7,2,8}},{"Kamari",{14,13,11,2}},{"Sellot",{11,12,13,99}},{"Jousimatto",{14,7,14,32}},{"Sointisilta",{13,2,16,34}},{"Pakkasyö",{2,14,0,73}},{"Valokaari",{3,2,1,7}},{"Konserttisali",{14,11,14,11}},
 {"Lasihuilu",{4,0,10,3}},{"Satama",{16,1,23,56}},{"Big band",{15,16,15,1}},{"Sumutorvi",{1,23,17,98}},{"Puupuhaltimet",{18,17,19,0}},{"Pilli",{24,0,96,10}},{"Fagotti",{19,12,17,28}},{"Syntikkavaski",{56,15,7,52}},
 {"Taivaanranta",{3,8,2,0}},{"Kappeli",{32,34,11,21}},{"Aamuhenki",{97,8,36,0}},{"Yöradio",{6,1,8,7}},{"Tenorit",{37,35,16,34}},{"Merisumu",{8,0,14,120}},{"Kuulas",{39,33,73,14}},{"Varjo",{98,32,12,23}},
 {"Jäätikkö",{3,73,34,29}},{"Lasipuu",{26,76,3,4}},{"Marimba",{5,80,28,64}},{"Pronssi",{25,88,45,1}},{"Kellotorni",{29,75,90,11}},{"Posliini",{22,3,79,66}},{"Putket",{72,19,26,67}},{"Helinä",{31,74,3,8}},
 {"Kontra",{12,81,4,11}},{"Lankabasso",{86,9,41,12}},{"Porras",{48,56,28,7}},{"Pulssi",{58,62,7,104}},{"Nylon",{4,80,84,66}},{"Kumi",{52,23,28,64}},{"Kitara",{85,4,43,82}},{"Yölinja",{7,12,46,16}},
 {"Iltavuoro",{4,0,2,8}},{"Napapiiri",{3,14,1,36}},{"Revontulet",{8,32,74,7}},{"Horisontti",{1,0,11,13}},{"Kide",{22,72,8,33}},{"Avara",{14,21,32,0}},{"Majakka",{23,66,1,96}},{"Rantavesi",{124,4,0,8}},
 {"Katkos",{112,9,3,6}},{"Teleksi",{116,41,27,64}},{"Vesitorni",{127,120,88,8}},{"Ruoste",{30,16,93,12}},{"Ratas",{25,113,28,62}},{"Linnusto",{122,24,101,0}},{"Muistivirhe",{9,45,7,119}},{"Avaruusradio",{102,37,77,1}}
};
#include "EuroPrograms.inc"
#include "ChoirPrograms.inc"
#include "ExpansionPrograms.inc"
inline State program(int id){
 if(id>=192)return expansionProgram((id-192)/64,id%64);
 if(id>=128)return choirProgram(id-128);
 if(id>=64)return euroProgram(id-64);
 State s{};for(int i=0;i<count;i++)s[i]=def(i).init;
 int b=id/8,j=id%8;
 for(int k=0;k<4;k++){
    float* a=s.data()+40*k;
    a[0]=presets[id].w[k];a[1]=k==0?63:k==1?47:k==2?31:18;
    a[3]=k==1?-4:k==2?5:0;a[4]=k==1?-35:k==2?38:0;
    bool pad=b==1||b==3||b==6;
    a[8]=waves[int(a[0])].loop<0?2:pad?90+115*k+j*26:5+k*6;
    a[9]=b==5?280:550+j*130;a[10]=pad?84:b==0&&j!=4?0:b==4?8:b==5?16:65;
    a[11]=pad?1650:b==5?210:710;a[16]=b==5?1200+350*j:5200+960*j;
    a[18]=b==5?29:9;a[17]=b==5?37:11;
    a[24]=380+13*k;a[25]=pad?8:1;a[26]=19+k*7;a[27]=pad?15:3;
    if((b==5&&j!=4&&j!=6)||k==2&&b==1)a[2]=-12;
    if(b==2&&j==7){a[12]=-2;a[13]=65;}
    if(pad&&waves[int(a[0])].loop>0)a[34]=30+j*5;
    if(b==6&&(k==1||k==2&&j%2)){a[31]=1;a[38]=58+j*5+k*4;a[39]=85;}
    if(b==7&&k==1)a[36]=19+j*4;
 }
 if(id==48){s[32]=1;s[33]=390;s[8]=3;s[161]=22;}
 if(id==27)s[160]=83;
 if(b==4||b==6||b==7){s[162]=b==6?28:16;s[163]=330+j*39;}
 s[168]=b==5?0:18;s[169]=b==1?45:0;s[170]=b==3||b==6?42:0;
 s[171]=b==4?19:0;s[173]=b==5?4:b==3||b==6?32:17;s[174]=b==7?53:0;
 return s;
}
}

namespace mk {
struct Card {
 const char* label;
 const Wave* table;
 const char* const* names;
 const char* const* groups;
 std::array<int,4> corners;
 const char* tags[4];
};
inline constexpr Card cards[]={
 {"02 FACTORY",waves,names,bankNames,{flute,vln,horn,voice},{"FL","VN","HN","VO"}},
 {"03 EURO",euroWaves,euroNames,euroBanks,{1,48,32,73},{"PN","LD","BR","AH"}},
 {"04 KUORO",choirWaves,choirNames,choirBanks,{16,17,19,18},{"A","E","O","I"}},
 {"05 DREAMS",dreamWaves,dreamNames,expansionBanks[0],{4,19,52,68},{"BL","KY","AH","BR"}},
 {"10 WORLD",worldWaves,worldNames,expansionBanks[1],{5,21,53,85},{"LU","SU","TU","LA"}},
 {"14 BROKEN",brokenWaves,brokenNames,expansionBanks[2],{2,19,58,125},{"PN","ST","SG","LS"}}
};
inline constexpr int programCount=64*int(std::size(cards));
inline const Card& cardFor(const Wave* table){
 for(auto& c:cards)if(c.table==table)return c;
 return cards[0];
}
inline const char* programName(int id){
 if(id<64)return presets[id].name;
 if(id<128)return euroPresets[id-64].name;
 if(id<192)return choirPrograms[id-128];
 return expansionNames[(id-192)/64][id%64];
}
}
