#include "src/all.c"
#include <stdio.h>
/*
To compile this C code with the following command,
Make sure this file is named "ex4.c", the output stays "micro_main.dll"
and you are executing the command in the folder "microcontroller_simulator_3.3"
(For WINDOWS/Linux/macOS)
    x86_64-w64-mingw32-gcc -shared -o micro_main.dll ex4.c

*/

/*
Ülesandepüstitus (ex4):

Kitt-lamp (Knight Rider): 8 LED-i põlevad ükshaaval, üks valgus liigub
edasi-tagasi. Nuppudega saab kiirust ja tööd juhtida:
  - nupp "r": kiiremini (sammu aeg lüheneb 30 ms võrra, min 30 ms)
  - nupp "l": aeglasemalt (sammu aeg pikeneb 30 ms võrra, max 600 ms)
  - nupp "c": paus / jätka (edasi-tagasi liikumine seisab)
RGB LED näitab olekut: roheline = liigub, punane = pausil.

Kuna nupud võivad olla all mitu tsüklit, tuvastame vajutuse hetke
(eelmise tsükli olekuga võrdlemine), et üks vajutus muudaks ainult ühe korra.
*/

__declspec(dllexport) void* main(void* p)
{
    // Initialize here.
    RGBLED_Init();
    BTN_Init();
    SWT_Init();
    LED_Init();

    int speed_ms = 150;  // Sammu aeg millisekundites
    int paused = 0;      // 0 = liigub, 1 = pausil
    int pos = 0;         // Praegu põlev LED (0..7)
    int dir = 1;         // Liikumise suund (+1 või -1)

    int prev_r = 0, prev_l = 0, prev_c = 0; // Eelmise tsükli nupuolekud

    while(1){
        // Your code goes here.

        // 1) Nuppude lugemine (vajutuse hetk, mitte hoidmine)
        int r = BTN_GetValue('r');
        int l = BTN_GetValue('l');
        int c = BTN_GetValue('c');

        if (r == 1 && prev_r == 0 && speed_ms > 30)   speed_ms -= 30;
        if (l == 1 && prev_l == 0 && speed_ms < 600)  speed_ms += 30;
        if (c == 1 && prev_c == 0)                    paused = !paused;

        prev_r = r;
        prev_l = l;
        prev_c = c;

        // 2) Valgus liigub edasi-tagasi
        if (!paused) {
            for (int i = 0; i < 8; i++) {
                LED_SetValue(i, i == pos);
            }

            pos += dir;
            if (pos >= 7) { pos = 7; dir = -1; }
            if (pos <= 0) { pos = 0; dir = 1;  }
        }

        // 3) RGB LED näitab olekut
        if (paused) RGBLED_SetValue(255, 0, 0);   // punane
        else        RGBLED_SetValue(0, 255, 0);   // roheline

        // 4) Ajastus (RGB LED on -> DelayAprox10Us(ms) ~ ms)
        DelayAprox10Us(speed_ms);
    }
}