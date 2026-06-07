# Register-Level Secure Keypad Controller Firmware

A production-grade, register-level bare-metal firmware solution engineered for an STM32 ARM Cortex-M microcontroller. This project demonstrates modular layered software architecture, custom low-level peripheral hardware driver design (MCAL and HAL), asynchronous event handling via nested vectored interrupt controllers (NVIC), and rigid core behavioral governance utilizing a deterministic Mealy State Machine.

### Project Demonstration and Simulation Walkthrough
The implementation highlights complete real-time execution logs, keypad matrix scanning, doorbell interrupt preemption, and high-priority emergency hardware reset functionality under system lockout scenarios:
* **[Watch System Walkthrough and Simulation Video](https://github.com/user-attachments/assets/b3b8f90d-252e-475f-8127-58686d4382db)**

---

## System Architecture

The software stack enforces strict separation of concerns, ensuring hardware-register boundaries do not leak into upper application logic layers. It is divided into three primary abstract operational domains:

```text
+-------------------------------------------------------------------------+
|                          APPLICATION LAYER                              |
|          (Mealy State Machine Core Logic & Sequential Verification)     |
+-------------------------------------------------------------------------+
                                    |
                                    v
+-------------------------------------------------------------------------+
|                  HAL (HARDWARE ABSTRACTION LAYER)                       |
|           (4x4 Keypad Driver, 7-Segment Driver, LED Bar Arrays)         |
+-------------------------------------------------------------------------+
                                    |
                                    v
+-------------------------------------------------------------------------+
|                MCAL (MICROCONTROLLER ABSTRACTION LAYER)                 |
|                   (GPIO Controller, EXTI Engine, RCC)                   |
+-------------------------------------------------------------------------+

```

### 1. Hardware Interfacing and Low-Level Drivers

* **4x4 Matrix Keypad Driver (HAL):** Implements an optimized, non-blocking row-scanning and column-reading polling algorithm executing directly over raw GPIO pin states.
* **External Interrupts and Preemption Engine (MCAL/NVIC):**
* **Emergency Hardware Reset:** Mapped as a top-tier priority asynchronous external interrupt (`EXTI`). Configured at the NVIC level to preempt any active runtime loop or lower-priority interrupt, forcefully flushing security buffers, resetting error histories, and returning the system to a clean state.
* **Asynchronous Door Bell Input:** Configured as a lower-priority external interrupt (`EXTI`). Executes immediate momentary actions (toggling buzzer/LED telemetry lines) using non-blocking triggers without introducing system jitter or altering active keypad tracking indices.


* **DPST Verification Switch:** Integrated into simulation topologies specifically to perform strict priority stress-testing, physically proving correct NVIC hardware interrupt nesting and preemption logic.
* **Output Peripheral Interfaces (HAL):**
* **7-Segment Display Subsystem:** Directly translates software integers into multiplexed hardware pin mappings to output live failed unlock counts (bounded between 0 and 10).
* **LED Array Status Framework:** Acts as a localized visual progress bar (lighting up individual steps upon correct sequence detection) while maintaining dedicated physical lines for static macro states (Unlocked Success / Active Alarm Lockout).



---

## Core System Logic: Mealy State Machine

The firmware is entirely governed by a state machine architecture where transitions and instantaneous outputs are calculated dynamically based on both the current status and real-time inputs.

```text
                    +--------------------+
                    |                    |
                    v                    | (Emergency Reset /
             +--------------+            |  Clear Alarm)
             |    LOCKED    |------------+
             +--------------+
               |          ^
(Valid Input / |          | (Invalid Input /
Seq Complete)  |          | Lockout Threshold Reached)
               v          |
        +----------+  +-----------+
        | UNLOCKED |  |   ALARM   |
        +----------+  +-----------+

```

### 1. State: LOCKED (Initial Security State)

* **Event: Valid Sequence Token Processed**
* **Output Action:** Increment security sequence progress indicators.
* **Evaluated Condition:** If `Sequence_Complete` evaluates to TRUE, transition to the **UNLOCKED** state and clear tracking progress. If FALSE, remain in the **LOCKED** state.


* **Event: Invalid Sequence Token Processed**
* **Output Action:** Immediately flush sequence progress arrays, increment global failure counter variables, and update the 7-segment display.
* **Evaluated Condition:** If `Lockout_Threshold_Reached` (10 consecutive failures) evaluates to TRUE, transition to the **ALARM** state. If FALSE, remain in the **LOCKED** state.


* **Event: Asynchronous Door Bell Triggered**
* **Output Action:** Pulse target doorbell status line.
* **Next State:** Remain in **LOCKED** state; execution guarantees zero disruption to active sequence input memory.



### 2. State: UNLOCKED

* **Event: Remote/Local Lock Command Asserted**
* **Output Action:** Flush success telemetry and status line drivers.
* **Next State:** Transition cleanly to the **LOCKED** state.


* **Event: Sequential Input Stream Sampled**
* **Output Action:** Subsystem actively discards inputs.
* **Next State:** Remain in **UNLOCKED** state.



### 3. State: ALARM (Lockout Mode)

* **Event: High-Priority Emergency Reset Asserted**
* **Output Action:** Terminate alarm indicator signals, clear current sequence progress, and clear security failure logs (restoring the 7-segment metric to 0).
* **Next State:** Transition cleanly back to the **LOCKED** state.


* **Event: Sequential Input Stream Sampled**
* **Output Action:** Subsystem actively isolates inputs.
* **Next State:** Remain in **ALARM** state.



---

## System Demonstration

This section showcases the actual execution output of the integrated system.

The following video demonstrates the complete hardware simulation, including:

* Standard sequence entry
* Doorbell interrupt handling during active input
* Priority Emergency Reset functionality during system lockout

https://github.com/user-attachments/assets/b3b8f90d-252e-475f-8127-58686d4382db

---

## Key Engineering Standards Applied

* **Register-Level Portability:** Built entirely without standard abstraction libraries (No HAL/LL packages), manipulating peripheral behavior directly through precise base addresses and offset bitmasks.
* **Const Correctness and Memory Bound Safety:** Critical hardware control variables use explicit pointers configured with immutable types (`const`) wherever parameters require read-only execution constraints.
* **Deterministic Timing Alignment:** Core logic maps memory layouts cleanly using localized packaging attributes to ensure compiler-independent memory alignment.
* **Secure Data Hiding:** Peripheral sequence buffers and state tracking configurations are bound natively to source file scopes via `static` linkers, eliminating global variable vulnerabilities.

---

## Repository Directory Tree

```text
project2-secure-keypad-firmware/
├── App/                      # Application Layer (Mealy State Machine Core)
├── Gpio/                     # MCAL: Low-Level General Purpose I/O Driver
├── Exti/                     # MCAL: Asynchronous External Interrupt Driver
├── Rcc/                      # MCAL: Reset and Clock Control Initialization
├── Keypad/                   # HAL: 4x4 Matrix Keypad Hardware Sub-Driver
├── LEDs/                     # HAL: Visual Array and Progress Bar Interfaces
├── SevenSeg/                 # HAL: Multiplexed 7-Segment Output Sub-Driver
├── include/                  # Global Firmware Public Configurations
├── src/                      # Master Source Code Translation Units
├── Lib/                      # Shared System Infrastructure and Primitive Types
├── Protues Circuits/         # Hardware Schematic Simulation Topology Layouts
├── cmake/                    # Structural Build Toolchain Directives
└── STM32-base/               # Cortex-M Startup Vectors and Linker Scripts

```

---

## Toolchain Setup and Deployment

### Prerequisites

* Cross-Compiler: GNU Arm Embedded Toolchain (`arm-none-eabi-gcc`).
* Build System: CMake (version 3.10 or higher).
* Hardware Simulation Target: Proteus Design Suite (for schematic emulation).

### Build Pipeline

1. Clone the hardware repository layout:
```bash
git clone git@github.com:lyan2003/STM32-Register-Level-Secure-Keypad-Firmware.git

```


2. Navigate to the project root directory and trigger CMake tracking variables:
```bash
cmake -B cmake-build-debug

```


3. Execute compilation pipelines to output the binary images:
```bash
cmake --build cmake-build-debug

```


4. Load the compiled target `.hex` or `.bin` artifact directly into your STM32 simulation model or physical development board.

```
