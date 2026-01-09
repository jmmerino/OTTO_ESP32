# Otto ESP32 - AI Coding Agent Instructions

## Project Overview
This is an ESP32-based Otto DIY robot project using Arduino framework via PlatformIO. Otto is a bipedal robot with servo-controlled legs/feet, a buzzer, and an 8x8 LED matrix for expressions.

## Architecture

### Hardware Pin Configuration (ESP32)
- **Servos**: LeftLeg=2, RightLeg=3, LeftFoot=4, RightFoot=5
- **Buzzer**: Pin 13
- **LED Matrix (MAX7219)**: DIN=A3, CS=A2, CLK=A1, Orientation=1 (Top)

Pin definitions are in [src/main.cpp](../src/main.cpp) lines 10-18. When modifying pins, update all three components (servo definition, buzzer, and matrix pins).

### Core Dependencies
- **OttoDIYLib** (v13.0.0): Main library providing Otto class with movement, sounds, and LED matrix control
- **ESP32Servo** (v3.0.9): Servo control for ESP32 platform

Configured in [platformio.ini](../platformio.ini). Use `pio lib search` to check library versions before updating.

## Developer Workflows

### Build & Upload
```bash
# Build project
pio run --environment esp32dev

# Upload to device
pio run --target upload --environment esp32dev

# List connected devices
pio device list
```

**Important**: PlatformIO commands must be run from workspace root (`/Users/jesusmerino/Code/OTTO Projects/OTTO_ESP32`). The project has a single environment (`esp32dev`) - always specify it explicitly.

### Common Issues
- **Build failures**: Usually caused by missing/incompatible library versions. Check that OttoDIYLib and ESP32Servo are installed via PlatformIO's library manager, not Arduino IDE.
- **Upload failures**: Verify ESP32 is connected and correct port is auto-detected. Use `pio device list` to confirm.

## Code Patterns

### Otto Movement API
All movements use pattern: `Otto.<action>(steps, time_ms, direction)`
- Direction: `1` = forward/left, `-1` = backward/right
- Time controls speed: higher = slower (typical range: 600-2000ms)
- Example: `Otto.walk(2, 1000, 1)` = 2 steps forward at 1000ms per step

### LED Matrix Expressions
Two approaches:
1. **Static**: `Otto.putMouth(expressionName)` - instant display
2. **Animated**: `Otto.putAnimationMouth(animationName, frame)` - requires loop with delays

Expression names (e.g., `smile`, `happyOpen`, `heart`, `thunder`) are defined in OttoDIYLib. Some use numeric IDs (e.g., `zero` through `9`, `21`=diagonal).

### Sound/Music
- `Otto.sing(S_connectionName)`: Predefined melodies (e.g., `S_happy`, `S_surprise`, `S_fart1`)
- `Otto._tone(note, duration, pause)`: Single tone
- `Otto.bendTones(start_freq, end_freq, increment, pause, steps)`: Sweeping tones

All sound constants (S_*) are from OttoDIYLib.

## Project Conventions

### Initialization Pattern
```cpp
Otto Otto;  // Global instance
void setup() {
  Otto.init(LeftLeg, RightLeg, LeftFoot, RightFoot, true, Buzzer);
  Otto.initMATRIX(DIN, CS, CLK, Orientation);
  Otto.sing(S_connection);  // Wake-up sound
  Otto.home();              // Center servos
}
```

Always call `Otto.home()` after movements to reset servo positions before new actions.

### Timing & Delays
Use `delay()` liberally between actions to ensure movements/sounds complete. Current demo uses 50-100ms delays between sequences. Without delays, commands may conflict.

## File Structure
- `src/main.cpp`: Single-file demo showcasing all Otto capabilities
- `platformio.ini`: Build configuration and dependencies
- `include/`, `lib/`, `test/`: Standard PlatformIO structure (currently unused)

## When Adding Features

1. **New movements**: Check OttoDIYLib documentation for available methods. Library provides 15+ movement primitives (walk, turn, bend, shake, moonwalker, crusaito, etc.)
2. **Custom expressions**: Use `Otto.putMouth()` with custom byte arrays following MAX7219 8x8 matrix format
3. **Behavioral sequences**: Chain movements with appropriate delays and always return to `Otto.home()` to prevent servo drift

## External Resources
- OttoDIY official site: https://www.ottodiy.com/
- Library repo: https://github.com/OttoDIY/OttoDIYLib
- PlatformIO ESP32 docs: https://docs.platformio.org/en/latest/boards/espressif32/esp32dev.html
