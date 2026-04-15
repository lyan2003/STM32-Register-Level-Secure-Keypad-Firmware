#ifndef LED_H
#define LED_H

#include "Std_Types.h"
#include "Gpio.h"

/* Progress LEDs on PA0, PA1, PA2, PA3 */
#define LED_PROGRESS_0  GPIO_A, 0
#define LED_PROGRESS_1  GPIO_A, 1
#define LED_PROGRESS_2  GPIO_A, 2
#define LED_PROGRESS_3  GPIO_A, 3

/* Status LEDs */
#define LED_SUCCESS     GPIO_A, 4
#define LED_ALARM       GPIO_A, 5
#define LED_DOORBELL    GPIO_A, 6

/* Function Prototypes */
void Led_Init(void);
void Led_On(uint8 port, uint8 pin);
void Led_Off(uint8 port, uint8 pin);
void Led_Toggle(uint8 port, uint8 pin);

void Led_ClearProgress(void);

#endif // LED_H