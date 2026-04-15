#include "Led.h"

void Led_Init(void) {

    Gpio_Init(LED_PROGRESS_0, GPIO_OUTPUT, GPIO_PUSH_PULL);
    Gpio_Init(LED_PROGRESS_1, GPIO_OUTPUT, GPIO_PUSH_PULL);
    Gpio_Init(LED_PROGRESS_2, GPIO_OUTPUT, GPIO_PUSH_PULL);
    Gpio_Init(LED_PROGRESS_3, GPIO_OUTPUT, GPIO_PUSH_PULL);
    Gpio_Init(LED_SUCCESS,    GPIO_OUTPUT, GPIO_PUSH_PULL);
    Gpio_Init(LED_ALARM,      GPIO_OUTPUT, GPIO_PUSH_PULL);
    Gpio_Init(LED_DOORBELL,   GPIO_OUTPUT, GPIO_PUSH_PULL);

    Led_Off(LED_PROGRESS_0);
    Led_Off(LED_PROGRESS_1);
    Led_Off(LED_PROGRESS_2);
    Led_Off(LED_PROGRESS_3);
    Led_Off(LED_SUCCESS);
    Led_Off(LED_ALARM);
    Led_Off(LED_DOORBELL);
}

void Led_On(uint8 port, uint8 pin) {
    Gpio_WritePin(port, pin, HIGH);
}

void Led_Off(uint8 port, uint8 pin) {
    Gpio_WritePin(port, pin, LOW);
}

void Led_Toggle(uint8 port, uint8 pin) {

    if (Gpio_ReadPin(port, pin) == HIGH) {
        Gpio_WritePin(port, pin, LOW);
    } else {
        Gpio_WritePin(port, pin, HIGH);
    }
}

void Led_ClearProgress(void) {
    Led_Off(LED_PROGRESS_0);
    Led_Off(LED_PROGRESS_1);
    Led_Off(LED_PROGRESS_2);
    Led_Off(LED_PROGRESS_3);
}