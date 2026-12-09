# Mouse Jiggler for STM32F072 Discovery

A tiny **USB HID mouse jiggler** for the **STM32F072B-Discovery** board ("USER USB" connector), written as an Arduino sketch.

No more twitchy cursor – instead, a slight move every few seconds. That's enough to keep the screen active and prevent the PC from locking or going to sleep.

![Mouse jiggler on the STM32F072 Discovery board](https://github.com/user-attachments/assets/d1321528-ae20-4546-8e10-392d3ae91499)

## How it works

- The board enumerates as a standard USB mouse – no driver or software on the PC needed.
- At a random interval between 5 and 20 seconds, the cursor moves by -3 … +3 pixels.
- The four on-board LEDs (LD3–LD6) show a new random pattern on every move.

## Build and flash

1. Install [STM32duino](https://github.com/stm32duino/Arduino_Core_STM32) in the Arduino IDE.
2. Board: **Discovery F072RB** (STM32F072B-DISCO).
3. USB support: **HID (keyboard and mouse)**.
4. Open `Mouse_Jiggler_STM32F072.ino`, upload via the ST-Link connector.
5. Connect the **USER USB** connector to the PC.

## Hardware

- STM32F072B-Discovery board
- USB cable to the USER USB port
