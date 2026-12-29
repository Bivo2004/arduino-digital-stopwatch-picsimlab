# Digital Stopwatch with Lap Memory (Arduino Uno / PICSimLab)

An **Embedded Systems** course project at **The Egyptian E-Learning University (EELU)** implementing a non-blocking digital stopwatch on an **Arduino Uno (ATmega328P)**, driving a multiplexed 4-digit 7-segment display with 3 push buttons and a 5-lap memory buffer—fully simulated and validated in **PICSimLab**[cite: 15, 17].

## Features
* **Non-Blocking Timing:** Uses `millis()` instead of `delay()` so the multiplexed display stays refreshed without blocking button polling[cite: 17, 25].
* **3 Push Buttons (Active-LOW with `INPUT_PULLUP`):**
  * `A0` — **Start / Stop** (resumes seamlessly from paused time)
  * `A1` — **Reset** (clears elapsed time, laps, and view state)
  * `A2` — **Lap** (records up to 5 laps while running; cycles through saved laps when stopped)[cite: 17, 21]
* **Software Debouncing:** 200 ms non-blocking debounce filter[cite: 23].
* **Display:** 4-digit multiplexed 7-segment display via the `SevSeg` library (`SS.cc` format, wrapping after `99.99 s`)[cite: 17, 25, 26].

## Pin Assignment
| Component | Signal | Arduino Pin | PICSimLab Port |
| :--- | :--- | :--- | :--- |
| 7-Segment Display | Segments `a–g` | `D2–D8` | `PD2–PB0` |
| 7-Segment Display | Decimal Point (`dp`) | `D9` | `PB1` |
| 7-Segment Display | Digits `D1–D4` | `D10–D13` | `PB2–PB5` |
| Push Button 1 | Start / Stop | `A0` | `PC0/A0` |
| Push Button 2 | Reset | `A1` | `PC1/A1` |
| Push Button 3 | Lap / View Laps | `A2` | `PC2/A2`[cite: 17, 19] |

## How to Run in PICSimLab
1. Open **Arduino IDE**, install **SevSeg by Dean Reading**, open `Stopwatch.ino`, and verify/export compiled binary (`Sketch → Export Compiled Binary`)[cite: 24, 25]. *(Or use the precompiled `Stopwatch.ino.hex` included in this repo.)*[cite: 25]
2. Open **PICSimLab** → `Board → Arduino Uno`[cite: 18].
3. `File → Load Hex` → select `Stopwatch.ino.hex` (not `with_bootloader`)[cite: 18, 25].
4. `Modules → Spare Parts` → add **7 Segments Display** (`Active = HIGH`, `Type = 4 Mux.`) and **Push Buttons** (`Active = LOW`), wiring pins per the table above[cite: 18, 19].

## Documentation
* [Project Report (PDF)](Stopwatch_Documentation.pdf)[cite: 15]
* [Presentation Deck (PPTX)](Stopwatch_Presentation.pptx)[cite: 27]

## Team
Bevnoty Mamdouh Beshay, Mohamed Ahmed Mohamed Ahmed Taha Smaha, Andrew Ashraf Ibrahim, Amr Danny Aly, Mohamed Mostafa Mohamed Mostafa Elshamy[cite: 15]
