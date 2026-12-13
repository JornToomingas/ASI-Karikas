#include "src/all.c"
#include <stdio.h>
/*
To compile this C code with the following command,
Make sure this file is named "ex1.c", the output stays "micro_main.dll"
and you are executing the command in the folder "microcontroller_simulator_3.3"
(For WINDOWS/Linux/macOS)
    x86_64-w64-mingw32-gcc -shared -o micro_main.dll ex1.c

*/

/*
|   This is where you write the code for the microcontroller simulation.
|   "all.h" includes many functions, check that file for more detail.
*/

/*
Ülesanne ex1:
RGB LED muudab värvi punase, rohelise ja sinise vahel tsüklis.
Värvid muutuvad sujuvalt (fade), üks tsükkel on punane -> roheline -> sinine -> punane.
*/

// Liigu ühest värvist teise lineaarselt. steps = sammude arv, iga samm ~10 ms.
void fade(int r1, int g1, int b1, int r2, int g2, int b2, int steps)
{
    for (int i = 0; i <= steps; i++) {
        int r = r1 + (r2 - r1) * i / steps;
        int g = g1 + (g2 - g1) * i / steps;
        int b = b1 + (b2 - b1) * i / steps;
        RGBLED_SetValue(r, g, b);
        DelayAprox10Us(10); // RGB LED on -> DelayAprox10Us(ms) ~ 10 ms
    }
}

__declspec(dllexport) void* main(void* p)
{
    // Initialize here.
    RGBLED_Init();
    BTN_Init();
    SWT_Init();

    while(1){
        // Your code goes here.
        fade(255, 0, 0,   0, 255, 0, 100);   // punane -> roheline
        fade(0, 255, 0,   0, 0, 255, 100);   // roheline -> sinine
        fade(0, 0, 255,   255, 0, 0, 100);   // sinine -> punane
    }
}