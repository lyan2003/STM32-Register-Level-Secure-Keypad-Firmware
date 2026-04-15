# Secure Keypad System: Register-Level STM32 Implementation

## Project Overview
This project implements a secure hardware keypad system using a direct register-level approach on the STM32 microcontroller. The architecture is designed to interface with external hardware via modular drivers, handle asynchronous events through hardware interrupts, and govern core system behavior using a precise Mealy State Machine.

## Hardware Interfacing & Peripherals
The system relies on custom-built, modular driver functions for the following physical components:

### 1. Input Peripherals
* **4x4 Matrix Keypad (GPIO):** Polled input device for sequence entry.
* **External Buttons (EXTI):**
  * **Emergency Reset:** Configured as a high-priority external interrupt. Forces the system out of any error state, clears all buffers, and resets the terminal to the initial locked state.
  * **Door Bell:** Configured as an external interrupt. Triggers a momentary output action (pulsing a specific LED) without disrupting the current state or input progress of the keypad lock.
* **DPST Switch (Simulation Hardware):** A Double Pole Single Throw switch integrated specifically for priority stress-testing. It enables the simultaneous triggering of keypad polling and the EXTI Emergency Reset to physically verify NVIC preemption logic.

### 2. Output Displays
* **7-Segment Display:** Strictly dedicated to displaying the current number of failed unlock attempts (ranging from 0 to 10).
* **LED Status Indicators:**
  * **Progress Bar:** Visualizes the progress of the unlocking sequence (one LED illuminates per correctly entered digit).
  * **State Indicators:** Dedicated LEDs mapped to system states ("Success/Unlocked" and "Alarm/Lockout").

## System Logic: Mealy State Machine
The core system architecture is strictly governed by a Mealy State Machine, ensuring that all outputs and state transitions are deterministically evaluated based on both the current state and the current inputs.

### State: LOCKED (Initial State)
* **Event: Valid Sequence Input Detected**
  * **Output:** Update progress indicator.
  * **Condition:** * If `Sequence_Complete` is TRUE -> Transition to **UNLOCKED** (and clear progress).
    * If `Sequence_Complete` is FALSE -> Remain in **LOCKED**.
* **Event: Invalid Sequence Input Detected**
  * **Output:** Clear progress indicator, register a sequence failure, update 7-segment failure display.
  * **Condition:**
    * If `Lockout_Threshold_Reached` (10 attempts) is TRUE -> Transition to **ALARM**.
    * If `Lockout_Threshold_Reached` is FALSE -> Remain in **LOCKED**.
* **Event: Door Bell Triggered (Asynchronous)**
  * **Output:** Pulse doorbell indicator.
  * **Next State:** Remain in **LOCKED** (Sequence progress remains unaffected).

### State: UNLOCKED
* **Event: Lock Command Triggered**
  * **Output:** Clear success indicator.
  * **Next State:** Transition to **LOCKED**.
* **Event: Any Sequence Input Detected**
  * **Output:** None (Ignored).
  * **Next State:** Remain in **UNLOCKED**.

### State: ALARM
* **Event: Emergency Reset Triggered (Asynchronous)**
  * **Output:** Clear alarm indicator, clear sequence progress, reset failure history (7-segment to 0).
  * **Next State:** Transition to **LOCKED**.
* **Event: Any Sequence Input Detected**
  * **Output:** None (Ignored).
  * **Next State:** Remain in **ALARM**.

---

## Software Architecture & Directory Structure
The codebase follows a strict layered architecture to ensure modularity, separating hardware-specific registers from application logic.

```text
project2-sbe27_embedded/
│
├── App/                  # Application Layer (Mealy State Machine logic)
├── Exti/                 # MCAL: External Interrupt driver
├── Gpio/                 # MCAL: General Purpose I/O driver
├── Rcc/                  # MCAL: Reset and Clock Control driver
├── Keypad/               # HAL: 4x4 Matrix Keypad driver
├── LEDs/                 # HAL: Status and Progress LED driver
├── SevenSeg/             # HAL: 7-Segment display driver
├── include/              # Public header files for all modules
├── src/                  # Source files implementation
├── Lib/                  # External libraries and common utilities
├── Protues Circuits/     # Proteus simulation files (.pdsprj)
├── cmake/                # CMake configuration files
├── cmake-build-debug/    # Build output directory
└── STM32-base/           # Core STM32 startup code and linker scripts
```

## System Demonstration

The following video demonstrates the complete hardware simulation, including:
- Standard sequence entry
- Doorbell interrupt handling during active input
- Priority Emergency Reset functionality during system lockout


https://github.com/user-attachments/assets/b3b8f90d-252e-475f-8127-58686d4382db


---

## Build and Execution Instructions

### 1. Prerequisites
Ensure a valid ARM cross-compiler toolchain is installed on your system:
- `arm-none-eabi-gcc`
- `CMake` (version 3.10 or higher)

### 2. Compilation
Navigate to the project root directory and execute the following commands:

**Generate build files:**
```bash
cmake -B cmake-build-debug
```

**Build the project:**
```bash
cmake --build cmake-build-debug
```
