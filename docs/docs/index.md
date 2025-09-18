# AI-Blink ESP32 Documentation

<div class="grid cards" markdown>

- :material-robot-happy-outline:{ .lg .middle } __AI-Blink Overview__

    ---

    AI-Blink is an ESP32-based LED control system that implements four distinct LED patterns that can be cycled through using an external button. This project demonstrates GPIO control, PWM LED brightness control, button debouncing, and FreeRTOS task management.

    [:octicons-arrow-right-24: Getting Started](getting-started/overview.md)

- :material-code-braces:{ .lg .middle } __API Reference__

    ---

    Complete API documentation for all functions, data types, and constants used in the AI-Blink system. Includes detailed parameter descriptions and usage examples.

    [:octicons-arrow-right-24: API Reference](api/functions.md)

- :material-cog:{ .lg .middle } __Hardware Specs__

    ---

    Detailed specifications for the Adafruit HUZZAH32 ESP32 board, GPIO pin mappings, PWM capabilities, and hardware requirements for the AI-Blink system.

    [:octicons-arrow-right-24: Hardware Specs](specs/hardware.md)

- :material-brain:{ .lg .middle } __AI Development__

    ---

    Insights into the AI-assisted development process used to create AI-Blink, including lessons learned and best practices for AI code generation.

    [:octicons-arrow-right-24: AI Development](development/ai-generation.md)

</div>

## Quick Start

=== "Hardware Setup"

    1. Connect LED to GPIO 13
    2. Connect button to GPIO 12 and GND
    3. Power the ESP32 board

=== "Build & Flash"

    ```bash
    # Set up ESP-IDF environment
    export IDF_PATH=/path/to/esp-idf
    source $IDF_PATH/export.sh

    # Build the project
    idf.py build

    # Flash to device
    idf.py flash
    ```

=== "Usage"

    1. Power on the device
    2. LED starts in "Steady" pattern
    3. Press button to cycle through patterns:
        - Steady (full brightness)
        - Slow Blink (1Hz)
        - Fast Blink (2Hz)
        - Pulse Fade (breathing effect)

## Features

- :material-lightbulb-on-outline: **4 LED Patterns**: Steady, Slow Blink, Fast Blink, Pulse Fade
- :material-waveform: **Hardware PWM**: 13-bit resolution for smooth brightness control
- :material-gesture-tap-button: **Button Debouncing**: Reliable input handling with 200ms debounce
- :material-timeline-clock-outline: **FreeRTOS Tasks**: Concurrent LED control and button monitoring
- :material-console: **Serial Debugging**: Comprehensive logging for development
- :material-license: **Open Source**: Apache 2.0 licensed

## Project Structure

```
ai-blink/
├── 📄 CMakeLists.txt          # Main project configuration
├── 📄 LICENSE                 # Apache 2.0 License
├── 📄 README.md               # Project overview
├── 📁 main/
│   ├── 📄 CMakeLists.txt      # Component build configuration
│   └── 📄 main.c              # Main application code
├── 📁 docs/                   # Documentation
└── 📁 build/                  # Build artifacts
```

## Key Technologies

- **ESP32-WROOM-32** microcontroller
- **ESP-IDF v5.5.1** development framework
- **FreeRTOS** real-time operating system
- **LEDC** peripheral for PWM control
- **GPIO** for digital I/O operations

## Contributing

We welcome contributions! Please see our [contributing guide](development/contributing.md) for details on how to get involved.

## License

This project is licensed under the **Apache License 2.0** - see the [LICENSE](../LICENSE) file for details.

---

**🎉 Happy coding with AI-Blink! May your LEDs always blink in perfect harmony! ✨**
