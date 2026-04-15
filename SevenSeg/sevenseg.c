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
    if (number > 99) {
        number = 99; // Cap the maximum value
    }
    currentDisplayNumber = number;
}

void SevenSeg_Refresh(void) {
    // Extract tens and units digits
    uint8 units = currentDisplayNumber % 10;
    uint8 tens  = currentDisplayNumber / 10;
    uint8 i;

    // ==========================================
    // 1. Render Units Digit
    // ==========================================

    // Blank both displays to prevent ghosting
    Gpio_WritePin(SEG_EN_TENS, HIGH);
    Gpio_WritePin(SEG_EN_UNITS, HIGH);

    // Write units data to the bus (A-G)
    uint8 unitsMask = SevenSegDataMap[units];
    for (i = 0; i < 7; i++) {
        Gpio_WritePin(SevenSegPins[i][0], SevenSegPins[i][1], (unitsMask >> i) & 0x01);
    }

    // Enable units display and wait
    Gpio_WritePin(SEG_EN_UNITS, LOW);
    for(volatile uint32 delay = 0; delay < 2000; delay++);

    // ==========================================
    // 2. Render Tens Digit
    // ==========================================

    // Blank units display before changing data
    Gpio_WritePin(SEG_EN_UNITS, HIGH);

    // Write tens data to the bus (A-G)
    uint8 tensMask = SevenSegDataMap[tens];
    for (i = 0; i < 7; i++) {
        Gpio_WritePin(SevenSegPins[i][0], SevenSegPins[i][1], (tensMask >> i) & 0x01);
    }

    // Enable tens display and wait
    Gpio_WritePin(SEG_EN_TENS, LOW);
    for(volatile uint32 delay = 0; delay < 2000; delay++);

    // Blank tens display before exiting the function
    Gpio_WritePin(SEG_EN_TENS, HIGH);
}