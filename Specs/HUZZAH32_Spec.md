# Adafruit HUZZAH32 – ESP32 Feather Board Specifications

## Board Overview
- **Microcontroller**: ESP32-WROOM-32 (dual-core Xtensa LX6)
- **WiFi**: 802.11 b/g/n (2.4GHz)
- **Bluetooth**: Bluetooth 4.2 and BLE
- **USB-to-Serial**: CP2104 for programming and debugging
- **Form Factor**: Adafruit Feather (51mm x 23mm x 8mm)
- **Weight**: 4.5 grams

## GPIO Pin Mapping

### Digital I/O Pins (27 total)
| Pin | GPIO | Special Function | Notes |
|-----|------|------------------|-------|
| 0 | GPIO 0 | - | Boot button, can be used as input/output |
| 1 | GPIO 1 | TX | Serial TX, can be used as GPIO |
| 3 | GPIO 3 | RX | Serial RX, can be used as GPIO |
| 12 | GPIO 12 | MISO | SPI MISO, can be used as GPIO |
| 13 | GPIO 13 | MOSI | SPI MOSI, can be used as GPIO |
| 14 | GPIO 14 | SCK | SPI SCK, can be used as GPIO |
| 15 | GPIO 15 | - | Can be used as GPIO |
| 16 | GPIO 16 | - | Can be used as GPIO |
| 17 | GPIO 17 | - | Can be used as GPIO |
| 18 | GPIO 18 | - | Can be used as GPIO |
| 19 | GPIO 19 | - | Can be used as GPIO |
| 21 | GPIO 21 | SDA | I2C SDA, can be used as GPIO |
| 22 | GPIO 22 | SCL | I2C SCL, can be used as GPIO |
| 23 | GPIO 23 | - | Can be used as GPIO |
| 25 | GPIO 25 | - | ADC2_8, can be used as GPIO or analog input |
| 26 | GPIO 26 | - | ADC2_9, can be used as GPIO or analog input |
| 27 | GPIO 27 | - | ADC2_7, can be used as GPIO or analog input |
| 32 | GPIO 32 | - | ADC1_4, can be used as GPIO or analog input |
| 33 | GPIO 33 | - | ADC1_5, can be used as GPIO or analog input |
| 34 | GPIO 34 | INPUT ONLY | ADC1_6, input only, can be used as analog input |
| 35 | GPIO 35 | INPUT ONLY | ADC1_7, input only, can be used as analog input |
| 36 | GPIO 36 | INPUT ONLY | ADC1_3, input only, can be used as analog input |
| 39 | GPIO 39 | INPUT ONLY | ADC1_0, input only, can be used as analog input |

### ADC Channels (18 total)
| ADC Channel | GPIO Pin | Notes |
|-------------|----------|-------|
| ADC1_0 | GPIO 39 | Input only, 0-3.3V range |
| ADC1_3 | GPIO 36 | Input only, 0-3.3V range |
| ADC1_4 | GPIO 32 | 0-3.3V range |
| ADC1_5 | GPIO 33 | 0-3.3V range |
| ADC1_6 | GPIO 34 | Input only, 0-3.3V range |
| ADC1_7 | GPIO 35 | Input only, 0-3.3V range |
| ADC2_7 | GPIO 27 | 0-3.3V range |
| ADC2_8 | GPIO 25 | 0-3.3V range |
| ADC2_9 | GPIO 26 | 0-3.3V range |

### PWM Capable Pins
All GPIO pins except input-only pins (34, 35, 36, 39) can be used for PWM output using the LEDC peripheral.

### I2C Pins
- **SDA**: GPIO 21 (default)
- **SCL**: GPIO 22 (default)
- Alternative pins can be configured in software

### SPI Pins
- **MOSI**: GPIO 13 (default)
- **MISO**: GPIO 12 (default)
- **SCK**: GPIO 14 (default)
- **CS**: Any available GPIO pin (software controlled)

### UART Pins
- **TX**: GPIO 1 (default)
- **RX**: GPIO 3 (default)
- Alternative UART pins can be configured

## Power Specifications
- **Input Voltage**: 3.3V-6V via USB or battery
- **Operating Voltage**: 3.3V
- **Current Draw**: ~80mA during WiFi transmission
- **Battery Connector**: JST-PH 2-pin (3.7V LiPo battery)
- **USB Power**: 5V via micro-USB

## Special Pins and Features
- **EN (Enable)**: Reset pin, active low
- **BOOT**: GPIO 0, used for entering bootloader mode
- **LED**: Connected to GPIO 13 (red LED)
- **VBAT**: Battery voltage monitoring (analog input)
- **VUSB**: USB voltage detection
- **3V3**: 3.3V output pin

## GPIO Usage Guidelines

### Input-Only Pins
- GPIO 34, 35, 36, 39 are input-only
- Cannot be used for digital output
- Can be used for analog input and digital input

### Bootloader Pins
- GPIO 0: Must be HIGH during normal boot
- GPIO 2: Should be LOW for SD card boot (if using)
- GPIO 12: Should be LOW for SD card boot (if using)
- GPIO 15: Should be HIGH for SD card boot (if using)

### WiFi/Bluetooth Pins
- GPIO 6-11: Reserved for flash memory (do not use)
- GPIO 16, 17: Used for PSRAM (if present)

### PWM Channels
ESP32 has 16 PWM channels available through LEDC peripheral:
- 8 high-speed channels
- 8 low-speed channels
- Frequency range: 1 Hz to 40 MHz
- Resolution: 1-16 bits

### Interrupt Capabilities
All GPIO pins support interrupts with these modes:
- RISING edge
- FALLING edge
- ANY edge (both rising and falling)
- LOW level
- HIGH level

## Recommended GPIO Configurations

### LED Control (GPIO 13)
```c
// Configure GPIO 13 as output for onboard LED
gpio_config_t io_conf = {
    .pin_bit_mask = (1ULL << 13),
    .mode = GPIO_MODE_OUTPUT,
    .pull_up_en = GPIO_PULLUP_DISABLE,
    .pull_down_en = GPIO_PULLDOWN_DISABLE,
    .intr_type = GPIO_INTR_DISABLE
};
gpio_config(&io_conf);
```

### Button Input (GPIO 0)
```c
// Configure GPIO 0 as input with pull-up
gpio_config_t io_conf = {
    .pin_bit_mask = (1ULL << 0),
    .mode = GPIO_MODE_INPUT,
    .pull_up_en = GPIO_PULLUP_ENABLE,
    .pull_down_en = GPIO_PULLDOWN_DISABLE,
    .intr_type = GPIO_INTR_NEGEDGE
};
gpio_config(&io_conf);
```

### Analog Input (GPIO 32-39)
```c
// Configure ADC channel
adc1_config_width(ADC_WIDTH_BIT_12);
adc1_config_channel_atten(ADC1_CHANNEL_4, ADC_ATTEN_DB_11); // GPIO 32
```

## Development Notes
- Use 3.3V logic levels only
- Maximum current per GPIO pin: 40mA
- Total GPIO current limit: 1200mA
- WiFi transmission can cause voltage drops
- Consider using external pull-up/down resistors for critical applications
- Input-only pins cannot source/sink current
