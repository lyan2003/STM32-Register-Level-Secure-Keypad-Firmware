#include "SevenSeg.h"

/* Common-Cathode Lookup Table */
static const uint8 SevenSegDataMap[10] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66,
    0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

/* Arrays for Pins */
static const uint8 SevenSegPins[SEV_SEG_NUM_PINS][2] = {
    {SEG_A}, {SEG_B}, {SEG_C}, {SEG_D},
    {SEG_E}, {SEG_F}, {SEG_G}
};

static const uint8 SevenSegCtrlPins[SEV_SEG_MAX_DIGITS][2] = {
    {SEG_EN_UNITS}, /* Index 0: Units */
    {SEG_EN_TENS}   /* Index 1: Tens  */
};

/* State Variables */
static uint8 currentDisplayNumber = 0;
static uint8 currentDigitIndex = 0; /* 0 for Units, 1 for Tens */

void SevenSeg_Init(void) {
    uint8 i = 0;

    /* 1. Init Data Pins as Output */
    for (i = 0; i < SEV_SEG_NUM_PINS; i++) {
        Gpio_Init(SevenSegPins[i][0], SevenSegPins[i][1], GPIO_OUTPUT, GPIO_PUSH_PULL);
    }

    /* 2. Init Control Pins as Output */
    for (i = 0; i < SEV_SEG_MAX_DIGITS; i++) {
        Gpio_Init(SevenSegCtrlPins[i][0], SevenSegCtrlPins[i][1], GPIO_OUTPUT, GPIO_PUSH_PULL);
        /* Turn OFF both displays initially (HIGH turns OFF Common Cathode) */
        Gpio_WritePin(SevenSegCtrlPins[i][0], SevenSegCtrlPins[i][1], HIGH);
    }
}

void SevenSeg_SetNumber(uint8 number) {
    if (number <= 99) {
        currentDisplayNumber = number;
    }
}

/* This function must be called continuously in the main while(1) loop */
void SevenSeg_Refresh(void) {
    uint8 i = 0;
    uint8 digitValue = 0;
    uint8 bitmask = 0;

    /* Step 1: Turn OFF all Control Pins to prevent "Ghosting" */
    Gpio_WritePin(SevenSegCtrlPins[0][0], SevenSegCtrlPins[0][1], HIGH);
    Gpio_WritePin(SevenSegCtrlPins[1][0], SevenSegCtrlPins[1][1], HIGH);

    /* Step 2: Get the value for the current digit (Units or Tens) */
    if (currentDigitIndex == 0) {
        digitValue = currentDisplayNumber % 10; /* Units */
    } else {
        digitValue = currentDisplayNumber / 10; /* Tens */
    }
    bitmask = SevenSegDataMap[digitValue];

    /* Step 3: Write the segment bits */
    for (i = 0; i < SEV_SEG_NUM_PINS; i++) {
        uint8 pinState = (bitmask >> i) & 0x01;
        Gpio_WritePin(SevenSegPins[i][0], SevenSegPins[i][1], pinState);
    }

    /* Step 4: Turn ON the current Control Pin */
    Gpio_WritePin(SevenSegCtrlPins[currentDigitIndex][0], SevenSegCtrlPins[currentDigitIndex][1], LOW);

    /* Step 5: Toggle the index for the next call (0 becomes 1, 1 becomes 0) */
    currentDigitIndex = 1 - currentDigitIndex;

    /* A micro-delay just to let Proteus catch the signal properly
       (Not long enough to stop the MCU like the 30ms delay) */
    for(volatile uint32 delay = 0; delay < 1000; delay++);
}