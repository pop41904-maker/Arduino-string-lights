# Arduino Multi-Mode LED Controller

A non-blocking Arduino project for controlling multiple LED lighting animations using pushbuttons, `millis()` timing, and built-in error state handling.

## Overview

This project implements a state-machine LED controller on Arduino. Instead of using `delay()`, all animations, button debouncing, and error recovery routines are driven by `millis()`, keeping the microcontroller responsive to user input at all times.

### Key Features
* **Non-blocking Execution:** Smooth animations and instant button response without halting the main loop.
* **Software Debouncing:** 10ms polling filter to eliminate mechanical button bounce.
* **Multiple Lighting Modes:** Includes steady off, asymmetric blinking, slow breathing (PWM), fast strobe, and rapid pulsing (PWM).
* **Error State & Auto-Reset:** Automatically triggers an error indicator if the mode counter exceeds the valid range, then safely resets back to Mode `0`.
* **Serial Telemetry:** Outputs system status, active modes, and error events via Serial Monitor (`9600 baud`).

---

## Hardware Requirements

* **1x** Arduino Board (Uno, Nano, Mega, or compatible with PWM support on Pin 11)
* **3x** LEDs (e.g., Red for Error, Green for Power/State, Blue/White for Modes)
* **3x** 220Ω Resistors (current-limiting for LEDs)
* **2x** Tactile Pushbuttons
* **1x** Breadboard & Jumper Wires

---

## Wiring & Pinout

The buttons use internal pull-up resistors (`INPUT_PULLUP`), so they should be wired directly between the digital pin and `GND` (no external pull-up resistors required).

| Component | Arduino Pin | Connection / Notes |
| :--- | :---: | :--- |
| **Mode LED (`led_modes`)** | `D11` (PWM) | Anode (+) via 220Ω resistor to Pin 11; Cathode (-) to GND |
| **State LED (`led_state`)** | `D12` | Anode (+) via 220Ω resistor to Pin 12; Cathode (-) to GND |
| **Error LED (`led_error`)** | `D13` | Anode (+) via 220Ω resistor to Pin 13; Cathode (-) to GND |
| **Power Button (`button_state`)** | `D2` | Connect between Pin 2 and GND |
| **Mode Button (`button_mode`)** | `D3` | Connect between Pin 3 and GND |

### ASCII Schematic

```text
  Arduino
  +-----+
  | D11 |---[ 220Ω ]---(>|)---+  Mode LED (PWM)
  | D12 |---[ 220Ω ]---(>|)---+  State LED
  | D13 |---[ 220Ω ]---(>|)---+  Error LED
  |     |                     |
  |  D2 |---[ BTN_STATE ]-----+
  |  D3 |---[ BTN_MODE  ]-----+
  |     |                     |
  | GND |---------------------+
  +-----+
```

---

## Operating Modes & Controls

### Controls
1. **Power / State Button (`Pin 2`):** Toggles the system ON or OFF (`led_state` indicates active status). Turning the system ON resets the current animation step cleanly.
2. **Mode Button (`Pin 3`):** Cycles through the lighting modes (works only when the system is powered ON).

### Mode Breakdown

| Mode ID | Name | Behavior Description |
| :---: | :--- | :--- |
| **0** | **Standby / Off** | Mode LED remains turned OFF while the system is active. |
| **1** | **Asymmetric Blink** | Cycles `1000ms` OFF → `1000ms` ON (`500ms` + `500ms` off phases). |
| **2** | **Slow Breathing** | Smooth PWM fade in and out (step interval: `6ms`). |
| **3** | **Fast Strobe** | Rapid digital blinking (`75ms` ON / `75ms` OFF). |
| **4** | **Fast Pulse** | High-speed PWM fade in and out (step interval: `2ms`). |
| **> 4** | **Error State** | Turns off `led_state`, lights up `led_error` for `150ms`, logs to Serial, and resets to **Mode 0**. |

---

## Getting Started

1. **Assemble the Circuit:** Follow the pinout table above to connect your LEDs, resistors, and buttons.
2. **Upload the Code:** Open the `.ino` sketch in the Arduino IDE, select your board and COM port, and click **Upload**.
3. **Monitor Output (Optional):** Open the Serial Monitor (`Ctrl+Shift+M`) at **9600 baud** to view real-time state logs:
   ```text
   Program start!
   LED state: 1
   Now mode is active: 1
   ...
   Error state! Resetting mode to 0.
   ```

---

## Possible Future Improvements

* Save the last active mode to `EEPROM` so it persists after power loss.
* Add a long-press action on `button_mode` to jump directly back to Mode `0`.
* Replace the `flag_mode > 4` error trigger with seamless wrap-around (`Mode 4` → `Mode 0`) if error testing is no longer needed.
