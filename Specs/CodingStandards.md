# Coding Standards & Conventions (Static/Reusable)

## 🎯 **Purpose & Philosophy**

This document defines the **static, reusable coding standards** that apply across **all projects** and remain consistent regardless of specific project requirements. These standards ensure consistent, professional code quality and can be copied to future projects without modification.

### **🏗️ Architecture Benefits**
- ✅ **Reusable** - Same standards across multiple projects
- ✅ **Stable** - Rarely changes, focuses on fundamentals
- ✅ **Comprehensive** - Covers all aspects of professional embedded development
- ✅ **Reference** - Single source of truth for coding practices

### **📖 Relationship to Project Specs**
- **`Specs/CodingSpec.md`** - Project-specific implementation details (changes per project)
- **`Specs/CodingStandards.md`** - Universal coding standards (reusable across projects)
- **`Specs/FunctionalSpec.md`** - WHAT the system does (requirements)
- **Hardware Specs** - Board-specific details (static per hardware)

**Use this document as a template for future projects!** 🚀

## 📚 **Documentation Standards**

### **🎯 Primary Tool: Doxygen**

**Standard:** Doxygen v1.9.8+ (actively maintained, latest: 1.14.0)
**Rationale:**
- Industry standard for C/C++ API documentation
- Native ESP-IDF documentation tool
- Comprehensive feature set for code analysis
- Excellent IDE integration (VS Code, CLion, etc.)
- Generates cross-referenced HTML/PDF documentation

### **📝 Documentation Style Guidelines**

#### **1. File Headers (Required for all .c/.h files)**
```c
/*
 * AI-Blink: ESP32 LED Pattern Cycling System
 *
 * This file implements [brief description of file contents].
 * [Detailed description if needed].
 *
 * Original development by Richard Naszcyniec.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
```

#### **2. Function Documentation**
```c
/**
 * @brief Brief description of what the function does
 *
 * Detailed description explaining the function's purpose,
 * algorithm, parameters, return values, and any important
 * behavioral details or constraints.
 *
 * @param param1 Description of first parameter
 * @param param2 Description of second parameter
 * @return Description of return value
 * @note Important notes or warnings
 * @warning Critical warnings about usage
 * @see Related functions or references
 */
```

#### **3. Variable & Constant Documentation**
```c
/**
 * @brief Description of variable purpose and usage
 */
static led_pattern_t current_pattern;  /**< Currently active LED pattern */

/**
 * @brief Timing constants for LED pattern control
 */
#define SLOW_BLINK_PERIOD      1000  /**< Slow blink period (1000ms = 1Hz) */
```

#### **4. Enum & Struct Documentation**
```c
/**
 * @brief Enumeration of available LED illumination patterns
 */
typedef enum {
    PATTERN_STEADY = 0,    /**< Steady illumination at full brightness */
    PATTERN_SLOW_BLINK,    /**< Slow blinking pattern (1Hz, 50% duty cycle) */
    PATTERN_FAST_BLINK,    /**< Fast blinking pattern (2Hz, 25% duty cycle) */
    PATTERN_PULSE_FADE,    /**< Smooth breathing/pulse fade effect (0.5Hz) */
    PATTERN_COUNT          /**< Total number of patterns (used for cycling) */
} led_pattern_t;
```

### **📋 Documentation Requirements**

#### **What MUST be documented:**
- ✅ **All public functions** (prototypes and implementations)
- ✅ **Global variables** and **constants** with non-obvious purposes
- ✅ **Enums, structs, and unions**
- ✅ **Complex algorithms** or **non-trivial logic**
- ✅ **Hardware interactions** and **pin configurations**
- ✅ **Threading/synchronization** behavior
- ✅ **Error conditions** and **edge cases**

#### **What SHOULD be documented:**
- ✅ **Private/static functions** that are complex or important
- ✅ **Macro definitions** with complex behavior
- ✅ **Configuration structures** and **initialization parameters**
- ✅ **State machines** and **control flow logic**
- ✅ **Performance considerations** and **timing requirements**

#### **What MAY be documented (optional):**
- ✅ Simple getter/setter functions
- ✅ Basic utility functions
- ✅ Standard patterns (unless they have specific requirements)

### **🔧 Documentation Integration**

#### **Build Process Integration**
```bash
# Generate documentation (add to build process)
doxygen docs/Doxyfile

# Output location
docs/doxygen/html/index.html
```

#### **VS Code Integration**
```json
{
    "doxygen.generateOnSave": true,
    "doxygen.doxygenPath": "doxygen",
    "doxygen.configFilePath": "docs/Doxyfile"
}
```

#### **Continuous Integration**
```yaml
# .github/workflows/docs.yml
- name: Generate Documentation
  run: |
    doxygen docs/Doxyfile
    # Deploy to GitHub Pages
```

### **🎨 Documentation Quality Standards**

#### **Clarity & Completeness**
- Use clear, concise language
- Explain "why" and "how", not just "what"
- Include practical examples when helpful
- Document assumptions and limitations

#### **Consistency**
- Use consistent terminology throughout
- Follow established naming conventions
- Maintain consistent formatting and style
- Use standard Doxygen command patterns

#### **Maintainability**
- Update documentation when code changes
- Keep examples current and accurate
- Review documentation in code reviews
- Use version control for documentation changes

### **📊 Documentation Metrics**

**Quality Indicators:**
- ✅ **100% of public APIs** documented
- ✅ **Zero undocumented warnings** from Doxygen
- ✅ **Cross-references** working correctly
- ✅ **Examples** compile and run correctly
- ✅ **Links** to related functions/code sections

### **🚀 Advanced Documentation Features**

#### **Diagrams & Graphs**
```c
/**
 * @brief Task interaction diagram
 *
 * @dot
 * digraph TaskInteraction {
 *   ButtonTask -> Queue [label="button events"];
 *   Queue -> LEDTask [label="pattern changes"];
 *   LEDTask -> LED [label="PWM control"];
 * }
 * @enddot
 */
```

#### **Code Examples**
```c
/**
 * @brief Example usage of pattern cycling
 * @code{.c}
 * // Initialize system
 * app_main();
 *
 * // System automatically cycles through patterns on button press
 * // Pattern 1: Steady → Pattern 2: Slow Blink → etc.
 * @endcode
 */
```

### **📈 Documentation Evolution**

**Future Enhancements:**
- Integrate with ESP-IDF documentation system
- Add performance profiling documentation
- Include hardware testing documentation
- Create user-facing API documentation
- Generate PDF documentation for offline use

---

## 💻 **Code Style Standards**

### **🎯 General Principles**
- **Clarity over cleverness** - Code should be readable and maintainable
- **Consistency** - Follow established patterns throughout the codebase
- **Documentation** - Self-documenting code with appropriate comments
- **Modularity** - Small, focused functions with single responsibilities

### **📝 Naming Conventions**

#### **Functions**
```c
// ✅ Good: Clear, descriptive names
static void init_gpio(void);
static void set_led_brightness(uint32_t duty);
static void handle_button_press(void);

// ❌ Avoid: Unclear abbreviations or single letters
static void init(void);           // Too vague
static void set_led_brght(uint32_t d); // Abbreviations
static void hndl_btn_prs(void);   // Unreadable
```

#### **Variables**
```c
// ✅ Good: Descriptive names
static led_pattern_t current_pattern;
static uint32_t last_button_press;
static QueueHandle_t button_queue;

// ❌ Avoid: Single letters or unclear names
static int x;                     // Meaningless
static led_pattern_t p;           // Unclear
static uint32_t time;             // Vague context
```

#### **Constants**
```c
// ✅ Good: UPPER_SNAKE_CASE with descriptive names
#define LED_GPIO                    GPIO_NUM_13
#define SLOW_BLINK_PERIOD          1000
#define DEBOUNCE_TIME_MS           200

// ❌ Avoid: Lowercase or unclear names
#define led_gpio                   GPIO_NUM_13  // Wrong case
#define period                     1000         // Too vague
#define debounce                   200          // Unclear units
```

### **🏗️ Code Structure**

#### **Function Organization**
```c
/**
 * @brief Function purpose and description
 */
static void example_function(void)
{
    // 1. VARIABLE DECLARATIONS
    // Declare variables at the beginning of the function
    esp_err_t result;
    uint32_t value = 0;

    // 2. INPUT VALIDATION
    // Validate parameters and handle error conditions
    if (value > MAX_VALUE) {
        ESP_LOGE(TAG, "Value %lu exceeds maximum %lu", value, MAX_VALUE);
        return;
    }

    // 3. MAIN LOGIC
    // Implement the core functionality
    result = perform_operation(value);
    if (result != ESP_OK) {
        ESP_LOGE(TAG, "Operation failed: %s", esp_err_to_name(result));
        return;
    }

    // 4. CLEANUP (if needed)
    // Release resources, reset state, etc.
}
```

#### **File Organization**
```c
// 1. FILE HEADER COMMENT (Doxygen format)

// 2. INCLUDE STATEMENTS
#include <stdio.h>          // Standard C libraries first
#include <string.h>

#include "freertos/FreeRTOS.h"  // ESP-IDF components
#include "driver/gpio.h"

// 3. MACRO DEFINITIONS & CONSTANTS
#define LED_GPIO        GPIO_NUM_13
#define BUTTON_GPIO     GPIO_NUM_12

// 4. TYPE DEFINITIONS
typedef enum {
    PATTERN_STEADY = 0,
    PATTERN_SLOW_BLINK,
    PATTERN_COUNT
} led_pattern_t;

// 5. GLOBAL VARIABLES (with documentation)
static led_pattern_t current_pattern = PATTERN_STEADY;
static const char *TAG = "AI_BLINK";

// 6. FUNCTION PROTOTYPES (for static functions)
static void init_gpio(void);
static void set_led_brightness(uint32_t duty);

// 7. PUBLIC FUNCTIONS
void app_main(void)
{
    // Implementation
}

// 8. PRIVATE/STATIC FUNCTIONS
static void init_gpio(void)
{
    // Implementation
}
```

### **🛡️ Error Handling Standards**

#### **ESP-IDF Error Handling Pattern**
```c
/**
 * @brief Example of proper ESP-IDF error handling
 */
static esp_err_t configure_peripheral(void)
{
    esp_err_t ret;

    // Operation 1
    ret = gpio_config(&gpio_config);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "GPIO configuration failed: %s", esp_err_to_name(ret));
        return ret;
    }

    // Operation 2
    ret = ledc_timer_config(&timer_config);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "LEDC timer configuration failed: %s", esp_err_to_name(ret));
        // Consider cleanup of previous operations if needed
        return ret;
    }

    ESP_LOGI(TAG, "Peripheral configured successfully");
    return ESP_OK;
}
```

#### **FreeRTOS Error Handling**
```c
/**
 * @brief Example of FreeRTOS resource management
 */
static void create_tasks(void)
{
    BaseType_t result;

    // Create task with proper error checking
    result = xTaskCreate(
        button_task,
        "button_task",
        2048,
        NULL,
        10,
        NULL
    );

    if (result != pdPASS) {
        ESP_LOGE(TAG, "Failed to create button task");
        // Handle error - perhaps restart system or use alternative approach
        return;
    }

    ESP_LOGI(TAG, "Tasks created successfully");
}
```

### **🔄 Code Review Standards**

#### **Must Review Items**
- ✅ **Error handling** - All error paths covered
- ✅ **Resource management** - Memory, handles, locks properly managed
- ✅ **Thread safety** - Shared resources protected
- ✅ **Documentation** - Functions and complex logic documented
- ✅ **Testing** - Critical paths have appropriate tests

#### **Code Review Checklist**
- [ ] Code compiles without warnings
- [ ] Functions have single responsibility
- [ ] Variables have descriptive names
- [ ] Error conditions handled appropriately
- [ ] Documentation updated for changes
- [ ] No hardcoded values without constants
- [ ] Thread safety considerations addressed

---

## 🎯 **Quality Assurance**

### **Static Analysis**
- Use ESP-IDF's built-in static analysis tools
- Enable compiler warnings (`-Wall -Wextra -Werror`)
- Consider using additional tools like `cppcheck` for deeper analysis

### **Code Metrics**
- **Cyclomatic Complexity**: Keep functions under 10
- **Function Length**: Keep functions under 50 lines when possible
- **Comment Ratio**: Aim for 20-30% comment coverage
- **Test Coverage**: Target 80%+ code coverage for critical paths

### **Performance Standards**
- **Stack Usage**: Monitor task stack usage in FreeRTOS
- **Memory Usage**: Track heap usage and prevent leaks
- **Timing**: Meet real-time requirements for critical operations
- **Power**: Consider power implications of implementation choices

---

**📋 This coding standards document provides reusable guidelines that ensure consistent, professional code quality across all AI-Blink development and future projects.**
