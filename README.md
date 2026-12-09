# Fingerprint Safe

A manual safe that I converted to open with a fingerprint. It runs on batteries, and a power-on-demand design means the batteries keep going for years.

![Type: Personal project](https://img.shields.io/badge/Type-Personal%20project-blue)
![Status: In use](https://img.shields.io/badge/Status-In%20use-brightgreen)
![Category: Embedded](https://img.shields.io/badge/Category-Embedded-purple)
![Arduino](https://img.shields.io/badge/Arduino-00878F?logo=arduino&logoColor=white)

![Fingerprint Safe poster: reader and power button outside, electronics inside the safe door](project_poster.png)

## 📚 Contents

- [Project Description](#project-description)
- [How it works](#operation)
- [Technology and engineering decisions](#technology)
- [Project structure](#structure)
- [File guide](#files)
- [Installation and setup](#setup)
- [Hardware and components](#hardware)
- [Authors and contributions](#authors)
- [Future work](#future)

<a id="project-description"></a>
## 🎯 Project Description

This was one of my first projects: turning an ordinary manual safe into a fingerprint safe. The hard part wasn't the fingerprint recognition. It was making a battery-powered device last a long time without anyone having to think about it.

It's still in use today, many years later.

<a id="operation"></a>
## ⚙️ How It Works

1. **Press the button.** A fingerprint reader and a power button are mounted on the outside of the door. Pressing the button connects the electronics to the battery. When the safe isn't being used, the electronics are **completely disconnected** from the battery, so nothing drains it.
2. **Battery check.** On power-up, an RGB LED shows the battery state for a moment:
   - 🟢 Green: battery OK.
   - 🔴 Red: battery low.
3. **Scan.** The LED turns blue and the reader waits for a finger.
4. **Open.** If the fingerprint matches one of the registered users, a MOSFET energises the **solenoid lock** for 5 seconds and the door can be opened. Otherwise the lock stays closed.

<a id="technology"></a>
## 🛠️ Technology and Engineering Decisions

| Technology or component | Role in this build | What I personally did |
| --- | --- | --- |
| Arduino | Controls the reader, LED and lock | Wrote the unlock firmware and the enrolment tool |
| FPC1020 capacitive fingerprint reader (UART) | Stores and matches fingerprints | Wired it over SoftwareSerial; enrolled and managed users |
| Push button | Connects the battery only when needed | Designed the power-on-demand circuit |
| MOSFET | Switches the solenoid's current | Sized and wired the solenoid driver |
| Solenoid lock | Releases the door | Fitted it inside the safe door |
| RGB LED + voltage divider | Battery status and scan feedback | Added the battery-level check on an analog pin |
| 3D-printed housings (SolidWorks) | Reader and electronics mounts | Designed and printed the base and plate |

### 🔍 Engineering Spotlight: Ultra-low power by cutting the power completely

**Why I used it:** a safe is opened a few times a week at most, but it has to work every time, on batteries, for years. Even a microcontroller in deep sleep still draws a little current, and so does the fingerprint reader.

**Implementation:**
- My first approach put the Arduino into deep sleep and woke it on an interrupt ([`cassaforte_sketck.ino`](cassaforte_sketck/cassaforte_sketck.ino) with the `LowPower` library).
- I calculated the consumption and chose a more creative and more effective solution: **detach the power completely**.
- The button powers the whole circuit only while it's being used. The firmware ([`always_wake.ino`](always_wake/always_wake.ino)) can then simply run from start to finish at each power-up, with no sleep logic at all, and standby consumption is zero.
- This is why the safe is still going strong after years. The project also taught me the basics of power electronics: using a **MOSFET** to drive an inductive load like the solenoid.

<a id="structure"></a>
## 🔧 Project Structure

```
Battery ──[push button]──▶ Arduino ──SoftwareSerial──▶ FPC1020 fingerprint reader
                              ├──▶ RGB LED (battery / scanning status)
                              ├──◀ voltage divider (battery level)
                              └──▶ MOSFET ──▶ solenoid lock
```

<a id="files"></a>
## 📁 File Guide

| File or folder | Why open it? |
| --- | --- |
| [`always_wake/always_wake.ino`](always_wake/always_wake.ino) | Unlock firmware for the power-on-demand design: battery check, scan, open |
| [`my_enroll/my_enroll.ino`](my_enroll/my_enroll.ino) | Serial menu for adding, listing and deleting fingerprints |
| [`cassaforte_sketck/cassaforte_sketck.ino`](cassaforte_sketck/cassaforte_sketck.ino) | Earlier sleep/wake-on-interrupt approach |
| `funzioni_da_inserire/` | Draft of extra features (on-device enrol/reset buttons) |
| `3d_da_stampare/`, `*.SLDPRT` | 3D-printable parts (STL) and SolidWorks sources |
| `id_sesnsor_collegamenti.fzz` | Fritzing wiring of the sensor |
| `FPC1020/`, `UART Fingerprint Reader/`, `SFGDemoV2.0/` | Sensor library, vendor PC tools and docs |

<a id="setup"></a>
## 🚀 Installation and Setup

**Requirements:** Arduino IDE with the `FPC1020` library (included in this repo); the hardware listed below.

1. **Prepare:** connect the following to the Arduino:
   - FPC1020: TX → pin 4, RX → pin 3
   - RGB LED: pins 8/9/10, common pin 11
   - MOSFET gate for the solenoid: pin 5
   - battery divider: A1
2. **Enrol:** flash `my_enroll.ino`, open the serial monitor at 19200 baud, choose `1` and register your fingerprints.
3. **Configure:** put the enrolled user IDs in the `if (l_ucFPID == ...)` checks in `always_wake.ino`, then flash it.
4. **Verify:** press the power button. The LED flashes green (or red if the battery is low), then turns blue. Place a registered finger and the solenoid releases for 5 seconds.

<a id="hardware"></a>
## 🧩 Hardware and Components

| Component | Quantity | Function |
| --- | ---: | --- |
| Arduino board | 1 | Controller |
| FPC1020 UART fingerprint reader | 1 | Fingerprint storage and matching |
| Push button | 1 | Power on demand |
| MOSFET | 1 | Solenoid driver |
| Solenoid lock | 1 | Door release |
| RGB LED | 1 | Status feedback |
| Battery pack | 1 | Power supply |
| 3D-printed base and plate | — | Mounts for the reader and electronics |

<a id="authors"></a>
## 👤 Authors and Contributions

- **Luca Hardonk** did the whole project: power design, electronics, firmware, 3D-printed parts and installation in the safe.
- The fingerprint routines are based on the FPC1020 demo code by Deray (2015), included in the sketches.

<a id="future"></a>
## 🔭 Future Work

- **What I'd add:** on-device enrol and reset buttons (drafted in `funzioni_da_inserire/`), so new users can be added without a computer.
- **What I'd do differently:** keep the user IDs in the sensor's database instead of hard-coding them in the firmware.
