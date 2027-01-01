### OS-and-system-programming
Repositoriosta löytyy harjoitusprojektien toteutukset

### Harjoitustyö 1:
## reverse.c
Ensimmäinen harjoitusprojekti sisältää lähdekoodin ohjelmaan reverse.c
Ohjelma lukee annetun inputin (joko stdin tai tidosto) ja käy läpi rivi riviltä,
jokainen rivi tallennetaan samaan arrayhyn jolle varataan dynaamisesti muistia joka rivillä,
ennen sillä hetkellä käsittelyssä olevan rivin tallentamista arrayhyn on arrayn kokoa kasvatettu sekä 
arrayn senhetkinen sisältö siirretty memmove() functio avulla loppua kohti niin että uudelle riville on tilaa
arrayn alussa johon se asetetaan.
Lopuksi käännetyn inputin sisältö tulostetaan käyttäjän valitsemaan paikkaan (tiedosto tai stdout)

- Ohjelma on compilattu komennolla "gcc -o reverse reverse.c -Wall -Werror" ilman varoituksia tai erroreita
- sekä testattu useilla eri testeillä jotka se läpäisi.
- Ohjelman toiminnallisuus on siis haluttu


### Harjoitustyö 2
## my-cat
Toisen harjoutusprojektin ensimmäinen ohjelma on my-cat.c joka tulostaa annetun syötteen stdout virtaan.
Ohjelma ottaa sisään yhden tai useamman tiedoston ja käy jokaisen läpi tulostaen niiden sisällön,
ohjelma hakee rivi kerrallaan merkit tiedostosta ja tallentaa ne dynaamisesti varattuun arrayhyn joka tulostetaan kun tiedosto on käyty loppuun.

 - Ohjelma on compilattu komennolla "gcc -o my-cat my-cat.c -Wall -Werror" ilman varoituksia tai erroreita.
 - Testaukseen on käytetty useita tiedostoja ja ohjelma onnistui niiden suorittamisessa ilman ongelmia.
 - Ohjelma toimii annetun ohjeen mukaisesti

## my-grep
Toisen harjoitusprojektin toinen ohjelma on my-grep.c jonka tehtävä on etsiä annetusta inputista (tiedosto tai stdin)
keyword jonka käyttäjä on antanut argumenttina ohjelmaan, jos ohjelma löytää vastaavan keywordin, tulostaa se koko rivin jolta keyword on löytänyt stdout:iin.
Ohjelma toimii niin että, se käy jokaisen tiedoston rivi kerrallaan ja törmätessään keywrodin ensimmäiseen merkkiin käy se sisennetyssä loopissa
läpi seuraavia kirjaimia kunnes koko keyword on löytynt tai seuraava merkki ei vastaa keywordin merkkiin.
Jos ohjelma löytää täydellisen matchin tulostaa se kyseessä olevan rivin kokonaisuudessaan standard outputtiin.

 - Ohjelma on compilattu komennolla "gcc -o my-grep my-grep.c -Wall -Werror" ilman varoituksia tai erroreita.
 - Ohjelma on myös testattu eri inputeilla ja todettu täysin toimivaksi.
 - Ohjelma toimii halutun mukaisesti


## my-zip
Kolmantena ohjelmana on toteutettu my-zip.c joka pakkaa annetun tiedoston/tiedostot RLE formaatilla (4 tavua binääriä esittää merkin määrän ja tavu 5 esittää merkin).
Ohjelma ottaa argumentteina yhden tai useamman tiedoston joka pakataan yhteen ulostulovirtaan, jos tiedostoja on useampia menetetään alkuperäisten tiedostojen uniikki muoto
kaikki annetut tiedostot käydään läpi ennen output operaatiota hakemalla rivi kerrallaan merkit.
Ohjelma käy läpi merkki kerrallaan tiedoston ja jos se löytää useamman saman merkin peräkkäin se kasvattaa laskuria kunnes merkki vaihtuu
kun sen hetkinen merkki on käyty kokonaisuudessaan läpi ohjelma siirtyy seuraavaan merkkiin. Jos seuraavalla luettavalla rivillä oleva ensimmäinen merkki on sama kuin aiemman rivin viimeinen
otetaan tämä huomioon ja jatketaan laskurin kasvatusta jotta pakkausmuoto säilyy ennallaan.
Lopuksi ohjelma tulostaa pakatun arrayn standard outputtiin,

 - Ohjelma on compilattu komennolla "gcc -o my-zip my-zip.c -Wall -Werror" ilman varoituksia tai erroreita.
 - Ohjelma on myös testattu useammalla testillä ja todettu täysin toimivaksi.
 - Ohjelma toimii halutun mukaisesti

## my-unzip
Harjoitustyö 2 vimmeinen ohjelma on my-unzip.c, ohjelma purkaa RLE pakkauksen takaisin normaaliin muotoon.
Ohjelma purkaa pakkauksen yhdestä tai useammasta tiedostosta vuorotellen, ohjelman pää looppi käsittelee tiedosotn 5 tavun paketeissa
ottamalla saadusta pakettiomäärästä neljä ensimmäistä tavua jotka muodostavat merkkien määrän sekä viidennen tavun joka on itse merkki, 
ohjelma käy binääritavut läpi ja muodostaa niistä yhden 32 bittisen kokonaisluvun joka esittää merkkien määrän.
kun sen hetkisen merkin kokonaislukumäärä on saatu kirjoitetaan tulostettavaan bufferiin kyseessä olevaa merkkiä kokonaisluvun verran ja tulostetaan stdout 
jonka jälkeen siirrytään seuraavaan pakettiin

 - Ohjelma on compilattu komennolla "gcc -o my-unzip my-unzip.c -Wall -Werror" ilman varoituksia tai erroreita.
 - Ohjelma on myös testattu useammalla testillä ja todettu täysin toimivaksi.
 - Ohjelma toimii halutulla tavalla

### Harjoitustyö 5
## pzip
Viimeisenä harjoitusprojektina on toteutettu pzip (parallel zip) joka tuottaa saman lopputuloksen my-zipin kanssa (RLE) mutta erona on se että se hyödyntää rinnakkaisuutta
luomalla useamman threadin hoitamaan pakkauksen.
Ohjelma kokoaa kaikki annetut tiedostot yhdeksi virraksi josta myöhemmin jokainen threadi saa oman osansa pakattavaksi, 
tiedosto jaetaan käytettävissä olevien thredien määrällä tasan ja jos jako jättää ylijäämää saa ensmimäiset threadit ylijäämän, jokaiselle threadille 
alustetaan myös structi jossa on niiden tarvitsemat muuttujat kuten mistä kohdasta aloitetaan, mihin lopetaan, koko luettava tiedosto.
Ohjelmassa on funktio thread_maker joka luo threadit ja antaa niille structit sekä funtion mitä ajaa, thread_maker odottaa myös kaikkien thredien valmistumista ennenkuin ohjelma jatkaa eteenpäin.
Pakkaus tapahtuu samalla tavalla kuin my-zip ohjelmassa, jokainen threadi pakkaa oman osuutensa inputista ja tallentaa structissa olevaan output arrayhyn pakatun tiedon sekä sen koon.
Combiner funktio yhdistää lopulta thredien pakkaamat osuudet yhdeksi varmistaen että vaikka jako olisi katkaissut samaa merkkiä sisältävän jonon se ydistetään yhdeksi purkamalla pakkaus kuten
my-unzipissä ja pakkamalla takaisin yhdeksi 5 tavun paketiksi.
Lopuksi yhdistetty array tulostetaan standard outputtiin.

 - Ohjelma on compilattu komennolla "gcc -o my-unzip my-unzip.c -Wall -Werror - pthread -O" ilman varoituksia tai erroreita.
 - Ohjelma on myös testattu samoilla testeillä my-zipin kanssa ja lopputulos on täysin sama.
 - pzip oli nopeampi suuremman tiedoston ajossa verrattuna my-zip ohjelmaan.
 - Parallel unzip versiota ei toteutettu mutta pzip toimii ohjeistuksen mukaisesti

