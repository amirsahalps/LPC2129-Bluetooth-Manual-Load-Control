# LPC2129-Bluetooth-Manual-Load-Control
# Dual-Mode Load Control using LPC2129 (Bluetooth + Manual)

Embedded C firmware for the **ARM7 LPC2129** microcontroller (Rydo Labs RB-44 board) allowing control of two loads (Bulb and Fan) via **HC-05 Bluetooth** or **physical push buttons**, with a toggleable mode switch and 20 ms software debouncing.

## Hardware Used
- **Microcontroller Board:** Rydo Labs RB-44 (LPC2129 ARM7, 12 MHz crystal)
- **Wireless Module:** HC-05 Bluetooth Module (UART0, 9600 baud)
- **Outputs:** 3 Onboard LEDs (Bulb, Fan, Mode Status)
- **Inputs:** 3 Onboard Push Buttons (Active-LOW)
- **Software/Tools:** Keil µVision, Flash Magic, Serial Bluetooth Terminal (Android)

## Pin Mapping (Rydo Labs RB-44)

| Component | Function | LPC2129 Pin |
|---|---|---|
| **HC-05 TXD** | UART0 Receive | `P0.1` (`RXD0`) |
| **HC-05 RXD** | UART0 Transmit | `P0.0` (`TXD0`) |
| **HC-05 VCC / GND** | Power | `+5V` / `GND` |
| **SW1** | Bulb Toggle (Manual Mode) | `P0.14` |
| **SW2** | Fan Toggle (Manual Mode) | `P0.15` |
| **SW3** | Mode Select (Bluetooth ↔ Manual) | `P0.16` |
| **LED 1** | Bulb Indicator | `P0.17` |
| **LED 2** | Fan Indicator | `P0.18` |
| **LED 3** | Status LED (ON = Bluetooth Mode) | `P0.19` |

## Bluetooth Commands (9600 Baud, 8N1)
| Command | Action | Feedback Message |
|---|---|---|
| `1` | Bulb ON | `BT bulb on` |
| `2` | Bulb OFF | `BT bulb off` |
| `3` | Fan ON | `BT fan on` |
| `4` | Fan OFF | `BT fan off` |

## Key Features
- **Non-blocking UART polling (`uart_rx_ready()`):** Ensures physical mode switching (`SW3`) responds immediately without freezing while waiting for serial data.
- **20 ms Switch Debouncing:** Prevents false double-toggles from mechanical contact bounce on `SW1`, `SW2`, and `SW3`.
- **Dual-Mode Feedback:** Sends live status strings over UART0 on startup and on every state/mode change.

## How to Run
1. Build the project in **Keil µVision** (`F7`) to generate `arm.hex`.
2. Flash `arm.hex` to the **LPC2129** via **Flash Magic** (12 MHz oscillator, 9600 baud).
3. Disconnect the PC serial cable and connect the **HC-05** module to `P0.0`, `P0.1`, `+5V`, and `GND`.
4. Pair your phone with **HC-05** (PIN `1234` or `0000`) and connect using **Serial Bluetooth Terminal**.
