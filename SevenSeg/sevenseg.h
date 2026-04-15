#ifndef SEVENSEG_H
#define SEVENSEG_H

#include "Std_Types.h"
#include "Gpio.h"

/* Data Pins Definitions (A to G) */
#define SEG_A GPIO_C, 0
#define SEG_B GPIO_C, 1
#define SEG_C GPIO_C, 2
#define SEG_D GPIO_C, 3
#define SEG_E GPIO_C, 4
#define SEG_F GPIO_C, 5
#define SEG_G GPIO_C, 6

/* Control Pins Definitions (Multiplexing) */
#define SEG_EN_TENS  GPIO_C, 9
#define SEG_EN_UNITS GPIO_C, 8

/* Macros for Display Logic */
#define SEV_SEG_MAX_DIGITS 2
#define SEV_SEG_NUM_PINS   7

/* Function Prototypes */
void SevenSeg_Init(void);
void SevenSeg_SetNumber(uint8 number);
void SevenSeg_Refresh(void);

#endif // SEVENSEG_H