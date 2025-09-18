# AI-Blink Project Functional Specification

## Project Overview

**Project Name:** AI-Blink
**Target Hardware:** Adafruit HUZZAH32 – ESP32 Feather Board
**Primary Purpose:** ESP32-based LED control system with AI capabilities
**Development Framework:** ESP-IDF 5.5.1

## Functional Requirements

### Core Functionality

#### LED Control System
- **FR-001:** System shall control onboard LED connected to GPIO 13
- **FR-002:** System shall implement exactly 4 distinct LED patterns:
  - **Pattern 1 (Default):** Steady on (100% brightness)
  - **Pattern 2:** Slow blink (1Hz, 50% duty cycle)
  - **Pattern 3:** Medium blink (2Hz, 50% duty cycle, 0.5s cycle)
  - **Pattern 4:** Pulse fade (0.5Hz breathing effect, 0-100% brightness cycle, 2s cycle)
- **FR-003:** System shall automatically start with Pattern 1 when powered on
- **FR-004:** System shall cycle through patterns in order: 1→2→3→4→1→2...

#### Input Control
- **FR-005:** System shall monitor external button on GPIO 12 for pattern cycling
- **FR-006:** System shall advance to next pattern each time button is pressed
- **FR-007:** System shall debounce button inputs (minimum 200ms debounce time)
- **FR-008:** System shall support interrupt-driven input handling for immediate response
- **FR-009:** System shall wrap around to Pattern 1 after Pattern 4 is active

#### Pattern Management
- **FR-010:** System shall store all 4 LED patterns in flash memory
- **FR-011:** System shall maintain current pattern index in NVS for persistence
- **FR-012:** System shall restore last active pattern on power-up (optional feature)
- **FR-013:** System shall provide immediate pattern switching without interruption

### Communication Features

#### Serial Communication
- **FR-014:** System shall provide serial console interface for debugging
- **FR-015:** System shall accept commands via UART for pattern control
- **FR-016:** System shall output status information via serial interface

### Configuration Management

#### Runtime Configuration
- **FR-017:** System shall allow runtime parameter adjustment (Future Enhancement)
- **FR-018:** System shall validate configuration parameters
- **FR-019:** System shall provide configuration persistence in NVS

#### Calibration Features
- **FR-020:** System shall support LED brightness calibration (Future Enhancement)
- **FR-021:** System shall compensate for temperature effects on LED performance (Future Enhancement)
- **FR-022:** System shall provide automatic gain control for consistent brightness (Future Enhancement)

## Non-Functional Requirements

### Performance Requirements
- **NFR-001:** LED control shall have <1ms response time to input changes
- **NFR-002:** System shall maintain stable operation for 24/7 continuous use
- **NFR-003:** PWM frequency shall be >1kHz to prevent LED flicker
- **NFR-004:** System startup time shall be <2 seconds

### Power Management
- **NFR-005:** System shall support sleep modes for power conservation
- **NFR-006:** Current consumption in active mode: <100mA
- **NFR-007:** Current consumption in sleep mode: <20mA
- **NFR-008:** System shall support battery-powered operation

### Reliability Requirements
- **NFR-009:** System shall have watchdog timer protection
- **NFR-010:** System shall recover gracefully from power interruptions
- **NFR-011:** System shall validate GPIO states on startup
- **NFR-012:** System shall provide error logging and diagnostics

### Usability Requirements
- **NFR-013:** System shall provide clear visual feedback via LED patterns
- **NFR-014:** System shall have intuitive button control schemes
- **NFR-015:** System shall provide status indication during operation

## User Stories

### Basic User
- **US-001:** As a basic user, I want the LED to start with a steady light when powered on
- **US-002:** As a basic user, I want to cycle through 4 different LED patterns by pressing the external button
- **US-003:** As a basic user, I want the system to immediately change patterns when I press the button
- **US-004:** As a basic user, I want the patterns to cycle continuously (after pattern 4, return to pattern 1)

### Advanced User
- **US-005:** As an advanced user, I want to know the specific characteristics of each pattern:
  - Pattern 1: Steady on (100% brightness)
  - Pattern 2: Slow blink (1Hz, 50% duty cycle, 1s cycle)
  - Pattern 3: Medium blink (2Hz, 50% duty cycle, 0.5s cycle)
  - Pattern 4: Pulse fade (0.5Hz breathing effect, 2s cycle)

### Developer
- **US-006:** As a developer, I want to debug the system via serial console
- **US-007:** As a developer, I want to monitor system performance metrics

## Use Cases

### Use Case 1: Power-On and Initial Pattern
**Actor:** End User
**Preconditions:** System not powered
**Main Flow:**
1. User powers on the HUZZAH32 board
2. System initializes GPIO and PWM drivers
3. System automatically starts Pattern 1 (Steady On, 100% brightness)
4. LED remains steadily lit until button is pressed

### Use Case 2: Pattern Cycling via Button Press
**Actor:** End User
**Preconditions:** System powered on and running any pattern
**Main Flow:**
1. User presses the external button (GPIO 12)
2. System debounces the button press (200ms minimum)
3. System advances to next pattern in sequence:
   - Pattern 1 → Pattern 2 (Slow Blink)
   - Pattern 2 → Pattern 3 (Medium Blink)
   - Pattern 3 → Pattern 4 (Pulse Fade)
   - Pattern 4 → Pattern 1 (Steady On)
4. System immediately switches to new pattern without interruption
5. Process repeats with each button press

### Use Case 3: Continuous Operation
**Actor:** End User
**Preconditions:** System operational
**Main Flow:**
1. User cycles through all 4 patterns by pressing button repeatedly
2. System maintains current pattern until next button press
3. After Pattern 4, next button press returns to Pattern 1
4. System continues cycling indefinitely
5. Each pattern change is immediate and responsive

## System Constraints

### Hardware Constraints
- **SC-001:** Must use Adafruit HUZZAH32 – ESP32 Feather Board
- **SC-002:** Limited to available GPIO pins (27 total)
- **SC-003:** Must work within 3.3V logic levels
- **SC-004:** Current draw limited to 40mA per GPIO pin
- **SC-005:** Input-only pins (GPIO 34,35,36,39) cannot be used for output

### Software Constraints
- **SC-006:** Must use ESP-IDF framework version 5.5.1
- **SC-007:** Must follow ESP32 FreeRTOS task management
- **SC-008:** Must implement proper error handling and recovery

### Environmental Constraints
- **SC-009:** Operating temperature: -40°C to +85°C
- **SC-010:** Must be resistant to electromagnetic interference
- **SC-011:** Must handle power supply variations (3.3V-6V input)
