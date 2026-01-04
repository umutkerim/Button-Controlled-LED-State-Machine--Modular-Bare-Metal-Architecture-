# Button-Controlled-LED-State-Machine

Bare-metal STM32 project implementing a state machine with dual-button control, modular architecture, PWM-based LED frequency and brightness modes, and UART reporting.

This project is a bare-metal embedded application developed on an STM32 microcontroller. It demonstrates a deterministic state machine architecture using dual-button interaction, PWM-based LED control, and UART system reporting.

## Features
- Bare-metal firmware (no RTOS)
- Deterministic state machine design
- Dual-button control with time-based behavior
- PWM-based LED frequency control (1 Hz, 2 Hz, 10 Hz)
- PWM-based LED brightness control
- UART system status reporting
- Modular and layered firmware architecture
- Static memory allocation (no malloc/free)
- Custom hardware design using Altium Designer

## System Behavior

### IDLE State
- LED operates in idle mode using PWM.
- If both buttons are pressed simultaneously:
  - 1–3 seconds → System enters Frequency Mode (1 Hz).
  - ≥ 3 seconds → UART message is sent and the system remains in IDLE.

### Frequency Mode
- LED blinks at selectable frequencies: 1 Hz, 2 Hz, 10 Hz.
- Upper and lower buttons change the active frequency.
- Button actions are rate-limited (150 ms).
- Simultaneous button press (1–3 seconds) switches to Brightness Mode.

### Brightness Mode
- LED brightness is controlled via PWM duty cycle.
- Upper and lower buttons increase or decrease brightness.
- Continuous button press enables fast and smooth transitions.
- No hard lock is applied to allow responsive adjustment.

### Global Behavior
- In any mode, pressing both buttons for ≥ 3 seconds sends a system status message via UART.

## Software Architecture

The firmware is designed using a modular and reusable architecture. The `main.c` file is kept minimal and is only responsible for system initialization and calling the project-level execution logic.

### Project/
- Contains the main application logic
- Implements `Project_SetupUnit()` and `Project_Executer()`
- Manages the overall system flow and state transitions

### Common/
- Reusable and platform-independent components
- Includes callback handlers, timer registration, UART utilities, brightness control, and digital I/O abstractions
- Provides shared headers via `Libraries.h`

### Libraries/
- High-level functional modules such as LED and Button handling
- Encapsulates hardware interaction and behavior logic
- State machine behavior is distributed across LED and Button modules using clear case-based control flows

This structure allows the core application logic to remain independent from low-level hardware details and enables easy reuse across projects. Dynamic memory allocation is intentionally avoided; all modules use static allocation to ensure deterministic behavior.

## Hardware Design
- Custom schematic and PCB designed using Altium Designer
- Button circuits implemented using external pull-down resistors
- LED driven via a PWM-capable MCU pin
- UART interface exposed for debugging and system reporting
- Custom Altium libraries were created for passive components and devices used in the design

> Note: This is my first project using Altium Designer. Some DRC warnings may be present; the design is shared to demonstrate the overall hardware approach.

## System Configuration
- The system currently runs using the internal HSI oscillator
- Clock configuration was chosen to keep the design simple and self-contained
- The firmware is compatible with an external HSE (8 MHz) clock source and can be adapted with minimal configuration changes

## Design Principles
- Deterministic behavior through event-driven state machine architecture
- No dynamic memory allocation; all resources are statically allocated
- Bare-metal implementation to maintain full control over timing
- Clear separation between hardware drivers and application logic

## Build & Flash
- IDE: STM32CubeIDE
- Toolchain: GCC ARM
- Target: STM32F407VET6

Build the project and flash it to the target board. UART output can be monitored using a serial terminal.