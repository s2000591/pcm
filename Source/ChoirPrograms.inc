// ROM 04. Wave number = voice family * 8 + vowel (A E I O U Ä Ö Y).
inline constexpr const char* choirBanks[]={
    "Solo","Pehmeä","Suurkuoro","Liuku","Vektori","Nauha 80","Kide 90","Avaruus"
};
inline constexpr const char* choirPrograms[]={
    "Lähellä A","Kesäilta E","Huurre I","Yölaulu O","Tuuli U","Hämy Ä","Syli Ö","Kyyhky Y",
    "Samettia","Kaukaa","Henkäys","Kynttilät","Lumihuone","Iltahartaus","Untuva","Pilven alla",
    "Kiviholvi","Kaksiparvi","Kulkue","Aurinkosali","Tuomiokirkko","Yli veden","Sata ääntä","Vuorovesi",
    "A kohti U","U kohti A","E kohti I","O kohti E","I kohti A","Ä kohti Ö","Y kohti O","Ö kohti U",
    "Vokaalikehä","Kuu kiertää","Ilmavirta","Kiertotähti","Lasiovi","Talvipäivä","Hiljainen Y","Käsiohjaus",
    "Nauhakaiku","Kasettitaivas","Sateen jälkeen","Kuparilanka","Satelliitti 85","Hidas kela","Yöohjelma","Valonauha",
    "Kideportti","Minidisc 92","Kuulas yö","Meripaalu","Lasitornit","Kaukoyhteys","Sähkölumi","Tähtisilta",
    "Kiintotähti","Sininen planeetta","Happi","Valovuosi","Avaruusasema","Paluukaiku","Rengasvarjo","Auringonkehä"
};
static_assert(std::size(choirPrograms)==64);

inline State choirProgram(int id){
    State s{};
    for(int i=0;i<count;i++)s[i]=def(i).init;
    int b=id/8,j=id%8;
    // Attack, release, cutoff, hall, chorus, ensemble, symphonic, delay, output.
    constexpr int shape[][9]={
        {65,710,6200,9,0,0,0,0,82}, {420,2600,3600,25,11,24,7,0,75},
        {250,3250,5500,31,9,26,16,0,61}, {360,3050,5100,24,14,9,12,0,67},
        {670,3600,4300,26,8,19,17,8,72}, {185,2600,2950,21,31,22,9,12,63},
        {120,2900,7500,26,16,11,26,16,60}, {1150,4800,4800,39,12,23,29,25,58}
    };
    constexpr int from[]={0,4,1,3,2,5,7,6}, to[]={4,0,2,1,0,6,3,4};
    const auto* d=shape[b];
    for(int k=0;k<4;k++){
        auto a=s.data()+40*k;
        int family=0,vowel=j;
        a[1]=std::array<int,4>{55,43,39,26}[k];
        a[3]=std::array<int,4>{0,-5,6,-2}[k];a[4]=std::array<int,4>{-9,-52,48,15}[k];
        a[5]=k*(21+7*j);a[8]=d[0]+j*35+k*67;a[9]=1850+225*j;
        a[10]=87-k*3;a[11]=d[1]+k*210;
        a[16]=d[2]+j*105-k*110;a[17]=7;a[18]=5;a[19]=a[8]+90;
        a[20]=2450;a[21]=24;a[22]=2200;a[23]=12;
        a[24]=437+31*k+7*j;a[25]=5+((k+j)%5);
        a[26]=6+(k*5+j*3)%13;a[27]=9+(k*3+j)%9;
        a[28]=1;a[29]=3;a[30]=(k%2?1:-1)*(7+j);
        a[34]=23+k*6;a[35]=10+k*4+j;
        switch(b){
        case 0: // One singer per register. Keep formants closer to their recorded range.
            family=k;a[6]=std::array<int,4>{0,49,56,63}[k];a[7]=std::array<int,4>{48,55,62,127}[k];
            a[1]=92;a[3]=a[4]=a[5]=0;a[8]=65+9*j;a[11]=760;a[25]=11;
            a[27]=7;a[29]=1;a[30]=6;a[34]=8;
            break;
        case 1:
            family=4+k;a[1]=k%2?44:62;
            if(k<2)a[7]=56;else a[6]=57;
            if(k%2&&j%2)vowel=(j+3)%8;
            a[4]=k%2?39:-30;a[3]=k%2?4:-3;
            break;
        case 2:
            family=8+k;
            if(k==0){a[2]=-12;a[1]=42;}
            if(k==3&&j%3==1)a[2]=12;
            if(k==1||k==2)vowel=(j+(k==1?3:5))%8;
            a[3]=std::array<int,4>{-2,-8,8,2}[k];a[5]=k*47;
            break;
        case 3:
            family=std::array<int,4>{2,6,7,9}[k];vowel=from[j];
            a[32]=family*8+to[j]+1;a[33]=3200+500*k+40*j;
            a[5]=k*145;a[34]=0;
            break;
        case 4:
            family=std::array<int,4>{2,2,6,15}[k];
            if(k<2){
                a[31]=1;a[38]=j==7?0:105+j*10+k*24;a[39]=100;
                a[1]=k==0?67:40;a[3]=k?-4:0;
            }else{
                vowel=k==2?4:j;a[1]=k==2?24:11;
                a[8]=k==2?2900:780;a[27]=34;
            }
            break;
        case 5:
            family=std::array<int,4>{12,5,6,15}[k];
            if(k==1)a[2]=-12;
            if(k==2)vowel=(j+2)%8;
            a[25]=9+2*k;a[24]=41+18*k+j;
            a[34]=54;a[17]=15;
            break;
        case 6:
            family=std::array<int,4>{13,10,14,7}[k];
            if(k==2){a[2]=12;a[1]=18;a[8]=14;a[9]=900+j*103;a[10]=19;}
            if(k==3){a[32]=49+(j+3)%8;a[33]=1960;}
            break;
        case 7:
            family=std::array<int,4>{6,14,12,15}[k];vowel=(j+3*k)%8;
            if(k==1){a[2]=12;a[1]=22;}
            if(k==2){a[2]=-12;a[31]=1;a[38]=176+3*j;a[39]=92;}
            if(k==3){a[5]=850;a[8]=3200;a[27]=39;}
            if(k==0){a[32]=81+(j+4)%8;a[33]=4960;}
            a[30]=k%2?27:-27;
            break;
        }
        a[0]=family*8+vowel;
    }
    s[166]=b==0?12:26;s[167]=d[8];s[168]=d[4];s[169]=d[5];s[170]=d[6];
    s[171]=d[7];s[172]=320+j*49;s[173]=d[3];s[175]=b==5?1:2;
    s[181]=b==0?88:b==7?126:109;s[183]=64;
    if(b==5&&j==5)s[160]=14;
    if(b==6&&j==6)s[174]=58;
    return s;
}
