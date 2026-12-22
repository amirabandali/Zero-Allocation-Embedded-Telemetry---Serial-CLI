# Zero-Allocation Embedded Telemetry & Serial CLI

The following is a deterministic embedded C++17 firmware for the **ESP32** that samples analog sensor data on a non-blocking schedule, buffers history in a fixed-capacity circular buffer, and processes real-time UART commands without dynamic heap allocation.

## Key Engineering Highlights

* **Zero Dynamic Allocation:** Eliminates heap fragmentation risks (`new`, `delete`, `String`, `std::vector`) by pre-allocating all storage statically via `std::array` and `constexpr` constants.
* **Templated Ring Buffer (`RingBuffer<T, Capacity>`):** Provides O(1) insertion and FIFO retrieval with automatic oldest-sample overwrite when full.
* **Zero-Copy UART Command Parser:** Reads incoming serial bytes into a bounded 32-byte buffer with overflow protection, slicing and parsing arguments in place via `std::string_view` and `std::from_chars`.
* **Non-Blocking Scheduler & State Machine:** Uses unsigned `millis()` arithmetic for wrap-around-safe periodic sampling alongside a strongly typed `enum class Mode` state machine (`Idle`, `Sampling`, `Alert`).

---

## Hardware & Pinout

Designed and verified in [Wokwi](https://wokwi.com) using an **ESP32 DevKitC v4** (compatible with physical ESP32 hardware):

| Component | ESP32 Pin | Function |
| :--- | :--- | :--- |
| **Potentiometer (`SIG`)** | `GPIO 34` (ADC1) | 12-bit analog sensor input (`0` – `4095`) |
| **Status LED (`+`)** | `GPIO 12` | Threshold alert (`>= 2048`) & manual CLI indicator |
| **UART Serial Monitor** | `TX0` / `RX0` | Command-line interface (`115200 baud`) |

---

## Supported Serial Commands

Open the Serial Monitor at **115200 baud** (`\n` or `\r\n` line endings) to interact with the firmware:

| Command | Description |
| :--- | :--- |
| `START` | Enters `Sampling` mode and resumes periodic ADC reads. |
| `STOP` | Enters `Idle` mode, pauses ADC sampling, and turns off the status LED. |
| `STATUS` | Prints the current state (`Idle`, `Sampling`, `Alert`), buffered sample count, and sampling interval (ms). |
| `DUMP` | Drains and prints all stored readings in `RingBuffer` in chronological (FIFO) order. |
| `RATE <ms>` | Updates the sampling interval at runtime (minimum `50 ms`, e.g., `RATE 500`). |
| `LED ON` / `LED OFF` | Manually sets the status LED output state. |

---

## Project Structure

```text
├── RingBuffer.hpp                # Header-only templated circular buffer (std::array backed)
├── Embedded Simulation.ino       # State machine, non-blocking scheduler, and zero-copy CLI parser
├── diagram.json                  # Wokwi virtual circuit wiring definition
└── README.md
```

---

## How to Run

### Option 1: Browser Simulation (Wokwi)
1. Open a new **ESP32** project in [Wokwi](https://wokwi.com).
2. Create `RingBuffer.hpp` and paste the header code; replace `Embedded Simulation.ino` and `diagram.json` with the files from this repository.
3. Click **Start Simulation**, open the Serial Monitor, and twist the potentiometer or send CLI commands.

### Option 2: Physical ESP32 Hardware
1. Wire a potentiometer wiper to `GPIO 34` (`3V3` and `GND` on outer pins) and an LED + current-limiting resistor to `GPIO 12`.
2. Compile and flash with PlatformIO or Arduino IDE (`C++17` enabled, `115200` baud).
