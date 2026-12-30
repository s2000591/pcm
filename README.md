# Muistikuva 0.5.0 · MK-128

Nelikerroksinen PCM-vektorisyntetisaattori. Standalone ja VST3, 192 ohjelmaa ja 384 aaltoa. Mukana on kolme 512 KiB ROM-pankkia. [Äänilähteet](SOURCES.md)

## ROM 04 · Kuoro

Käynnistä Muistikuva 0.5.0 ja paina näytön alta **ROM 04 KUORO**. Valitse BANK SELECT A–H ja PROGRAM 01–08. Vapauta soivat nuotit ja tallenna omat säädöt ennen pankin vaihtoa. Kokeile aluksi MIDI-nuotteja 45, 52, 60 ja 67 yhtä aikaa ja pidä niitä vähintään 12 sekuntia. Modulaatiopyörä avaa suodinta.

| Ryhmä | Kokeile | Mitä kuuluu |
|---|---|---|
| A · Soolo | A01 Lähellä A, A05 Tuuli U | Yksi laulaja nuottia kohti. Rekisteri vaihtuu MIDI-nuoteilla 49, 56 ja 63. |
| B · Pehmeä | B02 Kaukaa, B07 Untuva | Kaksi kevyesti eri vireistä laulajaryhmää. Rekisteri vaihtuu nuotilla 57. |
| C · Suurkuoro | C01 Kiviholvi, C07 Sata ääntä | Neljä kerrosta saapuu hieman eri aikaan. Bassot laulavat oktaavia alempaa. |
| D · Liuku | D01 A kohti U, D05 I kohti A | Kerrokset vaihtavat vokaalia eri tahtiin noin 3–5 sekunnissa. Uusi nuotti aloittaa liu'un alusta. |
| E · Vektori | E01 Vokaalikehä, E08 Käsiohjaus | A, E, I ja O kiertävät hitaasti U-äänipohjan yllä. E08:ssa liikutat kahvaa itse. |
| F · Nauha 80 | F02 Kasettitaivas, F06 Hidas kela | Tumma 12-bittinen kuorosointi, chorus ja hitaasti huojuva vire. |
| G · Kide 90 | G01 Kideportti, G05 Lasitornit | Kirkas alku, ylempi oktaavi ja hitaasti vaihtuva pohja. |
| H · Avaruus | H05 Avaruusasema, H08 Auringonkehä | Hidas vokaaliliuku, vektoribasso, hengitys ja pitkä jälkisointi. |

ROM 04:n kaikki 128 aaltoa ovat omaa synteesiä. Jokaisessa 16 ääniperheessä on kahdeksan vokaalia järjestyksessä A, E, I, O, U, Ä, Ö, Y. Pitkän äänen eloa voi säätää MOD-sivun Vibrato- ja Tremolo-säätimillä sekä MOTION-sivun Wander-säätimellä. ROM 04:n Vibrato ja Tremolo lisäävät nuottikohtaista huojuntaa. Nollassa se poistuu.

Ohjelmaindeksit ovat 128–191. Käytä paneelin ROM-valitsinta, sillä tavallinen MIDI Program Change on rajattu 128 numeroon. Ohjelmat ja ROM on käännetty sekä standaloneen että VST3:een. Erillinen ROM-paketti on tarkoitettu kehitykseen. Aikaisemmat versiot eivät lataa sitä suoraan.

### Kuoropankin lähteet ja testaus

[ROM04.bin](bank/ROM04.bin) · [Aaltokartta](bank/map04.json) · [Aaltotaulukko](engine/ChoirWaves.inc) · [Ohjelmat](Source/ChoirPrograms.inc)

Aja repossa seuraavat komennot, jos haluat rakentaa pankin uudelleen. Generaattori tarvitsee Python 3:n ja NumPyn. Se kirjoittaa vain ROM 04:n aineiston. Valmiin soittimen käyttö ei vaadi Pythonia.

```sh
python choir.py
g++ -std=c++17 -O3 checkchoir.cpp -o choirtest
./choirtest
```

Testi tarkistaa silmukoiden rajat ja virityksen sekä kaikki ohjelmat kolmella näytetaajuudella. Lisäksi jokaisesta ryhmästä testataan yksi pitkä nelisointu, pedaali ja äänen sammuminen.

## ROM 03 · Eurodance

Avaa Muistikuva 0.4.0 tai uudempi ja paina näytön alta **ROM 03 EURODANCE**. Ensimmäinen ohjelma on A01 Yövuoro 94. Valitse sitten BANK SELECT A–H ja PROGRAM 01–08. **ROM 02 FACTORY** palauttaa vanhan G01 Iltavuoron. Pankkia vaihtaessasi vapauta koskettimet ensin. Vaihto katkaisee soivat nuotit ja kaiun sekä lataa uuden ohjelman säädöt. Tallenna omat säädöt ennen vaihtoa.

| Pankki | Soundit | Kokeile |
|---|---|---|
| A | Pianot | A01 Yövuoro 94, A05 Lasikatto. Kovempi kosketus tuo vasarakerroksen esiin. |
| B | Urku- ja synabassot | B01 Pomppulinna, B05 Kumipallo. Kokeile lyhyitä iskuja MIDI-nuoteilla 48–60. |
| C | Stabit | C01 Torvimerkki, C04 Jäähalli. Kokeile lyhyitä sointuja. |
| D | Leadit | D03 Kaksoissäde, D05 Laservalo. Pitch bend ulottuu oktaaviin. |
| E | Padit | E02 Yölautta, E08 Auringonnousu. Pidä sointua useita sekunteja. |
| F | Näppäilyt ja kellot | F04 Valopiste, F06 Avaruuspostia. Viiveet 214 ja 321 ms sopivat noin 140 BPM:n tempoon. |
| G | Reivi ja efektit | G03 Halli B, G07 Ilotulite. Kokeile Vector-kahvaa ohjelmilla G05–G08. |
| H | Rummut | Vain neljä merkittyä kosketinta per ohjelma. Katso kartta alta. |

| Ohjelma | MIDI 60 | 61 | 62 | 63 |
|---|---|---|---|---|
| H01 Klubi | Kick | Virveli | Taputus | Suljettu hattu |
| H02 Reivi | Kick | Virveli | Taputus | Avoin hattu |
| H03 Talo | Kick | Virveli | Suljettu hattu | Lyömäsoitin |
| H04 Yö | Kick | Virveli | Tom | Avoin hattu |
| H05 Kädet | Taputus 1 | Taputus 2 | Virveli 1 | Virveli 2 |
| H06 Pellit | Suljettu 1 | Suljettu 2 | Avoin 1 | Avoin 2 |
| H07 Tomit | Matala | Keski | Korkea | Lyömäsoitin |
| H08 Kone | Lyömäsoitin 1 | Lyömäsoitin 2 | Nousu | Pudotus |

ROM 02:n ohjelmaindeksit 0–63, parametrien tunnukset ja arvoalueet säilyvät. Eurodance-ohjelmat ovat indekseissä 64–127. Niiden palautus vaatii vähintään version 0.4.0. Irrallista ROM-tiedostoa ei avata 0.3.0-versiossa.

Pankin lähteet ovat [ROM03.bin](bank/ROM03.bin), [kartta](bank/map03.json), [ohjelmat](Source/EuroPrograms.inc) ja [aaltotaulukko](engine/EuroWaves.inc). Aja projektin juuressa `python eurodance.py` (Python 3 ja NumPy) ja käännä soitin uudelleen, jos haluat muuttaa aaltoja. Generointi ei tarvitse verkkoyhteyttä eikä muuta aiempia pankkeja. Testaa erikseen `g++ -std=c++17 -O2 checkeuro.cpp -o eurotest && ./eurotest`.

## Windows x64

Pura Actions-paketti. Avaa Muistikuva.exe ja valitse Options-valikosta äänilaite sekä MIDI-tulo. Voit myös soittaa hiirellä. Kopioi koko Muistikuva.vst3-kansio VST3-hakemistoon ja skannaa pluginit uudelleen. Paikallinen käännös onnistuu build.bat-tiedostolla. Tarvitset Gitin, CMake 3.22+ ja Visual Studion C++-työkalut. Ensimmäinen käännös lataa JUCE-riippuvuuden.

## Soittaminen

* BANK SELECT valitsee pankin A–H, PROGRAM paikan 01–08. Valinta lataa tehdasasetukset heti. Tallenna omat säädöt DAW-projektiin ennen vaihtoa.
* TONE tai LCD:n rivi valitsee kerroksen. WAVE, ENV, FILTER, MOD ja MOTION ovat kerroskohtaisia. MASTER, EFFECTS ja SYSTEM ovat yhteisiä. Vedä nuppia ylös tai alas, käytä rullaa tai pidä Shift pohjassa hienosäätöön. Oikea painike palauttaa tavallisen nupin tehdasarvoon. Wave- ja Cross-valinnat avautuvat valikkona.
* WAVE asettaa näytteen, äänenvoimakkuuden, transponoinnin, hienovireen sentteinä, panoroinnin, aloitusviiveen ja nuottialueen. ENV sisältää vahvistimen ADSR:n, vireverhon ja voimakkuusalueen. Ajat ovat millisekunteja. FILTER on resonoiva alipäästö omalla verhokäyrällä.
* MOD sisältää kaksi LFO:ta sekä kerroksen modulaatioreitin. MASTER lisää toisen reitin kaikkiin kerroksiin. Lähteitä ovat LFO:t, modulaatiopyörä, kosketusvoima, sävelkorkeus ja suodinverho. Kohteita ovat vire, suodin, taso, panorointi ja vektorin X.
* MOD-sivun Vector vaihtaa aallon nelikulmaiseen vektoritaulukkoon. Kahva liikuttaa kaikkia vektorikerroksia. MOTION-sivun XY time 0 antaa käsiohjauksen. Muut arvot kiertävät kahvan ympärillä. ROM 02:n kulmissa ovat huilu, viulu, torvi ja kuoro. ROM 03 käyttää pianoa, leadia, vaskisointia ja synteettistä A-vokaalia. ROM 04:n kulmissa ovat ylhäällä A ja E sekä alhaalla O ja I. Kahvan reittiä ei vielä voi nauhoittaa.
* MOTION sisältää myös ristisilmukan (Cross), vaelluksen (Wander) ja osoitebitin vaihdon (Fault). Aaltovalinta, viive, kosketusalueet, Cross-kohde ja Vector-kytkin tulevat käyttöön seuraavasta nuotista.
* MASTER säätää Lomitusta, Jälkikuvaa ja harmonista kaikua. 32 äänen kiintiöön lasketaan myös kaiun kolme lisäiskua, joten täydellä kaiulla mahtuu kahdeksan yhtäaikaista kosketusta. EFFECTS sisältää choruksen, ensemblen, symphonicin, stereoviiveen, hallin, kaikuportin ja lähtökvantisoinnin. SYSTEM säätää mm. stereoleveyttä ja kosketusherkkyyttä.

## Lähdekoodi ja testit

```sh
cmake -S . -B build -DPANEL_TEST=ON
cmake --build build --config Release --parallel 3
ctest --test-dir build -C Release --output-on-failure
```

panel-ohjelma tarkistaa MIDI-ajoituksen ja tilan palautuksen sekä tallentaa editorin kuvan 125 prosentin koossa. Testit voi ajaa myös ilman JUCEa kääntämällä tests.cpp ja checkbank.cpp erikseen C++17-kääntäjällä. Testien työhakemisto on projektin juuri.

ROM 02:n uudelleenrakennus tapahtuu ajamalla järjestyksessä get.py, getextra.py ja expand.py. Valmiin soittimen käännös ei tarvitse Pythonia. ROM 01:n alkuperäiset esimerkit käyttävät omaa 48 kHz:n koesoitintaan. Uudet tehdasohjelmat ovat erillisiä sovituksia samoista ideoista.

## ROM 01 · alkuperäinen koepenkki
128 KiB ROM sisältää 11 monoaaltoa 22 050 Hz:n taajuudella. Kaksi 12-bittistä näytettä vie kolme tavua. Kartta ja silmukoiden alkuindeksit löytyvät tiedostosta bank/map.json. Silmukka jatkuu aallon loppuun. [Äänilähteet](SOURCES.md)

* Lomitus (weave) vuorottelee kerrosten 2 ja 3 voimakkuuksia. Kovempi kosketus nopeuttaa liikettä. Molemmat lukupäät jatkavat kulkuaan omassa vireessään.
* Jälkikuva (imprint) mittaa ensimmäisen kerroksen alkua 90 ms neljällä taajuuskaistalla ja värittää kolmea muuta kerrosta tällä jakaumalla nuotin loppuun. Säätö 0 ohittaa värityksen.

## Kokeile projektin juuresta

```sh
g++ -std=c++17 -O2 tests.cpp -o tests
./tests
g++ -std=c++17 -O2 render.cpp -o render
./render bank/Muistikuva.rom 0 out.f32
ffmpeg -f f32le -ar 48000 -ac 2 -i out.f32 demo.wav
```

Ohjelmat 0–5 ovat Taivaanranta, Kuparipiano, Lasihuilu, Yöradio, Valokaari ja Saaristo. Ohjelma 6 on huilu. Ohjelmat 7 ja 8 vertailevat Lomitusta ja Jälkikuvaa. Toiminto kuuluu jälkimmäisellä iskulla kuuden sekunnin kohdalla.

## Rakenna pankki uudelleen

Tarvitset Python 3:n, NumPyn, SciPyn, curlin ja FFmpegin. Aja python3 get.py ja python3 build.py. Käännä sen jälkeen render uudelleen ja aja python3 listen.py. Se lisää kuuteen ensimmäiseen näytteeseen choruksen ja kaiun sekä tuottaa kolme kuivaa vertailua. MP3-tiedostojen järjestys lopussa on Lomitus, Jälkikuva ja alkuperäinen huilu verrattuna ROMiin. WAV-tiedostot ovat yksittäisiä pankin aaltoja ilman presetin kerroksia.

## Liike 02

Aja samasta hakemistosta seuraavat komennot. Valmis ROM riittää. MP3-vienti tarvitsee Python 3:n, NumPyn ja FFmpegin.

```sh
g++ -std=c++17 -O2 motion.cpp -o motion
python3 motion.py
```

Jokaisessa viidessä vertailussa sama soitto toistuu 5,5 sekunnin kohdalla. Molemmat puolet tasataan erikseen. Kuudes esimerkki on Iltavuoro, jossa toiminnot yhdistyvät ilman muistivirhettä. Ohjelmat ovat motion.cpp:n program-funktiossa.

* Ristisilmukka vaihtaa kerroksen toiseksi aalloksi sen silmukan alusta. Lukijat käyttävät omia perustaajuuksiaan. Säädä target, start ja duration.
* Silmukkavaellus liikkuu silmukan sisällä kahden vierekkäisen jakson mittaisen siirtymän välillä. Alkuperäiset silmukkarajat pysyvät paikoillaan. Säädä wander ja hz.
* Harmoninen kaiku käyttää neljää nuottitapahtumaa. Jokaisella on oma viive, intervalli puolisävelinä, voimakkuus ja kokonainen soundi. Myös nuotin vapautus viivästyy.
* Vektori muodostaa ROMista neljä 256 näytteen aaltoa. Analyysi käyttää enintään 24 osasäveltä ja yhtenäistää vaiheet. Luo VectorBank ennen soittoa ja säilytä se ääniä pidempään. Path on neljän xy-pisteen kiertävä reitti. Seconds määrittää kierrosajan. Ylärekisterissä voi esiintyä laskostumista.
* Muistivirhe kääntää maskin valitsemat osoitebitit aallon sisällä. Rajan ylittävä osoite palautuu alkuperäiseen. Fault säätää käsitellyn äänen osuutta.

Kyseessä on edelleen 48 kHz:n koemoottori. Vektorireitti määritetään koodissa. Käyttöliittymä ja reaaliaikainen reitin tallennus puuttuvat.
