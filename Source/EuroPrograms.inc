// Included in namespace mk, after the unmodified ROM 02 recipes.
inline constexpr const char* euroBanks[]={"Piano","Organ Bass","Stabs","Leads","Pads","Plucks","Rave","Kits"};
inline constexpr Recipe euroPresets[]={
 {"Yövuoro 94",{1,0,9,65}},{"Peilipallo",{2,4,8,83}},{"Laiturilla",{3,15,0,78}},{"Salmiakki",{6,10,7,18}},
 {"Lasikatto",{5,13,11,72}},{"Disketti",{12,1,14,81}},{"Jälkivalot",{7,8,12,74}},{"Klubiflyygeli",{0,5,4,17}},
 {"Pomppulinna",{17,16,21,24}},{"Kuplahalli",{18,20,16,25}},{"Alakerta",{19,16,23,26}},{"Kaapelibasso",{24,25,17,27}},
 {"Kumipallo",{27,20,26,18}},{"Satamaputki",{22,16,28,21}},{"Nelikulma",{25,29,30,16}},{"Lähtölava",{31,28,22,23}},
 {"Torvimerkki",{32,35,34,40}},{"Ruutulippu",{37,41,38,53}},{"Areena",{40,33,43,78}},{"Jäähalli",{41,39,45,36}},
 {"Hälytys",{46,38,34,57}},{"Messinkiyö",{35,32,42,64}},{"Lähtöportti",{44,37,33,47}},{"Välähdys",{47,36,39,2}},
 {"Valomiekka",{48,49,53,60}},{"Keskikaista",{50,57,51,55}},{"Kaksoissäde",{58,54,49,52}},{"Vesisuihku",{51,56,63,82}},
 {"Laservalo",{59,48,61,57}},{"Satelliitti",{62,58,50,73}},{"Kilparata",{60,55,53,32}},{"Korkeajännite",{61,52,54,59}},
 {"Aamuaallot",{64,69,67,74}},{"Yölautta",{65,76,72,79}},{"Minidisc",{66,71,68,85}},{"Usvahuone",{67,70,75,78}},
 {"Pohjanmeri",{68,79,73,65}},{"Tähtikenttä",{69,64,71,86}},{"Lomakortti",{70,77,66,74}},{"Auringonnousu",{71,78,76,72}},
 {"Pikakelaus",{80,83,84,54}},{"Helmisade",{81,90,88,60}},{"Tinakello",{82,87,85,70}},{"Valopiste",{83,88,93,57}},
 {"Karkkikioski",{84,89,95,20}},{"Avaruuspostia",{85,86,92,68}},{"Kultaraha",{86,91,94,6}},{"Saippuakupla",{87,95,90,74}},
 {"Piraattiradio",{48,39,52,63}},{"Ilmahälytys",{62,59,46,57}},{"Halli B",{36,44,58,76}},{"Portaikko",{55,54,60,61}},
 {"Vinyylipöly",{42,93,43,37}},{"Sähköisku",{56,91,50,92}},{"Ilotulite",{95,63,85,47}},{"Viimeinen bussi",{77,73,65,58}},
 {"Klubi 60-63",{96,97,98,99}},{"Reivi 60-63",{100,101,102,103}},{"Talo 60-63",{104,105,106,107}},{"Yö 60-63",{108,109,110,111}},
 {"Kädet 60-63",{112,113,114,115}},{"Pellit 60-63",{116,117,118,119}},{"Tomit 60-63",{120,121,122,123}},{"Kone 60-63",{124,125,126,127}}
};
static_assert(std::size(euroPresets)==64);
inline State euroProgram(int id){
    State s{};
    for(int i=0;i<count;i++)s[i]=def(i).init;
    int b=id/8,j=id%8;
    // Attack, decay, sustain, release, cutoff, envelope depth, hall, chorus, delay.
    constexpr int shape[][9]={
        {2,1850,3,510,6400,13,16,12,0}, {1,330,32,100,900,31,0,0,0},
        {2,415,5,230,3400,21,18,14,0}, {5,520,80,330,5400,10,13,23,17},
        {260,2400,84,2350,2900,14,32,16,9}, {1,460,0,360,4700,18,17,9,23},
        {2,610,44,270,3300,26,16,14,14}, {1,450,100,1300,10600,0,4,0,0}
    };
    auto d=shape[b];
    for(int k=0;k<4;k++){
        auto a=s.data()+40*k;
        a[0]=euroPresets[id].w[k];
        a[1]=std::array<int,4>{67,42,28,17}[k];
        a[3]=std::array<int,4>{0,-6,7,0}[k];
        a[4]=std::array<int,4>{0,-36,36,0}[k];
        a[8]=d[0];a[9]=d[1]+j*19;a[10]=d[2];a[11]=d[3];
        a[16]=d[4]+(j%4)*210;a[18]=d[5];a[19]=3;a[20]=d[1]*3/5;
        a[21]=8;a[24]=480+11*k;a[25]=0;a[27]=0;
        switch(b){
        case 0:
            a[1]=k==0?81:k==3?12:34;
            if(k==2){a[14]=72;a[9]=510;a[2]=j%2?12:0;}
            if(k==3){a[8]=32;a[9]=2600;a[16]=2700;}
            break;
        case 1:
            a[2]=k<2?-12:0;a[4]=0;a[3]=0;a[17]=20+j*4;
            if(k==0)a[1]=79;
            if(k>=2){a[10]=0;a[9]=130+24*j;a[12]=k==3?7:2;a[13]=26;}
            break;
        case 2:
            a[2]=k==1?-12:k==3?12:0;
            a[12]=j%2?-1:1;a[13]=22+k*3;a[5]=k*2;
            if(k==3)a[9]=210;
            break;
        case 3:
            if(k==3)a[2]=j%2?12:-12;
            a[3]*=1+j%3;
            a[25]=2+j;a[17]=16+4*j;
            break;
        case 4:
            a[8]+=j*53+k*101;a[26]=11+3*k+j;a[27]=18;
            a[25]=4+k;a[34]=46;a[35]=12+j;a[28]=1;a[29]=3;a[30]=k%2?21:-21;
            if(k==1)a[2]=-12;
            if(k==3&&j%3==2)a[8]=4;
            break;
        case 5:
            a[2]=k==2?12:0;a[9]+=k*45;a[17]=31;
            if(k==3){a[5]=107;a[4]=47;}
            break;
        case 6:
            a[12]=(j%2?-1:1)*(k+1);a[13]=35+17*j;
            if(k==1)a[2]=j==2?7:-12;
            if(k==2&&j>=4){a[31]=1;a[38]=19+j*3;}
            if(k==3&&j<4){a[32]=49+j;a[33]=250;}
            break;
        case 7:
            a[1]=j<4&&k==0?94:83;a[6]=a[7]=60+k;a[2]=-k;
            a[3]=a[4]=a[23]=0;a[17]=0;
            break;
        }
    }
    s[167]=b==7?88:b==4?64:72;s[168]=d[7];s[169]=b==4?26:0;
    s[170]=b==4?23:0;s[171]=d[8];s[172]=j%2?214:321;s[173]=d[6];
    s[174]=b==2?83:0;s[175]=b==6&&j==4?1:2;
    s[178]=b==3||b==6?12:2;s[166]=b==7?0:24;
    if(b==4){s[160]=29;s[181]=122;}
    if(b==6&&j==6){s[162]=23;s[163]=214;}
    return s;
}
