#include "Rcc.h"
#include "Keypad.h"
#include "SevenSeg.h"
#include "Exti.h"
#include "App.h"

int main() {
    // Initialize system clock
    Rcc_Init();

    // Initialize the entire application and all its drivers
    App_Init();

    uint8 currentKey = 0xff, previousKey = 0xff;


    while (1) {
        // Keep display alive
        SevenSeg_Refresh();

        // Scan keypad
        currentKey = Keypad_Scan();

        // If a new key is pressed, feed it to the State Machine
        if (currentKey != 0xff && currentKey != previousKey) {

            Exti_Disable(EXTI_LINE_0); // Critical Section Start (At reset + unlocked scenario)

            App_RunStateMachine(currentKey);

            Exti_Enable(EXTI_LINE_0);  // Critical Section End
        }

        previousKey = currentKey;
    }

    return 0;
}