# Mud Rover: A Compact, Low-Fidelity Rover for Tough Terrain

[![Paper](https://img.shields.io/badge/Springer-LNNS%20vol.%20867-blue)](https://doi.org/10.1007/978-981-99-8937-9_9)
[![DOI](https://img.shields.io/badge/DOI-10.1007%2F978--981--99--8937--9__9-informational)](https://doi.org/10.1007/978-981-99-8937-9_9)
![Award](https://img.shields.io/badge/Robotronics%201.0%20(2019)-2nd%20Runner--Up-orange)
![Team](https://img.shields.io/badge/Team-SPARK%2C%20RUET-green)

<p align="center">
  <img src="images/rover-v3-hero.jpg" width="720" alt="Mud Rover version 3 with manipulator arm">
</p>

A small, low-cost rover built from off-the-shelf parts that can drive over sand, mud, brick and stone paths, climb slopes and pick up objects with its claw. The project started as Team SPARK's entry for **Robotronics 1.0 (2019)**, where it won **2nd Runner-Up**. We then iterated it through several versions and wrote it up as a peer-reviewed paper.

Built between 2019 and 2023; the paper was written in 2023 and published in March 2024.

> **Note:** This repo has the paper, photos and design overview, and the control firmware and main board PCB layout in [firmware/](firmware/) and [hardware/](hardware/).

---

## Status and comparison

- **Status:** Completed hardware prototype with firmware, PCB files, and published paper ([Springer LNNS vol. 867](https://doi.org/10.1007/978-981-99-8937-9_9)); not a hosted web service.
- **Collaboration:** Collaboration is invited — open an issue or pull request, or reach out via my [GitHub profile](https://github.com/Oliul-Taj).
- **Comparison:** Compared to research UGVs like the [Clearpath Jackal](https://clearpathrobotics.com/jackal-small-unmanned-ground-vehicle/) or indoor ROS platforms like [TurtleBot3](https://github.com/ROBOTIS-GIT/turtlebot3), Mud Rover targets rough-terrain survivability on a published ~$179 BOM (3.8 kg mass, 38.5 cm safe drop height, >45 min full-throttle runtime, custom ATmega328P PCB with FlySky i-BUS control).

## Publication

**Design Implication of a Compact-Sized, Low-Fidelity Rover for Tough Terrain Exploration**
Mir Oliul Pasha Taj, Md. Rajibul Hassen
*Proceedings of the 2nd International Conference on Big Data, IoT and Machine Learning (BIM 2023)*, Lecture Notes in Networks and Systems, vol. 867, pp. 123–138. Springer, Singapore. First online 30 March 2024.

- Published version: https://doi.org/10.1007/978-981-99-8937-9_9
- Author's accepted manuscript: [paper/Taj_Hassen_BIM2023_Low-Fidelity_Rover_AAM.pdf](paper/Taj_Hassen_BIM2023_Low-Fidelity_Rover_AAM.pdf)

```bibtex
@inproceedings{taj2024rover,
  author    = {Taj, Mir Oliul Pasha and Hassen, Md. Rajibul},
  title     = {Design Implication of a Compact-Sized, Low-Fidelity Rover for Tough Terrain Exploration},
  booktitle = {Proceedings of the 2nd International Conference on Big Data, IoT and Machine Learning (BIM 2023)},
  series    = {Lecture Notes in Networks and Systems},
  volume    = {867},
  pages     = {123--138},
  publisher = {Springer, Singapore},
  year      = {2024},
  doi       = {10.1007/978-981-99-8937-9_9}
}
```

---

## In action

<p align="center">
  <img src="images/terrain-run.gif" width="520" alt="Rover driving over rough ground">
</p>

| Climbing | Slope tests | Test arena |
|---|---|---|
| <img src="images/climb-test.jpg" width="260"> | <img src="images/slope-tests.jpg" width="260"> | <img src="images/test-arena.jpg" width="260"> |

---

## Versions

<p align="center"><img src="images/rover-versions.jpg" width="760" alt="Rover versions 1 to 3"></p>

| Version 1 | Version 2 | Frame iterations |
|---|---|---|
| <img src="images/rover-v1.jpg" width="260"> | <img src="images/rover-v2-field.jpg" width="260"> | <img src="images/frame-iterations.jpg" width="260"> |

- **v1:** Chassis made from 3 mm iron bar, with little shock absorption.
- **v2 / v3:** Lightweight 5 mm stainless-steel pipe frame with a counter-linked suspension, plus a sealed plastic/wood/plexiglass electronics box for waterproofing.
- **v3:** The manipulator arm moved from a single degree of freedom to a claw and clamping mechanism, with weight rebalanced off the front.

---

## System design

| Architecture | Block diagram |
|---|---|
| <img src="images/system-architecture.png" width="400"> | <img src="images/system-block-diagram.jpg" width="400"> |

<p align="center"><img src="images/communication-system.jpg" width="640" alt="Manual and autonomous communication systems"></p>

- **Control:** A master/slave pair of AVR ATmega microcontrollers linked over I2C. An optional ESP32 high-level unit adds Wi-Fi and vision-based autonomous commands.
- **Manual control:** An HC-05 Bluetooth module with a mobile app, or a FlySky FS-i6 transmitter with an FS-iA6B receiver (i-Bus).
- **Drive:** Four 12 V, 300 RPM geared DC motors on BTS7960-class drivers, and 130 × 59 mm rubber/foam wheels.
- **Power:** A 3S 2200 mAh LiPo, with an LM2596 buck converter giving 5 V for the servos. It runs for more than 45 minutes at full throttle.
- **Protection:** Humidity and water sensors with a buzzer and LED that warn about leaks.

### Key numbers from the paper
| Parameter | Value |
|---|---|
| Total mass | 3.8 kg |
| Theoretical top speed (no load) | ~2.04 m/s (7.3 km/h) |
| Safe drop height | up to 38.5 cm |
| Battery runtime | more than 45 min at full throttle |
| Bill of materials | about US $179 (Table 2) |

### Electronics

| Custom PCB versions | PCB layout | Assembled board |
|---|---|---|
| <img src="images/pcb-versions.jpg" width="260"> | <img src="images/pcb-layout.jpg" width="260"> | <img src="images/pcb-assembled.png" width="260"> |

<details>
<summary>ATmega328P pinout reference (credit: <a href="https://github.com/MCUdude/MiniCore">MCUdude/MiniCore</a>)</summary>
<img src="images/atmega328p-pinout.jpg" width="600">
</details>

---

## Control and firmware

The rover runs on two ATmega328P microcontrollers on the custom main board, linked over I2C (A4/A5). The serial pins (D0/D1) are exposed as a header so the controller link can be swapped between a Bluetooth module and an RC receiver.

### Pin map
| MCU | Arduino pin | Chip pin | Function |
|---|---|---|---|
| 1 | D9 | 15 | Claw pull servo |
| 1 | D10 | 16 | Claw grip servo |
| 1 | D6 | 12 | Front left motor LPWM |
| 1 | D11 | 17 | Front left motor RPWM |
| 1 | D5 | 11 | Front right motor LPWM |
| 1 | D3 | 5 | Front right motor RPWM |
| 2 | D6 | 12 | Second-pair left motor LPWM |
| 2 | D11 | 17 | Second-pair left motor RPWM |
| 2 | D5 | 11 | Second-pair right motor LPWM |
| 2 | D3 | 5 | Second-pair right motor RPWM |
| 1 | D13 | 19 | Status LED |

Each motor driver takes two PWM inputs (LPWM for one direction, RPWM for the other), so a signed speed from -255 to 255 becomes PWM on one pin and zero on the other.

### Two ways to drive it
- **RC transmitter:** FlySky FS-i6 transmitter with an FS-iA6B receiver in i-Bus mode, read with the [IBusBM](https://github.com/bmellink/IBusBM) library. i-Bus sends all channels over one serial wire, which kept the wiring to the board simple.
- **Phone over Bluetooth:** an HC-05 module on the same serial pins, with a RemoteXY phone layout: a joystick for driving, plus sliders for top speed, claw grip, claw pull and rotation. This was the first control method we tested.

### How the stick becomes motor speeds
1. The steering and throttle channels (1000–2000 µs) are shifted and scaled to x and y in -1.0 to 1.0.
2. The square stick range is mapped onto a circle so that full diagonal doesn't give more than full speed.
3. (x, y) is converted to polar form (r, φ).
4. Left and right speeds are r × sin(φ + 45°) and r × sin(φ − 45°), scaled to ±255 and clipped. Pushing straight forward drives both sides equally, and pushing sideways spins the rover in place.
5. Two auxiliary channels are mapped to 0–180° for the claw pull and grip servos.

### Safety behaviour
- **Receiver lost:** if no new i-Bus frame arrives after 10 retries, all motors and servos are set to zero.
- **Failsafe:** the transmitter is set to send 1000 on a switch channel when it loses its link, and the rover stops when it sees that value.
- **Arm switch:** the motors only run while the arm switch on the transmitter is on.
- **Status LED:** blinks every 2 s when running, every 1 s when the switch is off, every 0.5 s in failsafe, and very fast when the receiver is disconnected.

Reading i-Bus with a background timer made the servos twitch. Polling it from the main loop instead fixed that.

### Test drives
- [Test drive with the Bluetooth controller](https://youtu.be/wD_oGHp1pxw)
- [Test drive with the FlySky controller](https://youtu.be/XKvlyCKd_WU)

The control firmware was written and tuned in June 2022, and the main board layout is dated 14 June 2022.

### Firmware and board files
| File | What it is |
|---|---|
| [firmware/mud_rover/mud_rover.ino](firmware/mud_rover/mud_rover.ino) | Main controller for the FlySky i-Bus receiver: stick mixing, claw servos, failsafe and status LED |
| [firmware/examples/example_hc05/example_hc05.ino](firmware/examples/example_hc05/example_hc05.ino) | Bluetooth phone control with a RemoteXY layout. The RemoteXY access password is replaced with a placeholder |
| [firmware/examples/ibus_read/ibus_read.ino](firmware/examples/ibus_read/ibus_read.ino) | Test sketch that prints the i-Bus channel values over serial |
| [hardware/main-board-pcb.pdf](hardware/main-board-pcb.pdf) | Main board PCB layout (PDF) |
| [hardware/MC_Pinout.jpg](hardware/MC_Pinout.jpg) | ATmega328P pinout reference (credit: MCUdude/MiniCore) |

The firmware uses the IBusBM, Servo and RemoteXY Arduino libraries.

### Building and uploading
- Board: Arduino Uno / ATmega328P in the Arduino IDE, or `pio run` with PlatformIO.
- Libraries: IBusBM 1.1.4 and Servo for `firmware/mud_rover/mud_rover.ino`; RemoteXY and Servo for the Bluetooth example.
- `firmware/mud_rover/mud_rover.ino` is the main controller (MCU 1) for the FlySky i-Bus receiver. Upload `firmware/examples/example_hc05/example_hc05.ino` instead if you want phone control over Bluetooth.
- The firmware for the second microcontroller (MCU 2, second motor pair) is not included in this repository.

With PlatformIO:

```bash
pio run
```

---

## Key findings
- A lower centre of mass greatly improves stability and traction on slopes.
- A higher damping factor reduces vibration and protects the rover from damage when it falls.
- The counter-linked suspension clears larger obstacles and survives drops from raised stages.
- Horizontal motor placement gives direct wheel coupling but less ground clearance. Vertical motors with bevel gears would trade speed for clearance.
- These findings led to a fourth version tuned for weight distribution, centre of mass and traction on steep slopes.

---

## Presentation
- [Conference presentation (PDF, 17 pages)](docs/mud-rover-presentation.pdf): the team slide with photos was removed.

## Version 3 photos
| | | | |
|---|---|---|---|
| <img src="images/v3/rover-v3-2.jpg" width="200"> | <img src="images/v3/rover-v3-3.jpg" width="200"> | <img src="images/v3/rover-v3-4.jpg" width="200"> | <img src="images/v3/rover-v3-5.jpg" width="200"> |
| <img src="images/v3/rover-v3-6.jpg" width="200"> | <img src="images/v3/rover-v3-7.jpg" width="200"> | <img src="images/v3/rover-v3-8.jpg" width="200"> | <img src="images/v3/rover-v3-9.jpg" width="200"> |

![Jump test, version 2](images/jump-test-v2.jpg)

## Collages
| All versions and parts | Rover builds |
|---|---|
| <img src="images/collage-all.jpg" width="400"> | <img src="images/collage-rover.jpg" width="400"> |

| Slope tests | Frame builds | PCB builds |
|---|---|---|
| <img src="images/collage-slope.jpg" width="260"> | <img src="images/collage-frame.jpg" width="260"> | <img src="images/collage-pcb.jpg" width="260"> |

![PCB before assembly](images/pcb-raw.png)

## Test photos
| <img src="images/test-photos/test-photo-01.jpg" width="200"> | <img src="images/test-photos/test-photo-02.jpg" width="200"> | <img src="images/test-photos/test-photo-03.jpg" width="200"> | <img src="images/test-photos/test-photo-04.jpg" width="200"> |
| <img src="images/test-photos/test-photo-05.jpg" width="200"> | <img src="images/test-photos/test-photo-06.jpg" width="200"> | <img src="images/test-photos/test-photo-07.jpg" width="200"> | <img src="images/test-photos/test-photo-08.jpg" width="200"> |
| <img src="images/test-photos/test-photo-09.jpg" width="200"> | <img src="images/test-photos/test-photo-10.jpg" width="200"> | <img src="images/test-photos/test-photo-11.jpg" width="200"> | <img src="images/test-photos/test-photo-12.jpg" width="200"> |
| <img src="images/test-photos/test-photo-13.jpg" width="200"> | <img src="images/test-photos/test-photo-14.jpg" width="200"> | <img src="images/test-photos/test-photo-15.jpg" width="200"> | <img src="images/test-photos/test-photo-16.jpg" width="200"> |

## Build and competition photos
| <img src="images/build-photos/build-photo-01.jpg" width="200"> | <img src="images/build-photos/build-photo-02.jpg" width="200"> | <img src="images/build-photos/build-photo-03.jpg" width="200"> | <img src="images/build-photos/build-photo-04.jpg" width="200"> |
| <img src="images/build-photos/build-photo-05.jpg" width="200"> | <img src="images/build-photos/build-photo-06.jpg" width="200"> | <img src="images/build-photos/build-photo-07.jpg" width="200"> | <img src="images/build-photos/build-photo-08.jpg" width="200"> |
| <img src="images/build-photos/build-photo-09.jpg" width="200"> | <img src="images/build-photos/build-photo-10.jpg" width="200"> | <img src="images/build-photos/build-photo-11.jpg" width="200"> |

---

## Team SPARK, RUET
<p align="center"><img src="images/team-spark-robots.jpg" width="640" alt="Team SPARK robots"></p>

- **Mir Oliul Pasha Taj**, team lead ([@Oliul-Taj](https://github.com/Oliul-Taj))
- **Md. Rajibul Hassen**,
- **Nazmul Islam Nahin**

Department of Electronics & Telecommunication Engineering, Rajshahi University of Engineering & Technology (RUET), Bangladesh.

## License
The photos, diagrams and text in this repository are © Mir Oliul Pasha Taj and Team SPARK. The paper is shared as the author's accepted manuscript; the version of record is published by Springer Nature. Please cite the paper if you use this work.

## Repository structure
```text
├── docs/
│   └── mud-rover-presentation.pdf
├── firmware/
│   ├── mud_rover/mud_rover.ino
│   └── examples/
│       ├── example_hc05/example_hc05.ino
│       └── ibus_read/ibus_read.ino
├── hardware/
│   ├── MC_Pinout.jpg
│   └── main-board-pcb.pdf
├── images/
│   ├── build-photos/            # 11 build photos
│   ├── test-photos/             # 16 field test photos
│   ├── v3/                      # 8 v3 rover photos
│   └── ...                      # Collages, PCB views, architecture diagrams, terrain-run.gif
├── paper/
│   └── Taj_Hassen_BIM2023_Low-Fidelity_Rover_AAM.pdf
└── README.md
```
