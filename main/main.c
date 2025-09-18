/*
 * AI-Blink: ESP32 LED Pattern Cycling System
 *
 * This project was created with the assistance of Grok Code Fast 1 AI.
 * Special thanks to xAI for providing advanced AI assistance in code generation
 * and specification development.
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

#include <stdio.h>          // Standard I/O for ESP-IDF compatibility
#include <string.h>         // String operations (though minimal usage)
#include <math.h>           // Mathematical functions (sinf, fabsf for breathing)

#include "freertos/FreeRTOS.h"  // FreeRTOS kernel
#include "freertos/task.h"      // Task creation and management
#include "freertos/queue.h"     // Inter-task communication queues
#include "driver/gpio.h"        // GPIO pin control
#include "driver/ledc.h"        // LED PWM control (LEDC peripheral)
#include "esp_log.h"            // Logging system for debug output

/**
 * @brief Hardware pin definitions for AI-Blink system
 *
 * These definitions specify the GPIO pins used for LED control and button input.
 * The values are critical for proper hardware operation and must match the
 * physical connections on the Adafruit HUZZAH32 ESP32 board.
 *
 * @note GPIO 13 is typically connected to the onboard LED on HUZZAH32
 * @note GPIO 12 should be connected to an external button with pull-up resistor
 */
#define LED_GPIO        GPIO_NUM_13    /**< GPIO pin for onboard LED control */
#define BUTTON_GPIO     GPIO_NUM_12    /**< GPIO pin for external button input */

/**
 * @brief PWM (Pulse Width Modulation) configuration for LED brightness control
 *
 * These constants configure the ESP32's LEDC (LED Controller) peripheral for
 * smooth LED brightness control. The 13-bit resolution provides 8192 brightness
 * levels (0-8191) for fine-grained control over LED intensity.
 *
 * @note Using 5kHz frequency to avoid visible flicker while maintaining responsiveness
 * @note 13-bit resolution chosen for smooth brightness transitions in pulse fade pattern
 */
#define LEDC_HS_TIMER          LEDC_TIMER_0           /**< LEDC timer instance to use */
#define LEDC_HS_MODE           LEDC_HIGH_SPEED_MODE   /**< High-speed mode for better performance */
#define LEDC_HS_CH0_CHANNEL    LEDC_CHANNEL_0         /**< LEDC channel for PWM output */
#define LEDC_DUTY_RES          LEDC_TIMER_13_BIT      /**< 13-bit resolution (8192 levels) */
#define LEDC_DUTY_MAX          ((1 << 13) - 1)        /**< Maximum duty cycle value (8191) */
#define LEDC_FREQUENCY         (5000)                 /**< PWM frequency in Hz (5kHz) */

/**
 * @brief Enumeration of available LED illumination patterns
 *
 * Defines the different LED patterns that can be displayed. Each pattern
 * represents a unique visual effect with specific timing and brightness
 * characteristics. The system cycles through these patterns when the
 * button is pressed.
 */
typedef enum {
    PATTERN_STEADY = 0,    /**< Steady illumination at full brightness */
    PATTERN_SLOW_BLINK,    /**< Slow blinking pattern (1Hz, 50% duty cycle) */
    PATTERN_FAST_BLINK,    /**< Fast blinking pattern (2Hz, 25% duty cycle) */
    PATTERN_PULSE_FADE,    /**< Smooth breathing/pulse fade effect (0.5Hz) */
    PATTERN_COUNT          /**< Total number of patterns (used for cycling) */
} led_pattern_t;

/**
 * @brief Timing constants for LED pattern control
 *
 * These constants define the timing characteristics for different LED patterns
 * and system behavior. Values are specified in milliseconds and are critical
 * for achieving the desired visual effects and system responsiveness.
 */
#define SLOW_BLINK_PERIOD      1000  /**< Slow blink period (1000ms = 1Hz) */
#define FAST_BLINK_PERIOD      500   /**< Fast blink period (500ms = 2Hz) */
#define PULSE_FADE_PERIOD      2000  /**< Pulse fade period (2000ms = 0.5Hz breathing) */
#define DEBOUNCE_TIME_MS       200   /**< Button debounce time in milliseconds */
#define BUTTON_CHECK_INTERVAL  10    /**< Button polling interval in milliseconds */

/**
 * @brief Global state variables for system operation
 *
 * These variables maintain the current state of the AI-Blink system and
 * facilitate communication between different tasks. They are declared as
 * static to maintain encapsulation within this compilation unit.
 */
static led_pattern_t current_pattern = PATTERN_STEADY;  /**< Currently active LED pattern */
static uint32_t last_button_press = 0;                  /**< Timestamp of last button press (debouncing) */
static QueueHandle_t button_queue;                      /**< FreeRTOS queue for button event communication */
static const char *TAG = "AI_BLINK";                    /**< ESP-IDF logging tag for this module */

/**
 * @brief Initialize GPIO pins for LED and button operation
 *
 * Configures the GPIO pins for the LED output and button input according to
 * the hardware specifications. Sets up proper pin modes, pull-up/down resistors,
 * and interrupt configurations.
 */
static void init_gpio(void);

/**
 * @brief Initialize PWM (LEDC) peripheral for LED brightness control
 *
 * Configures the ESP32's LED Controller (LEDC) peripheral with the specified
 * timer and channel settings for PWM-based LED brightness control.
 */
static void init_pwm(void);

/**
 * @brief FreeRTOS task for handling button input and debouncing
 *
 * This task continuously monitors the button input pin, implements debouncing
 * logic, and sends button press events to the LED task via a FreeRTOS queue.
 * Runs with high priority to ensure responsive button detection.
 *
 * @param pvParameters Standard FreeRTOS task parameter (unused)
 */
static void button_task(void *pvParameters);

/**
 * @brief FreeRTOS task for LED pattern execution and control
 *
 * Main control task that executes the current LED pattern and handles pattern
 * transitions. Processes button press events from the button task and updates
 * the LED state accordingly. Runs continuously to maintain pattern timing.
 *
 * @param pvParameters Standard FreeRTOS task parameter (unused)
 */
static void led_task(void *pvParameters);

/**
 * @brief Set LED brightness using PWM duty cycle
 *
 * Controls the LED brightness by setting the PWM duty cycle on the configured
 * LEDC channel. The duty cycle value ranges from 0 (off) to LEDC_DUTY_MAX (full brightness).
 *
 * @param duty PWM duty cycle value (0 to LEDC_DUTY_MAX)
 */
static void set_led_brightness(uint32_t duty);

/**
 * @brief Handle button press event and cycle to next LED pattern
 *
 * Processes a button press event by advancing to the next LED pattern in sequence.
 * Cycles through all available patterns and wraps around to the first pattern
 * after the last one. Logs the pattern transition for debugging.
 */
static void handle_button_press(void);

/**
 * @brief Execute steady illumination pattern (Pattern 1)
 *
 * Displays a steady, constant illumination at full brightness.
 * This pattern provides continuous LED illumination without any variation.
 */
static void pattern_steady(void);

/**
 * @brief Execute slow blinking pattern (Pattern 2)
 *
 * Implements a slow blinking pattern with 1Hz frequency (1000ms period).
 * The LED alternates between full brightness and off with a 50% duty cycle.
 */
static void pattern_slow_blink(void);

/**
 * @brief Execute fast blinking pattern (Pattern 3)
 *
 * Implements a fast blinking pattern with 2Hz frequency (500ms period).
 * The LED alternates between 25% brightness and off for a distinctive effect.
 */
static void pattern_fast_blink(void);

/**
 * @brief Execute pulse fade (breathing) pattern (Pattern 4)
 *
 * Creates a smooth breathing effect using sine wave modulation.
 * Gradually fades the LED brightness up and down over a 2-second cycle
 * to create a natural breathing-like illumination pattern.
 */
static void pattern_pulse_fade(void);

/**
 * @brief ESP32 application entry point - AI-Blink main function
 *
 * This is the main entry point for the AI-Blink ESP32 application. It performs
 * the initial system setup including hardware initialization, task creation,
 * and system configuration. After initialization, the function provides user
 * guidance through the serial console and then terminates, leaving the FreeRTOS
 * tasks to handle ongoing system operation.
 *
 * Initialization sequence:
 * 1. GPIO configuration for LED and button pins
 * 2. PWM (LEDC) peripheral setup for LED brightness control
 * 3. FreeRTOS queue creation for inter-task communication
 * 4. Button monitoring task creation (high priority)
 * 5. LED pattern execution task creation
 * 6. User guidance output via serial console
 *
 * @note This function runs once at system startup and then exits
 * @note All ongoing system operation is handled by the created FreeRTOS tasks
 * @note System starts with Pattern 1 (Steady) by default
 */
void app_main(void)
{
    ESP_LOGI(TAG, "AI-Blink starting...");

    // HARDWARE INITIALIZATION: Configure GPIO and PWM peripherals
    init_gpio();
    init_pwm();

    // INTER-TASK COMMUNICATION: Create queue for button event communication
    button_queue = xQueueCreate(10, sizeof(uint32_t));

    // TASK CREATION: Start concurrent tasks for button and LED management
    xTaskCreate(button_task, "button_task", 2048, NULL, 10, NULL);
    xTaskCreate(led_task, "led_task", 2048, NULL, 10, NULL);

    // USER GUIDANCE: Clear instructions for operation
    ESP_LOGI(TAG, "AI-Blink initialized. Starting with Pattern 1 (Steady).");
    ESP_LOGI(TAG, "Connect a button to GPIO 12 and GND to cycle through patterns.");
    ESP_LOGI(TAG, "Pattern sequence: Steady → Slow Blink → Fast Blink → Pulse Fade → Steady...");
    ESP_LOGI(TAG, "Button wiring: Any leg to GPIO 12, opposite leg to GND.");
}

static void init_gpio(void)
{
    // Configure LED pin as output for PWM control
    gpio_config_t led_conf = {
        .pin_bit_mask = (1ULL << LED_GPIO),        // Select GPIO 13 for LED
        .mode = GPIO_MODE_OUTPUT,                  // Configure as output pin
        .pull_up_en = GPIO_PULLUP_DISABLE,         // No pull-up resistor needed
        .pull_down_en = GPIO_PULLDOWN_DISABLE,     // No pull-down resistor needed
        .intr_type = GPIO_INTR_DISABLE             // No interrupts for output pin
    };
    gpio_config(&led_conf);

    // Configure button pin as input with pull-up resistor
    gpio_config_t button_conf = {
        .pin_bit_mask = (1ULL << BUTTON_GPIO),     // Select GPIO 12 for button
        .mode = GPIO_MODE_INPUT,                   // Configure as input pin
        .pull_up_en = GPIO_PULLUP_ENABLE,          // Enable internal pull-up resistor
        .pull_down_en = GPIO_PULLDOWN_DISABLE,     // No pull-down resistor
        .intr_type = GPIO_INTR_NEGEDGE             // Interrupt on falling edge (button press)
    };
    gpio_config(&button_conf);
}

static void init_pwm(void)
{
    // Configure LEDC timer for PWM generation
    ledc_timer_config_t ledc_timer = {
        .speed_mode = LEDC_HS_MODE,           // Use high-speed mode
        .timer_num = LEDC_HS_TIMER,           // Timer instance 0
        .duty_resolution = LEDC_DUTY_RES,     // 13-bit resolution (8192 levels)
        .freq_hz = LEDC_FREQUENCY,            // 5kHz PWM frequency
        .clk_cfg = LEDC_AUTO_CLK              // Automatic clock source selection
    };
    ledc_timer_config(&ledc_timer);

    // Configure LEDC channel for GPIO output
    ledc_channel_config_t ledc_channel = {
        .speed_mode = LEDC_HS_MODE,           // Match timer speed mode
        .channel = LEDC_HS_CH0_CHANNEL,       // Channel 0
        .timer_sel = LEDC_HS_TIMER,           // Use timer 0
        .intr_type = LEDC_INTR_DISABLE,       // No interrupts needed
        .gpio_num = LED_GPIO,                 // Output to LED GPIO pin
        .duty = 0,                            // Start with LED off
        .hpoint = 0                           // Phase shift (0 for standard PWM)
    };
    ledc_channel_config(&ledc_channel);
}

static void button_task(void *pvParameters)
{
    uint32_t button_press_time;

    while (1) {
        // CRITICAL: Active low with internal pull-up - button press = GPIO reads 0
        if (gpio_get_level(BUTTON_GPIO) == 0) {
            button_press_time = xTaskGetTickCount() * portTICK_PERIOD_MS;

            // Debouncing logic: Prevent false triggers from switch bounce
            if (button_press_time - last_button_press > DEBOUNCE_TIME_MS) {
                last_button_press = button_press_time;

                // Thread-safe inter-task communication
                xQueueSend(button_queue, &button_press_time, portMAX_DELAY);

                ESP_LOGI(TAG, "Button pressed - cycling to next pattern");
            }
        }

        // Poll frequency: 100Hz (10ms intervals) for responsive input detection
        vTaskDelay(pdMS_TO_TICKS(BUTTON_CHECK_INTERVAL));
    }
}

// MAIN TASK: Execute current LED pattern (called every 10ms)
static void led_task(void *pvParameters)
{
    uint32_t button_press_time;

    while (1) {
        // NON-BLOCKING: Check for button events without waiting
        if (xQueueReceive(button_queue, &button_press_time, 0) == pdTRUE) {
            handle_button_press();
        }

        // STATE MACHINE: Execute current LED pattern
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

        // PREVENT CPU HOGGING: Small delay for cooperative multitasking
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

static void set_led_brightness(uint32_t duty)
{
    // VALIDATION: Ensure duty cycle is within valid range
    if (duty > LEDC_DUTY_MAX) {
        duty = LEDC_DUTY_MAX;
    }

    // PWM UPDATE: Set new duty cycle and apply immediately
    ledc_set_duty(LEDC_HS_MODE, LEDC_HS_CH0_CHANNEL, duty);
    ledc_update_duty(LEDC_HS_MODE, LEDC_HS_CH0_CHANNEL);
}

static void pattern_steady(void)
{
    set_led_brightness(LEDC_DUTY_MAX);  // 100% brightness
}

static void pattern_slow_blink(void)
{
    static uint32_t last_toggle = 0;
    uint32_t current_time = xTaskGetTickCount() * portTICK_PERIOD_MS;

    if (current_time - last_toggle >= SLOW_BLINK_PERIOD / 2) {
        static bool led_state = true;
        led_state = !led_state;

        if (led_state) {
            set_led_brightness(LEDC_DUTY_MAX / 2);  // 50% duty cycle
        } else {
            set_led_brightness(0);  // Off
        }

        last_toggle = current_time;
    }
}

static void pattern_fast_blink(void)
{
    static uint32_t last_toggle = 0;
    uint32_t current_time = xTaskGetTickCount() * portTICK_PERIOD_MS;

    if (current_time - last_toggle >= FAST_BLINK_PERIOD / 2) {
        static bool led_state = true;
        led_state = !led_state;

        if (led_state) {
            set_led_brightness(LEDC_DUTY_MAX / 4);  // 25% duty cycle
        } else {
            set_led_brightness(0);  // Off
        }

        last_toggle = current_time;
    }
}

static void pattern_pulse_fade(void)
{
    static uint32_t start_time = 0;
    uint32_t current_time = xTaskGetTickCount() * portTICK_PERIOD_MS;

    if (start_time == 0) {
        start_time = current_time;
    }

    // Calculate phase within the 2Hz breathing cycle
    uint32_t elapsed = current_time - start_time;
    uint32_t cycle_time = elapsed % PULSE_FADE_PERIOD;
    float phase = (float)cycle_time / PULSE_FADE_PERIOD;

    // BREATHING ALGORITHM: Sine wave creates smooth fade in/out
    // sin(2π × phase) creates one full sine wave per breathing cycle
    // fabs() ensures brightness is always positive (0 to 1 range)
    float brightness = fabsf(sinf(phase * 2 * 3.14159f));

    // PWM CONVERSION: Scale brightness to PWM duty cycle range
    uint32_t duty = (uint32_t)(brightness * LEDC_DUTY_MAX);

    // OUTPUT: Set LED brightness via PWM
    set_led_brightness(duty);
}