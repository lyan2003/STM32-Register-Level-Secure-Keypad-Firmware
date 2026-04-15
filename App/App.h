#ifndef APP_H
#define APP_H

#include "Std_Types.h"

// Define the three states required by the project
typedef enum {
    STATE_LOCKED,
    STATE_UNLOCKED,
    STATE_ALARM
} SystemState_t;

// Public application functions
void App_Init(void);
void App_RunStateMachine(uint8 inputKey);

#endif // APP_H