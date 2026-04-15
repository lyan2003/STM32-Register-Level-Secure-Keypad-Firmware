#include "Rcc.h"
#include "Gpio.h"
#include "Keypad.h"
#include "SevenSeg.h"

int main() {
    Rcc_Init();
    Rcc_Enable(RCC_GPIOC);
    Rcc_Enable(RCC_GPIOD);


    SevenSeg_Init();
    Keypad_Init();

    uint8 currentKey = 0xff, previousKey = 0xff;

    while (1) {
        currentKey = Keypad_Scan();



        if (currentKey != 0xff && currentKey != previousKey) {
            SevenSeg_Display(currentKey  - '0' );
        }


        previousKey = currentKey;
    }

    return 0;
}


