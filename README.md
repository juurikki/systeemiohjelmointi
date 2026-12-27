Harjoitusprojektit 1 ja 2 LUT-yliopiston kurssille CT30A3370 Käyttöjärjestelmät ja systeemiohjelmointi.

Kaikkien tämän repon lähdekooditiedostojen on testattu kääntyvän `gcc`-kääntäjän versiolla 16.2.1 lipuilla `-Wall` ja `-Werror`.

Projektissa 1 toteutettiin ohjelma `reverse`.

`reverse [file1 [file2]]` lukee tekstitiedoston `file1` sisällön riveittäin ja tulostaa rivit tiedostoon `file2`. 
Jos argumenttia `file2` ei anneta, tuloste menee `stdout`-virtaan. Jos argumenttia `file1` ei anneta, syöte otetaan `stdin`-virrasta.

Projektissa 2 toteutettiin ohjelmat `my-cat`, `my-grep`, `my-zip` ja `my-unzip`, jotka toteuttavat vastaavan 
nimiset Unix-sukuisten käyttöjärjestelmien perusohjelmat hyvin rajatulla toiminnallisuudella.

`my-cat [file ...]` lukee sille annetut tiedostot ja tulostaa niiden sisällön `stdin`-virtaan. Jos tiedostoja on useita, 
ne kaikki tulostetaan peräkkäin. Jos yhtään tiedostoa ei anneta, ohjelma ei tulosta mitään. 

`my-grep searchterm [file ...]` etsii argumenttina `searchterm` annettujen tiedostojen jokaiselta riviltä, ja tulostaa `stdout`-virtaan 
kaikki sellaiset rivit, jolta hakutermi löytyy. Jos tiedostoja ei anneta, ohjelma lukee rivit `stdin`-virrasta.

`my-zip file [file2 ...]` pakkaa yhden tai useamman tekstitiedoston yksinkertaisella jaksonpituuskoodauksella ja tulostaa koodatun datan `stdout`-virtaan. 

`my-unzip file [file2 ...]` purkaa yhden tai useamman `my-zip`-ohjelmalla pakatun tiedoston alkuperäiseksi tekstiksi ja tulostaa sen `stdout`-virtaan. 
