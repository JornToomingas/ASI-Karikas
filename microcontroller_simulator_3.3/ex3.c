#include "src/all.c"
#include <stdio.h>
/*
To compile this C code with the following command,
Make sure this file is named "ex3.c", the output stays "micro_main.dll"
and you are executing the command in the folder "microcontroller_simulator_3.3"
(For WINDOWS/Linux/macOS)
    x86_64-w64-mingw32-gcc -shared -o micro_main.dll ex3.c

*/

/*
|   This is where you write the code for the microcontroller simulation.
|   "all.h" includes many functions, check that file for more detail.
*/

/*
Ülesanne ex3:
Mikrokontrolleril on 8 nuppu ja 8 lülitit. Iga lüliti kohal on LED, mis näitab
lüliti olekut: kui lüliti on all (SWT_GetValue == 1), siis LED põleb;
kui lüliti on üleval (0), siis LED kustub.
*/

__declspec(dllexport) void* main(void* p)
{
    // Initialize here.
    RGBLED_Init();
    BTN_Init();
    SWT_Init();
    LED_Init();

    while(1){
        // Your code goes here.
        for (int i = 0; i < 8; i++) {
            int state = SWT_GetValue(i); // 1 = lüliti all, 0 = üleval
            LED_SetValue(i, state);
        }

        DelayAprox10Us(1);
    }
}