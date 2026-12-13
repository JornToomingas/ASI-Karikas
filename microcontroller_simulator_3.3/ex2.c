#include "src/all.c"
#include <stdio.h>
/*
To compile this C code with the following command,
Make sure this file is named "ex2.c", the output stays "micro_main.dll"
and you are executing the command in the folder "microcontroller_simulator_3.3"
(For WINDOWS/Linux/macOS)
    x86_64-w64-mingw32-gcc -shared -o micro_main.dll ex2.c

*/

/*
|   This is where you write the code for the microcontroller simulation.
|   "all.h" includes many functions, check that file for more detail.
*/

/*
Ülesanne ex2:
Mikrokontrolleril on 5 nuppu ja buzzer. Iga nupp mängib oma sagedusega ja
helitugevusega heli, nii et seda saab kasutada nagu süntesaatorit.
Nupud: u (üles), l (vasak), c (keskel), r (parem), d (alla).
*/

__declspec(dllexport) void* main(void* p)
{
    // Initialize here.
    RGBLED_Init();
    BTN_Init();
    SWT_Init();
    BZR_Init();

    // Nupud ja nende helid (sagedus Hz, amplituud 1-1000).
    char names[5]  = {'u', 'l', 'c', 'r', 'd'};
    int  freqs[5]  = {262, 294, 330, 349, 392}; // C4, D4, E4, F4, G4
    int  amps[5]   = {200, 400, 600, 800, 1000};

    while(1){
        // Your code goes here.
        int playing = -1;

        // Kui mitu nuppu on korraga all, mängib esimene leitud nupp.
        for (int i = 0; i < 5; i++) {
            if (BTN_GetValue(names[i]) == 1) {
                playing = i;
                break;
            }
        }

        if (playing >= 0) {
            BZR_SetValue(freqs[playing], amps[playing], 1);
        } else {
            BZR_SetValue(1, 1, 0); // Vaikus
        }

        DelayAprox10Us(1);
    }
}