// Each row corresponds to a physical BANK SELECT button, programs 01..08.
inline constexpr const char* expansionBanks[][8]={
 {"Glass Keys","Digital Bells","Fantasia","Atmosphere","Digital Brass","Plucked","Motion","Soundtracks"},
 {"Luuharppu","Suopilli","Kivisitra","Tuuliviulu","Varjourut","Lasikantele","Kuparikurki","Hyönteislyyra"},
 {"Piano","Strings","Address","Sign Flip","Bad Steps","Ghosts","Foldback","Last Sector"}
};
inline constexpr const char* expansionNames[][64]={
 {
  "Kellahdus","Jäälasi","Huurrepiano","Aamukaste","Kristallit","Sähköhelmi","Taikapeili","Lasihissi",
  "Hopeakello","Kuutamo","Kastepisara","Yöjuna","Satelliitti","Jääkruunu","Kaikukide","Tähtisade",
  "Keijupöly","Unipuutarha","Liitovarjo","Taikalamppu","Usvalinna","Merenneito","Sininen uni","Pilviportti",
  "Häivähdys","Yläpilvet","Otsoni","Yötaivas","Lämpöaalto","Aamurusko","Revontuli","Ilmakehä",
  "Kultatorvi","Auringonnousu","Sädekehä","Messinkiyö","Soihtu","Paraatiplaneetta","Lupaus","Fanfaari",
  "Helminauha","Valokieli","Puro","Kultalanka","Sormustin","Kielisumu","Kimmellys","Sateenkaari",
  "Hyrrä","Merivirta","Pulssi","Kierre","Kuunsilta","Aikakone","Aallonharja","Kiertorata",
  "Alkutekstit","Majakka","Avaruussatama","Uusi manner","Jäämeri","Kaukana","Kotiinpaluu","Lopputekstit"
 },{
  "Ontto kieli","Sarvikampa","Selkäranka","Kaulanauha","Kylkikaari","Sormiluu","Kaikuluola","Hirvenhaamu",
  "Turve","Henkäys","Kaisla","Lähdesilmä","Rämepilli","Pursu","Kurjenpolvi","Sumutorvi",
  "Liuske","Kvartsi","Kuilu","Kivisade","Kallio","Louhos","Mukulakivi","Kiviluola",
  "Henkäysjousi","Sivutuuli","Lounaistuuli","Rajuilma","Puhurijousi","Ilmavirta","Myrskylanka","Tuulensuu",
  "Hämärä","Lyijypilli","Krypta","Hämy","Mustapuu","Keskilaiva","Holvikatto","Varjomessu",
  "Jäähile","Särölasit","Lasihelmi","Kidekieli","Pakkaskieli","Viiste","Pakkasraita","Lasilampi",
  "Nokkatorvi","Peltisulka","Vaskikaula","Suohuuto","Lintupari","Muuttolintu","Kurkiaura","Kuparitaivas",
  "Siipikieli","Kitiini","Tuntosarvi","Heinäkuu","Surinapesä","Kuoriainen","Parvi","Yökkönen"
 },{
  "Väärä luuppi","Pölyvasara","Särömuisti","Liian lyhyt","Kesken kaiken","Jälkisävel","Kadonnut C","Unohdus",
  "Vino jousi","Venynyt nauha","Löysä kela","Sivuvire","Huojuva sali","Poissa tahdista","Väärä nopeus","Viimeinen otto",
  "Osoite 1","Väylävika","Bittipari","Oikosulku","Kontaktihäiriö","Vikasivu","Ohiluku","Katkos",
  "Etumerkki","Negatiivi","Nollakohta","Kuorovirhe","Peilikuva","Kaksoisolento","Ylivuoto","Väärinpäin",
  "Portaat","Pidä näyte","Hidas luku","Karkea pinta","Hiekkakello","Väli puuttuu","Jyrkänne","Porraskaiku",
  "Haamusivu","Läpikuultava","Takahuone","Toinen ääni","Hylätty asema","Siirtymä","Kehän takaa","Uusinta",
  "Taitos","Murtopiste","Käänne","Heijastus","Ruudusto","Alias","Väärä kello","Kaksoiskuva",
  "Viimeinen tavu","Hauras muisto","Säröpilvi","Pätkivä uni","Virrattomuus","Hylätty levy","Palauta","Sammutus"
 }
};

inline State expansionProgram(int card,int id){
 State s{};for(int i=0;i<count;i++)s[i]=def(i).init;
 const int g=id/8,j=id%8,base=g*16;
 // Families come in pairs. Vary articulation, register and colour independently.
 auto layer=[&](int k,int wave,int gain,int attack,int decay,int hold,int release){
    auto a=s.data()+40*k;
    a[0]=wave;a[1]=gain;a[8]=attack;a[9]=decay;a[10]=hold;a[11]=release;
    a[3]=k==2?-3-j:k==3?4+j:0;
    a[4]=k==2?-32-j*5:k==3?32+j*5:0;
    a[16]=2600+530*j+340*k;a[18]=14-j;a[19]=attack/2+1;
    a[24]=388+29*k+8*j;a[25]=k?2+j/2:0;
    a[26]=9+6*k+4*j;a[27]=k?3+j:0;
    return a;
 };
 s[167]=68;s[168]=12+j*3;s[173]=17+j*3;
 s[171]=j==2||j==6?18:0;s[172]=285+21*g;
 if(card==0){
    // Tone 1 is always the little bell. Velocity opens it and raises its level.
    auto hit=layer(0,(g%2)*8+j,25+3*j+(g==1?16:0),2,540+95*j,0,690+60*j);
    hit[2]=(g==1||j==4)?0:12;hit[28]=3;hit[29]=2;hit[30]=42;
    hit[16]=5100+430*j;hit[18]=21;
    s[161]=13+3*j;
    constexpr int family[]={2,1,4,6,8,10,12,14};
    constexpr int rise[]={4,2,137,460,35,3,56,310};
    constexpr int hold[]={17,3,78,90,71,0,68,85};
    constexpr int support[]={7,3,6,4,15,2,5,9};
    int w=family[g]*8,att=rise[g]*(3+j)/4+1;
    auto body=layer(1,w+j,69,att,1780+230*j,hold[g],1030+210*j);
    auto side=layer(2,w+8+(j+3)%8,36,att*2,1310+210*j,hold[g],1520+255*j);
    auto air=layer(3,support[g]*8+(j+5)%8,24,att*3+12,1650,hold[g],1930+270*j);
    air[2]=j%3==0?-12:j%3==1?12:0;
    if(g==4){body[12]=-1;body[13]=110;body[18]=24;side[2]=-12;}
    if(g==5){body[9]=640+j*165;side[5]=12+5*j;air[5]=40+9*j;}
    if(g==6){s[160]=35+7*j;side[28]=1;side[29]=3;side[30]=27;}
    if(g==2||g==3||g==7){s[170]=19+j*3;s[173]+=13;side[32]=support[g]*8+j+1;side[33]=2500+310*j;}
    if(g==6||j==7){air[31]=1;air[38]=32+14*j;air[39]=76;}
 }else if(card==1){
    const bool pluck=g==0||g==2||g==5||g==7;
    constexpr int rise[]={2,47,3,190,57,2,18,4};
    const int att=rise[g]*(j+3)/4+1;
    auto exc=layer(0,base+8+j,45,pluck?1:att,260+100*j,0,510);
    auto body=layer(1,base+j,72,att,1150+330*j,pluck?0:81,840+175*j);
    auto box=layer(2,base+8+(j+4)%8,36,att+14,1780+210*j,pluck?2:60,1010+192*j);
    auto sym=layer(3,base+(j+1)%8,19,att*2+30,2040,pluck?0:53,1350+230*j);
    sym[2]=j%4==0?-12:j%4==1?12:j%4==2?7:0;
    exc[28]=3;exc[29]=2;exc[30]=46;s[168]=5+j;s[161]=10+j;
    if(g==0||g==2){exc[12]=g==0?3:7;exc[13]=22;box[2]=-12;}
    if(g==1||g==6){body[12]=g==6?-4:-1;body[13]=95+27*j;box[25]=10+j;body[27]=13;}
    if(g==3){body[25]=8+j;box[34]=9+j;box[35]=22;box[5]=45+34*j;}
    if(g==4){box[2]=-12;sym[2]=j%2?19:12;s[173]=46;body[16]=1400+270*j;}
    if(g==5){sym[5]=19+16*j;box[2]=12;box[16]=8700;}
    if(g==7){box[26]=670+70*j;box[27]=54;box[25]=16;sym[5]=70+19*j;sym[2]=12;}
 }else{
    const bool shortKey=g==0||g==4;
    int att=shortKey?3:g==1||g==5||g==7?145+43*j:12;
    // Keep a clean anchor. A delayed second reader fades into the damaged wave.
    layer(0,base+j,46,att,shortKey?1900:2400,shortKey?4:74,1350+190*j);
    auto drift=layer(1,base+(j+2)%8,45,att+15,2600,shortKey?21:68,1650+170*j);
    auto error=layer(2,base+8+j,24+3*j,350+91*j,2600,76,2100+225*j);
    auto ghost=layer(3,base+8+(j+5)%8,21,840+203*j,3100,68,2300+265*j);
    drift[32]=base+8+j+1;drift[33]=1250+390*j;
    error[5]=g==5?1250:140+43*j;ghost[5]=g==5?1900:570+86*j;
    ghost[2]=g==5?12:j%2?0:-12;ghost[28]=1;ghost[29]=3;ghost[30]=-38;
    error[36]=g==2?40+6*j:4+j;error[37]=g==2?j+1:3+j%5;
    error[16]=1560+296*j;ghost[16]=1820+190*j;
    if(g==1){drift[3]=-9-3*j;error[3]=14+3*j;error[25]=17;error[24]=67;}
    if(g==5||g==7){ghost[34]=30+4*j;ghost[35]=12+j;s[173]=46;}
    s[175]=g==4||g==6?0:2;
 }
 return s;
}
