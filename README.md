# MEAM510 Labs

This repository contains lab code for MEAM5100: Design of Mechatronic Systems. The labs progress from low-level AVR C programming to ESP32/Arduino sketches for sensing, PWM control, web-based control, motor driving, and encoder feedback.

## Repository Structure

```text
meam510_labs/
├── Lab1 /
│   ├── 1.2.3.c
│   ├── 1.2.4.c
│   ├── 1.3.1.c
│   ├── 1.3.2.c
│   ├── 1.3.3.c
│   ├── 1.4.1.c
│   ├── 1.4.2.c
│   └── 1.4.3.c
├── Lab2/
│   ├── 2.1.1.c
│   ├── 2.1.3.c
│   ├── 2.2.3.c
│   └── 2.3.2 & 2.4.2.c
├── Lab3/
│   ├── 3.1.2.c
│   └── 3.1.3.c
└── Lab4/
    ├── SHI_MING_4.1.1/
    ├── SHI_MING_4.1.2/
    ├── SHI_MING_4.1.3a/
    ├── SHI_MING_4.1.3b/
    ├── SHI_MING_4.1.4/
    └── SHI_MING_4.1.5/
```

Note: the `Lab1 ` directory currently includes a trailing space in its folder name.

## Lab Topics

### Lab 1: AVR GPIO, Timing, and PWM

Lab 1 introduces low-level embedded C programming on the MEAM microcontroller platform using `MEAM_general.h`.

Covered concepts:

- Clock configuration with `_clockdivide(0)`.
- Digital output using `DDRB`, `PORTB`, and bit macros such as `set`, `clear`, and `toggle`.
- LED blinking and timing with `_delay_ms`.
- PWM generation using Timer0 registers.
- Duty-cycle control for LED brightness.
- A heartbeat-style LED brightness pattern implemented through PWM.

Representative files:

- `Lab1 /1.2.3.c`: configures PB7 as an output and toggles an LED.
- `Lab1 /1.4.3.c`: uses Timer0 PWM to create a heartbeat-style LED pattern with decreasing brightness.

### Lab 2: Digital Input, USB Serial, Timers, and Input Capture

Lab 2 expands the embedded C work to include button input, USB serial communication, timer configuration, and signal frequency classification.

Covered concepts:

- Button input using pull-up or external resistor configurations.
- USB serial setup with `m_usb_init`.
- Timer3 configuration and input-capture timing.
- Measuring signal periods using captured timer counts.
- Classifying input frequencies and driving different LEDs based on detected timing.

Representative files:

- `Lab2/2.1.1.c`: reads a switch input on PC7 and controls an LED on PB7.
- `Lab2/2.3.2 & 2.4.2.c`: uses Timer3 input capture to classify signal periods near 22 Hz and 770 Hz, then indicates the result with LEDs.

### Lab 3: ADC and Analog Sensing

Lab 3 focuses on analog input using the AVR ADC subsystem.

Covered concepts:

- ADC setup with Vcc reference voltage.
- ADC prescaler configuration.
- Digital-input disable registers for analog pins.
- Channel selection across ADC0-ADC13.
- Reading potentiometer values.
- Mapping raw ADC counts to physical angles.
- Scanning multiple analog channels.

Representative files:

- `Lab3/3.1.2.c`: reads and prints a single ADC channel over USB.
- `Lab3/3.1.3.c`: scans two potentiometer channels and converts ADC counts to approximate angles.

### Lab 4: Arduino/ESP32, Web Control, Motors, and Encoders

Lab 4 uses Arduino-style `.ino` sketches, ESP32 GPIO, Wi-Fi, PWM, and web-server control.

Covered concepts:

- GPIO input/output using Arduino APIs.
- Wi-Fi soft access point setup.
- HTML-based browser control using the provided `html510` server code.
- ESP32 PWM output with LEDC.
- SN754410 H-bridge motor direction and speed control.
- Encoder pulse counting using interrupts.
- Web endpoints for speed and direction commands.

Representative files:

- `Lab4/SHI_MING_4.1.1/SHI_MING_4.1.1.ino`: basic switch-controlled LED.
- `Lab4/SHI_MING_4.1.5/SHI_MING_4.1.5.ino`: Wi-Fi controlled motor drive with PWM speed control, direction switching, startup kick, braking delay, and encoder pulse counting.

## Hardware and Software Context

The earlier labs are written for the MEAM AVR microcontroller environment and depend on course-provided headers such as:

- `MEAM_general.h`
- `m_usb.h`

The later labs are Arduino/ESP32 sketches and use:

- Arduino IDE or compatible ESP32 toolchain.
- ESP32 board support package.
- Course-provided `html510.cpp` and `html510.h` for simple web-server handling.
- Supporting web UI headers such as `my_web.h`.

## How to Use

### AVR C Labs

The `.c` files are intended to be compiled and flashed using the MEAM5100 course toolchain. They are not standalone desktop C programs because they directly access microcontroller registers and course-provided headers.

Typical workflow:

```text
1. Open the target lab file.
2. Build it with the course AVR toolchain.
3. Flash it to the course microcontroller board.
4. Observe GPIO, LED, timer, ADC, or USB serial behavior on the hardware.
```

### Arduino/ESP32 Labs

For Lab 4 sketches:

```text
1. Open the corresponding .ino folder in the Arduino IDE.
2. Select the correct ESP32 board and port.
3. Install required ESP32 board support if needed.
4. Upload the sketch.
5. Use the serial monitor or browser interface depending on the exercise.
```

For web-controlled sketches, connect to the ESP32 Wi-Fi access point shown in the code or serial monitor, then open the printed IP address in a browser.

## Skills Demonstrated

- Low-level C programming for microcontrollers.
- Direct register manipulation for GPIO, timers, PWM, input capture, and ADC.
- USB serial debugging.
- Analog sensor calibration and mapping.
- Arduino/ESP32 programming.
- Wi-Fi access point setup and browser-based control.
- H-bridge motor control with PWM and direction pins.
- Encoder interrupt handling.
- Hardware debugging and iterative embedded-system testing.

## Notes

- This repository is organized by lab exercise rather than as one buildable software package.
- Some files depend on course-specific headers and hardware, so they are not expected to compile without the MEAM5100 environment.
- `.DS_Store` files are macOS metadata files and are not part of the lab logic.
