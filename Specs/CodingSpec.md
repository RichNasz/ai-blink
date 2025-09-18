# AI-Blink Project-Specific Implementation Specification

## 🎯 **Purpose & Scope**

This specification focuses on the **unique, project-specific aspects** of the AI-Blink implementation. It covers:

- ✅ **AI-assisted development strategy** for this specific project
- ✅ **Integration architecture** and component interactions
- ✅ **Function signatures** and implementation patterns
- ✅ **Build configuration** specific to AI-Blink requirements

**For reusable standards** (coding conventions, documentation, quality assurance), see:
- **[`CodingStandards.md`](CodingStandards.md)** - Static coding and documentation standards
- **[`HUZZAH32_Spec.md`](HUZZAH32_Spec.md)** - Hardware specifications

## 🎯 **Optimal AI Generation Strategy**

**Goal:** 95%+ accuracy in one-shot code generation through strategic documentation

### ✅ **What to Include:**
- **Complete implementations** for complex algorithms (breathing effect, state machines)
- **All constants and configuration structures** with exact values
- **Integration examples** showing component interactions
- **Error handling patterns** for robustness

### ✅ **What to Describe (Not Code):**
- Simple GPIO setup and basic loops
- Standard FreeRTOS task patterns
- Basic PWM configuration

### ❌ **What to Avoid:**
- Verbose code for trivial operations
- Incomplete implementations
- Overwhelming detail that confuses AI

---

## 🔄 **MANDATORY: AI Code Generation Feedback Mechanism**

### **CRITICAL PROCESS: Error Resolution Protocol**

**⚠️ BEFORE attempting to solve ANY error:**
1. **🔍 Check AIGenLessonsLearned.md** for similar issues
2. **🔎 Search by error type:** compilation, runtime, hardware, timing, etc.
3. **✅ If solution exists:** Apply documented fix immediately
4. **🔧 If solution doesn't exist:** Solve problem, then document thoroughly

**📝 AFTER solving any error:**
1. **📋 Document in AIGenLessonsLearned.md** using this exact format:
   ```
   ### Error: [Specific Error Name]
   **Date:** [YYYY-MM-DD]
   **Context:** [What was being implemented]
   **Problem:** [Detailed description]
   **Root Cause:** [Why it occurred]
   **Solution:** [How it was fixed]
   **Prevention:** [How to avoid in future]
   **Impact:** [Effect on AI generation accuracy]
   ```
2. **🔄 Update specifications** if error reveals gaps in documentation
3. **✅ Test fix** and document validation steps

### **Why This Is Critical for 95%+ Accuracy:**
- **🚫 Prevents repeated mistakes** across projects and work sessions
- **📚 Builds institutional knowledge** for AI code generation
- **📈 Improves accuracy** through continuous learning
- **⚡ Reduces debugging time** by reusing proven solutions
- **🔧 Creates quality feedback loop** for specification improvement

### **Implementation Requirements:**
- **📄 Copy AIGenLessonsLearned.md** as template for new projects
- **🔗 Reference this section** in all future specifications
- **📝 Follow protocol** for ALL errors encountered
- **🔍 Review lessons learned** before starting new projects
- **📊 Track metrics** for continuous improvement

**This feedback mechanism ensures continuous improvement and reliable 95%+ AI code generation accuracy for all future projects.**

## 📋 **Essential Project Elements**

**Hardware:** Adafruit HUZZAH32 – ESP32 Feather Board (GPIO 13 LED, GPIO 12 button)
**Framework:** ESP-IDF 5.5.1 with FreeRTOS dual-task architecture
**4 Patterns:** Steady → Slow Blink (1Hz) → Fast Blink (2Hz) → Pulse Fade (0.5Hz breathing)

## 🔧 **Essential Constants & Structures**

```c
// CRITICAL: Exact pin definitions
#define LED_GPIO        GPIO_NUM_13    // Onboard LED
#define BUTTON_GPIO     GPIO_NUM_12    // External button

// CRITICAL: PWM configuration (exact values required)
#define LEDC_HS_TIMER          LEDC_TIMER_0
#define LEDC_HS_MODE           LEDC_HIGH_SPEED_MODE
#define LEDC_HS_CH0_CHANNEL    LEDC_CHANNEL_0
#define LEDC_DUTY_RES          LEDC_TIMER_13_BIT  // 13-bit = 8192 levels
#define LEDC_DUTY_MAX          ((1 << 13) - 1)    // 8191 max duty
#define LEDC_FREQUENCY         (5000)             // 5kHz PWM

// CRITICAL: Pattern definitions (enum values must match)
typedef enum {
    PATTERN_STEADY = 0,
    PATTERN_SLOW_BLINK,
    PATTERN_FAST_BLINK,
    PATTERN_PULSE_FADE,
    PATTERN_COUNT
} led_pattern_t;

// CRITICAL: Timing constants (exact values for correct patterns)
#define SLOW_BLINK_PERIOD      1000  // 1Hz = 1000ms period
#define FAST_BLINK_PERIOD      500   // 2Hz = 500ms period (0.5s cycle)
#define PULSE_FADE_PERIOD      2000  // 0.5Hz = 2000ms period (2s breathing)
#define DEBOUNCE_TIME_MS       200   // 200ms button debounce
#define BUTTON_CHECK_INTERVAL  10    // Poll button every 10ms

// CRITICAL: Global state variables
static led_pattern_t current_pattern = PATTERN_STEADY;
static uint32_t last_button_press = 0;
static QueueHandle_t button_queue;
static const char *TAG = "AI_BLINK";
```

## 🔄 **Complex Algorithm: Pulse Fade Breathing Effect**

**CRITICAL:** Complete implementation required for AI accuracy

```c
static void pattern_pulse_fade(void)
{
    static uint32_t start_time = 0;
    uint32_t current_time = xTaskGetTickCount() * portTICK_PERIOD_MS;

    // PHASE 1: Initialize timing on first call
    if (start_time == 0) {
        start_time = current_time;
    }

    // PHASE 2: Calculate position in breathing cycle (0.0 to 1.0)
    uint32_t elapsed = current_time - start_time;
    uint32_t cycle_time = elapsed % PULSE_FADE_PERIOD;  // Wrap every 2 seconds
    float phase = (float)cycle_time / PULSE_FADE_PERIOD;  // 0.0 → 1.0 → 0.0

    // PHASE 3: Generate breathing waveform using sine function
    // sin(2π × phase) creates one full sine wave per breathing cycle
    // fabs() ensures brightness is always positive (0 to 1 range)
    float brightness = fabsf(sinf(phase * 2 * 3.14159f));

    // PHASE 4: Convert brightness to PWM duty cycle
    uint32_t duty = (uint32_t)(brightness * LEDC_DUTY_MAX);

    // PHASE 5: Apply brightness to LED
    set_led_brightness(duty);
}
```

**Why this needs complete implementation:**
- Complex mathematical calculations (sine wave, phase calculations)
- State persistence across function calls (static variables)
- Precise timing coordination
- PWM duty cycle conversion

## 🎮 **State Machine Pattern**

**CRITICAL:** Complete state machine implementation required

```c
// MAIN TASK: Execute current LED pattern (called every 10ms)
static void led_task(void *pvParameters)
{
    uint32_t button_press_time;

    while (1) {
        // CHECK: Non-blocking button event detection
        if (xQueueReceive(button_queue, &button_press_time, 0) == pdTRUE) {
            handle_button_press();
        }

        // EXECUTE: Current pattern state machine
        switch (current_pattern) {
            case PATTERN_STEADY:
                pattern_steady();
                break;
            case PATTERN_SLOW_BLINK:
                pattern_slow_blink();
                break;
            case PATTERN_FAST_BLINK:
                pattern_fast_blink();
                break;
            case PATTERN_PULSE_FADE:
                pattern_pulse_fade();
                break;
            default:
                // SAFETY: Default to safe state if invalid pattern
                pattern_steady();
                break;
        }

        // PREVENT CPU HOGGING: Yield to other tasks
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

// PATTERN CYCLING: State transition logic
static void handle_button_press(void)
{
    // CYCLE: 0→1→2→3→0→1... (wrap around)
    current_pattern = (current_pattern + 1) % PATTERN_COUNT;

    // DEBUG: Human-readable pattern names
    const char *pattern_names[] = {"Steady", "Slow Blink", "Fast Blink", "Pulse Fade"};
    ESP_LOGI(TAG, "Switched to Pattern %d: %s", current_pattern + 1, pattern_names[current_pattern]);
}
```

## 🔗 **Integration Architecture**

### **Task Communication Pattern**
```c
// SETUP: Create inter-task communication queue
button_queue = xQueueCreate(10, sizeof(uint32_t));

// TASK 1: Button detection and queuing
static void button_task(void *pvParameters)
{
    // DETECT button press with debouncing
    // SEND timestamp to queue
    xQueueSend(button_queue, &timestamp, portMAX_DELAY);
}

// TASK 2: LED control and pattern execution
static void led_task(void *pvParameters)
{
    // RECEIVE button events
    // UPDATE pattern state
    // EXECUTE current pattern
}
```

### **Include Dependencies**
```c
#include <stdio.h>          // ESP-IDF compatibility
#include <string.h>         // Minimal string operations
#include <math.h>           // sinf, fabsf for breathing effect
#include "freertos/FreeRTOS.h"  // Task management
#include "freertos/task.h"      // xTaskCreate, vTaskDelay
#include "freertos/queue.h"     // xQueueCreate, xQueueSend, xQueueReceive
#include "driver/gpio.h"        // GPIO pin control
#include "driver/ledc.h"        // PWM/LEDC peripheral
#include "esp_log.h"            // Debug logging
```

## 🎯 **Function Signatures & Logic Descriptions**

### **Simple Functions (Logic Description Only)**
```c
// GPIO & PWM Initialization
static void init_gpio(void);     // Configure GPIO 13 output, GPIO 12 input with pull-up
static void init_pwm(void);      // Setup LEDC timer (5kHz) and channel for GPIO 13

// Pattern Functions
static void pattern_steady(void);        // Set LED to 100% brightness (LEDC_DUTY_MAX)
static void pattern_slow_blink(void);    // 50% duty cycle, toggle every 500ms (1Hz)
static void pattern_fast_blink(void);    // 50% duty cycle, toggle every 250ms (2Hz)

// Utility Functions
static void set_led_brightness(uint32_t duty);  // Set PWM duty cycle with validation
```

### **Complex Functions (Complete Implementation Above)**
```c
static void pattern_pulse_fade(void);    // COMPLEX: Sine wave breathing algorithm
static void button_task(void *pvParameters);    // MODERATE: Debouncing + queue communication
static void led_task(void *pvParameters);       // MODERATE: State machine + event handling
static void handle_button_press(void);          // SIMPLE: State transition logic
```

## 🚀 **Build Configuration**

### **CMakeLists.txt (Project)**
```cmake
cmake_minimum_required(VERSION 3.5)
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(ai-blink)
```

### **CMakeLists.txt (Main Component)**
```cmake
idf_component_register(SRCS "main.c"
                      INCLUDE_DIRS ".")
```

### **Required ESP-IDF Components**
- `driver` (GPIO, LEDC)
- `freertos` (tasks, queues)
- `esp_common` (logging)

---

## 🎯 **AI Generation Success Criteria**

**✅ 95%+ Accuracy Achieved When:**
- Complex algorithms are fully implemented (breathing effect)
- All constants and structures have exact values
- Integration patterns are clearly documented
- Error handling patterns are specified
- Global state management is defined

**This specification provides everything needed for high-accuracy AI code generation while remaining focused and non-overwhelming.**

---

## 📖 **Related Specifications**

For complete development standards, also reference:

- **[`Specs/CodingStandards.md`](../CodingStandards.md)** - Static coding and documentation standards (reusable across projects)
- **[`Specs/HUZZAH32_Spec.md`](../HUZZAH32_Spec.md)** - Hardware specifications for Adafruit HUZZAH32 board
- **[`Specs/AIGenLessonsLearned.md`](../AIGenLessonsLearned.md)** - AI code generation feedback and lessons

---

**🎯 This specification focuses specifically on the AI-Blink project's unique implementation requirements and AI-assisted development strategy.**
