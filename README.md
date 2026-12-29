# Muistikuva · ROM 01

Kokeellinen nelikerroksinen PCM-syntikka. C++17-äänimoottori ja komentorivirenderöijä, ei vielä VST3-versiota. Yksi Voice vastaa yhtä nuottia. Lukunopeus seuraa mitattua perustaajuutta. Lineaarinen interpolointi jättää korkeisiin ääniin tarkoituksella hieman karheutta.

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
