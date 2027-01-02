STM32 FreeRTOS Ultrasonic Distance & Telemetry Node

A deterministic, interrupt-driven real-time distance-sensing node built on an **STM32 NUCLEO-L073RZ** (ARM Cortex-M0+, 20 KB RAM, 192 KB Flash) using **FreeRTOS (`CMSIS_V2`)**, custom bare-metal-style C drivers, and a live Python telemetry pipeline.


![Hero Page](assets/breadboard_setup_main.jpg)
![Live Telemetry Plot](assets/telemetry_plot.png)

## Key Features
- **Hardware-Timed Ultrasonic Sensing:** Custom C driver (`hcsr04.h` / `hcsr04.c`) triggers the HC-SR04 with a 10 µs pulse and measures echo pulse width at **1 µs resolution** using `TIM2` (1 MHz) and rising/falling **EXTI interrupts**—no blocking `while` loops.
- **Deterministic RTOS Concurrency:** Producer-consumer architecture via FreeRTOS (`CMSIS_V2`) decouples time-critical acquisition (`acqTask`, `osPriorityHigh`) from UART serialization (`defaultTask`, `osPriorityNormal`) using a thread-safe message queue (`sampleQueue`).
- **On-Device $O(1)$ Filtering:** Circular-buffer moving-average filter using bitwise `&` index masking (power-of-2 window) to avoid software division/modulo overhead on the Cortex-M0+.
- **Fault-Tolerant Telemetry:** Handles `OUT_OF_RANGE` (`-1.0f`) sentinel values cleanly without stalling the RTOS queue or poisoning the moving-average buffer.
- **Live Visualization & Logging:** Streams CSV telemetry over `USART2` (`115200` baud) to a Python script (`telemetry_plot.py`) using `pyserial` and `matplotlib` for real-time raw vs. filtered plotting and CSV logging.

## Hardware & Wiring
![Hardware Setup](assets/voltage_divider_setup.jpg)
| HC-SR04 Pin | STM32 Pin (Arduino Header) | Notes |
| :--- | :--- | :--- |
| `VCC` | `5V` | Sensor supply |
| `GND` | `GND` | Shared ground |
| `TRIG` | `PA8` (`D7`) | Direct 3.3V GPIO output |
| `ECHO` | `PA9` (`D8`) | **1 kΩ / 2 kΩ voltage divider** (steps 5V echo down to ~3.3V) + `EXTI` rising/falling |

## Engineering Decisions & Tradeoffs
- **32 MHz System Clock (`HSI + PLL`):** Switched from the default 2.097 MHz `MSI` clock to 32 MHz (`HSI 16 MHz × 4 / 2`) so `TIM2` achieves an exact 1 µs tick (`Prescaler = 31`) while giving FreeRTOS and UART ample headroom.
- **Integer Scaling in `snprintf`:** Formatted floating-point distances as scaled integers (`cm_x100`) to avoid linking heavy float `printf` support in `newlib-nano`, conserving Flash.
- **Sentinel Value Handling:** Passing `-1.0f` through `sampleQueue` maintains a steady UART heartbeat when targets are out of range while keeping the filter buffer uncorrupted.

## Software Stack & Tools
- **Firmware:** C, STM32CubeIDE (CubeMX), STM32 HAL, FreeRTOS (`CMSIS_V2`)
- **Host Tooling:** Python 3 (`pyserial`, `matplotlib`, `csv`), PuTTY (`115200` baud)
- **Debugging:** STM32CubeIDE SWD Debugger (Expressions / Live Expressions)

## Getting Started
1. Open the project in **STM32CubeIDE**, build, and flash to the **NUCLEO-L073RZ**.
2. Close any open serial terminals (e.g., PuTTY) holding the COM port.
3. Run the live plotter:
   ```bash
      pip install pyserial matplotlib
         python telemetry_plot.py
