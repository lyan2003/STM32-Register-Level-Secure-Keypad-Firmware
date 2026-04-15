#include "App.h"
#include "Rcc.h"
#include "Gpio.h"
#include "Keypad.h"
#include "SevenSeg.h"
#include "Exti.h"
#include "Led.h"
#include "Utils.h"

// Private Application Variables
static SystemState_t CurrentState = STATE_LOCKED;
static uint8 FailedAttempts = 0;
static uint8 ProgressIndex = 0;

// The correct password ("1234")
static const uint8 SecretSequence[4] = {'1', '2', '3', '4'};

// --- EXTI Interrupt Callbacks ---
static void Doorbell_Callback(void) {
    // Because we use pull-ups, the pin is LOW when pressed and HIGH when released.
    if (Gpio_ReadPin(GPIO_B, 1) == LOW) {
        Led_On(LED_DOORBELL);  // Turn ON while held

    } else {
        Led_Off(LED_DOORBELL); // Turn OFF when let go
    }
}

static void EmergencyReset_Callback(void) {
    // Force reset terminal
    CurrentState = STATE_LOCKED;
    FailedAttempts = 0;
    ProgressIndex = 0;
    SevenSeg_SetNumber(FailedAttempts);
    Led_ClearProgress();
    Led_Off(LED_ALARM);
    Led_Off(LED_SUCCESS);
}

// Application Initialization
void App_Init(void) {
    // Clocks
    Rcc_Enable(RCC_GPIOC); // 7-Segment
    Rcc_Enable(RCC_GPIOD); // Keypad
    Rcc_Enable(RCC_GPIOB); // Buttons
    Rcc_Enable(RCC_GPIOA); // LEDs
    Rcc_Enable(RCC_SYSCFG); 

    // Hardware Modules
    Keypad_Init();
    SevenSeg_Init();
    Led_Init();

    // 3. EXTI Buttons
    Gpio_Init(GPIO_B, 0, GPIO_INPUT, GPIO_PULL_UP);
    Gpio_Init(GPIO_B, 1, GPIO_INPUT, GPIO_PULL_UP);
    Exti_Init(EXTI_LINE_0, EXTI_PORT_B, EXTI_EDGE_FALLING, EmergencyReset_Callback);
    Exti_Init(EXTI_LINE_1, EXTI_PORT_B, EXTI_EDGE_BOTH, Doorbell_Callback);

    Exti_Enable(EXTI_LINE_0);
    Exti_Enable(EXTI_LINE_1);

    // Initial System State
    SevenSeg_SetNumber(FailedAttempts);
}

// The Mealy State Machine
void App_RunStateMachine(uint8 inputKey) {
    // A Mealy machine determines output and next state based on Current State AND Input
    
    switch (CurrentState) {
        
        case STATE_LOCKED:
            // Check the input
            if (inputKey == SecretSequence[ProgressIndex]) {
                // Event: Valid Sequence Input
                ProgressIndex++;
                Led_On(GPIO_A, ProgressIndex - 1); // Update progress indicator
                
                // Condition Check
                if (ProgressIndex == 4) { // Sequence Complete
                    delay_ms(500);
                    CurrentState = STATE_UNLOCKED;
                    ProgressIndex = 0;
                    Led_ClearProgress();
                    Led_On(LED_SUCCESS);
                }
            } else {
                // Event: Invalid Sequence Input
                ProgressIndex = 0;
                Led_ClearProgress();
                FailedAttempts++;
                SevenSeg_SetNumber(FailedAttempts);
                
                // Condition Check
                if (FailedAttempts >= 5) {
                    CurrentState = STATE_ALARM;
                    Led_On(LED_ALARM);
                }
            }
            break;

        case STATE_UNLOCKED:
            if (inputKey == 'A') { // 'A' (= '/' on keypad) is the "Lock Command"
                CurrentState = STATE_LOCKED;
                Led_Off(LED_SUCCESS);
            }
            // All other sequence inputs are ignored
            break;

        case STATE_ALARM:
            // Inputs are ignored. Only the EmergencyReset_Callback
            break;
    }
}