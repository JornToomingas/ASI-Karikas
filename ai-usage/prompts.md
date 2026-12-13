# Kasutatud *prompt*id ja saadud vastused

## Prompt

Ma olen `microcontroller_simulator_3.3` kaustas ja tahan oma `ex1.c`
faili kompileerida. Mis käsu ma pean kasutama ja kuidas ma pärast
kontrollin, kas kõik töötab?

### Vastus

Kui oled juba `microcontroller_simulator_3.3` kaustas, saad faili
kompileerida järgmise käsuga:

``` bash
gcc -shared -o micro_main.dll ex1.c
```

See loob sinu C-failist DLL-faili nimega `micro_main.dll`, mida
simulaator kasutab. Kui terminal ei näita ühtegi veateadet, on
kompileerimine tõenäoliselt õnnestunud.

Seejärel käivita simulaator:

``` bash
./microcontroller_simulator_3.3.exe
```

Kui simulaator käivitub ja leiab DLL-faili, peaksid nägema terminalis
vastavaid teateid programmi laadimise kohta.

## Prompt

Ma proovisin kompileerida oma `ex1.c` faili, aga kuidas ma saan aru, kas
GCC kompileeris selle õigesti ja mida tähendab see, kui terminalis ei
tule üldse mingit vastust?

### Vastus

GCC ei pruugi eduka kompileerimise korral midagi terminalis kuvada. Kui
veateateid ei ilmu, on kompileerimine tavaliselt õnnestunud.

Kontrollimiseks saab kasutada käsku:

``` bash
ls -l micro_main.dll
```

See näitab, kas `micro_main.dll` fail on olemas ja millal seda viimati
muudeti. Kui fail on olemas, saab simulaatori käivitada:

``` bash
./microcontroller_simulator_3.3.exe
```

Kui simulaator leiab DLL-faili ja laadib programmi edukalt, peaks
terminalis ilmuma teade `program file found (.dll)` ning
`main function found`.

## Prompt

Mul GCC töötab ja kompileerimine ei anna errorit, aga kuidas ma tean,
kas ta kasutab ikka minu uut koodi või vana DLL-faili?

### Vastus

GCC kirjutab kompileerimisel uue DLL-faili sama nimega üle.
Kontrollimiseks võid vaadata faili muutmise aega:

``` bash
ls -l micro_main.dll
```

Kui fail on uuendatud, käivita simulaator uuesti. Jälgi terminali
väljundit ja kontrolli simulaatoris, kas sinu koodis tehtud muudatused
on näha. Kui muudatusi ei ilmu, veendu, et kompileerid õiget C-faili ja
käivitad simulaatori samast kaustast.

## Prompt

Kuidas ma saan C nupu vajutamist kontrollida? Mul on vaja, et LED
muudaks värvi ainult siis, kui ma seda nuppu vajutan.

### Vastus

Selleks tuleb kõigepealt nupud lähtestada funktsiooniga `BTN_Init()`.
Seejärel saab kasutada funktsiooni `BTN_GetValue('C')`, mis kontrollib
nupu C olekut.

Näiteks:

``` c
if (BTN_GetValue('C') == 1) {
    RGBLED_SetValue(0, 0, 255);
}
else {
    RGBLED_SetValue(255, 255, 0);
}
```

Selles näites on LED tavaliselt kollane ja nupu C vajutamisel muutub
siniseks. Kontroll toimub pidevalt, kui see kood asub `while(1)` tsükli
sees.

## Prompt

Mul RGB LED ei kuva päris seda värvi, mida tahan. Kuidas need RGB
väärtused töötavad ja millised numbrid ma pean panema näiteks sinise või
kollase jaoks?

### Vastus

RGB LED kasutab kolme väärtust: punane (`red`), roheline (`green`) ja
sinine (`blue`). Iga väärtus võib olla vahemikus 0 kuni 255. Nende
väärtuste kombineerimisel saad erinevaid värve.

Näiteks:

``` c
RGBLED_SetValue(255, 0, 0);   // Punane
RGBLED_SetValue(0, 255, 0);   // Roheline
RGBLED_SetValue(0, 0, 255);   // Sinine
RGBLED_SetValue(255, 255, 0); // Kollane
```

Kui soovid näiteks kollast värvi, peavad punane ja roheline olema
maksimumis ning sinine nullis.

## Prompt

Kui ma saan terminalis mingi errori, et faili ei leita või include ei
tööta, siis mida peaksin esimesena kontrollima?

### Vastus

Kõigepealt kontrolli, millises kaustas terminal asub. Seda saad teha
käsuga:

``` bash
pwd
```

Seejärel kontrolli, kas vajalikud failid ja kaustad on olemas:

``` bash
ls
```

Kui kasutad koodis `#include "src/all.c"`, peab `src` kaust olema olemas
ja sisaldama vajalikku faili. Samuti kontrolli, kas kompileerid õiget
C-faili ning kas kasutad õiget failinime.
