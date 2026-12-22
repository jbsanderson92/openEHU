# openEHU — 2003–2011 Saab 9-3 (9440) Entertainment Head Unit, UHP, SDAR & OnStar Specification

<p>
  <a href="https://www.paypal.com/donate/?business=KK8LANY5RT7ZC&no_recurring=0&item_name=to+support+more+3AM+projects&currency_code=USD"><img src="https://img.shields.io/badge/Donate-PayPal-00457C?style=for-the-badge&logo=paypal&logoColor=white" alt="Donate via PayPal" /></a>
  <a href="#table-of-contents"><img src="https://img.shields.io/badge/Docs-Table_of_Contents-1f6feb?style=for-the-badge" alt="Table of Contents" /></a>
  <a href="include/open_ehu.h"><img src="https://img.shields.io/badge/C99_Header-open__ehu.h-238636?style=for-the-badge" alt="C99 Reference Header" /></a>
  <a href="images/ng93_bus_architecture.jpg"><img src="https://img.shields.io/badge/Bus_Diagram-Click_to_Zoom-8957e5?style=for-the-badge" alt="Zoomable Bus Architecture Diagram" /></a>
  <a href="https://github.com/jbsanderson92/openLAN93ng"><img src="https://img.shields.io/badge/Suite-27_Open_Specs-30363d?style=for-the-badge" alt="openLAN93ng 27-Repo Suite" /></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/License-MIT-d29922?style=for-the-badge" alt="MIT License" /></a>
</p>

> ### A Quick Note From My Workbench
>
> Hey everyone — if you've ever chased a weird electrical gremlin on a 2003–2011 Saab 9-3, stared at a dead module wishing these networks weren't locked inside a black box, or wanted to build your own hardware for this platform, you already know why I started mapping all of this out. Every bitfield, memory table, pinout, and C99 header across these 27 `open*` repositories came out of hundreds of late nights and 3 AM sessions in the garage and at the bench—probing harnesses, logging CAN frames one switch press at a time, and buying spare modules from salvage yards so the Saab community never loses these cars to undocumented electronics.
>
> Everything here is 100% free and open-source—no paywalls, no gatekeeping, just the real numbers. If these specs saved your weekend, helped you rescue a car, or gave your own build a head start, please consider tossing a few bucks into the tip jar below. It goes straight toward coffee, spare bench modules, test leads, and keeping more 3 AM Saab projects coming. Seriously—thank you for reading, tinkering, and helping keep these cars on the road.
>
> [![Donate via PayPal](https://img.shields.io/badge/Donate-PayPal-00457C?style=for-the-badge&logo=paypal&logoColor=white)](https://www.paypal.com/donate/?business=KK8LANY5RT7ZC&no_recurring=0&item_name=to+support+more+3AM+projects&currency_code=USD)

---

Open-source, clean-room technical specification for the **Entertainment Head Unit (`EHU`, I-Bus `0x258`)** and its companion infotainment/telematics nodes—**Universal Handsfree Phone (`UHP` Bluetooth, `0x259`)**, **Satellite Digital Audio Receiver (`SDAR` XM/Sirius, `0x253`)**, and **OnStar / Telematics (`VCU`, `0x24D` / `0x25D`)**—across the **2003–2011 Saab 9-3 (`9440`)** platform. Documents all `27` `$1A` DIDs, `6` `$AE` audio/display/speaker CPIDs, and `20` `$3B` `THALIS` configurations for `EHU` (`0x258`), complete `$1A`/`$3B` tables for `UHP`, `SDAR`, and `OnStar`, plus clean-room **MY03–06 MOST optical O-Bus (`0x251..0x258` virtualized via `ICM`) vs. MY07–11 native GMLAN I-Bus** coexistence rules.

> [!CAUTION]
> **Audio Chime & Emergency Telematics Note:** This specification is provided "as is" without warranty of any kind; use at your own risk. On both MOST (`MY03–06`) and GMLAN (`MY07–11`) architectures, the head unit / amplifier synthesizes safety-critical vehicle acoustic chimes (turn-signal tick-tock, seatbelt, key-in-ignition, `SPA` park distance `0x183`, and Check Control gong). Ensure audio chime routing remains functional before driving.

---

## Vehicle Network Architecture Diagram (Click to Blow Up / Zoom)

<p align="center">
  <a href="images/ng93_bus_architecture.jpg">
    <img src="images/ng93_bus_architecture.jpg" alt="Saab 9-3 (9440) Complete P-Bus, I-Bus, and O-Bus Vehicle Network Architecture Diagram" width="100%" />
  </a>
  <br />
  <sub><b>Saab 9-3 (9440) Master Vehicle Bus Architecture (<code>P-BUS</code> · <code>I-BUS</code> · <code>O-BUS</code>)</b> — <a href="images/ng93_bus_architecture.jpg"><b>Click the diagram (or click here) to open the full-resolution zoomable view</b></a></sub>
</p>

---

## Table of Contents

- [Vehicle Network Architecture Diagram (Click to Blow Up / Zoom)](#vehicle-network-architecture-diagram-click-to-blow-up--zoom)
- [1. Infotainment Era Comparison & Virtual O-Bus Coexistence (`MY03–06` vs. `MY07–11`)](#1-infotainment-era-comparison--virtual-o-bus-coexistence-my0306-vs-my0711)
- [2. Entertainment Head Unit (`EHU` — I-Bus `0x258` → `0x658`)](#2-entertainment-head-unit-ehu--i-bus-0x258--0x658)
  - [2.1 `EHU` Verified `$1A` Live-Data & Identification DIDs (`27` Entries)](#21-ehu-verified-1a-live-data--identification-dids-27-entries)
  - [2.2 `EHU` Verified `$AE` (`DeviceControl`) Audio, Chime & Display CPIDs (`6` Entries)](#22-ehu-verified-ae-devicecontrol-audio-chime--display-cpids-6-entries)
  - [2.3 `EHU` Verified `$3B` (`THALIS`) Audio, EQ & Market Configurations (`20` Entries)](#23-ehu-verified-3b-thalis-audio-eq--market-configurations-20-entries)
- [3. Universal Handsfree Phone (`UHP` Bluetooth — I-Bus `0x259` → `0x659`)](#3-universal-handsfree-phone-uhp-bluetooth--i-bus-0x259--0x659)
  - [3.1 `UHP` Verified `$1A` Live-Data & Identification DIDs (`15` Entries)](#31-uhp-verified-1a-live-data--identification-dids-15-entries)
- [4. Satellite Digital Audio Receiver (`SDAR` — I-Bus `0x253` → `0x653`)](#4-satellite-digital-audio-receiver-sdar--i-bus-0x253--0x653)
  - [4.1 `SDAR` Verified `$1A` Live-Data & Receiver ID DIDs (`15` Entries)](#41-sdar-verified-1a-live-data--receiver-id-dids-15-entries)
- [5. OnStar / Telematics (`VCU` — I-Bus `0x25D` & `0x24D`)](#5-onstar--telematics-vcu--i-bus-0x25d--0x24d)
  - [5.1 `OnStar` (`0x25D` & `0x24D`) Verified `$1A` Live-Data DIDs (`17` Entries)](#51-onstar-0x25d--0x24d-verified-1a-live-data-dids-17-entries)
  - [5.2 `OnStar` (`0x25D` & `0x24D`) Verified `$3B` (`THALIS`) Configurations (`2` Entries)](#52-onstar-0x25d--0x24d-verified-3b-thalis-configurations-2-entries)
- [6. Platform-Agnostic C99 Reference Implementation](#6-platform-agnostic-c99-reference-implementation)
- [7. Saab 9-3 (9440) Open-Source Ecosystem](#7-saab-9-3-9440-open-source-ecosystem)
- [8. Support, Legal Notice & Disclaimer](#8-support-legal-notice--disclaimer)

---

## 1. Infotainment Era Comparison & Virtual O-Bus Coexistence (`MY03–06` vs. `MY07–11`)

Saab fundamentally changed the `9440` audio/telematics backbone in **Model Year 2007** (interior dashboard update from optical `ICM1`/`2`/`3` to GM corporate GMLAN Double-DIN / Bose / Delphi-Grundig / Fujitsu-Ten head units):

| Subsystem / Node | MY2003–2006 (`MOST` Optical O-Bus Ring) | MY2007–2011 (Native `33.333 kbps` GMLAN I-Bus) |
| :--- | :--- | :--- |
| **Master Head Unit** | **`ICM1` / `ICM2` / `ICM3`** (`0x247` on P-Bus + I-Bus) + trunk/dash **`EHU` tuner** (`0x258` virtualized over MOST) | **GMLAN `EHU`** directly on **I-Bus `0x258` → `0x658` / `0x558`** (CD/MP3/Nav/Touchscreen + chime synthesizer) |
| **Bluetooth / Phone** | **`TEL1` / `ATM`** optical node (`0x256` virtualized via `ICM`) | **`UHP`** (Universal Handsfree Phone) directly on **I-Bus `0x259` → `0x659`** |
| **Satellite Radio (`XM`/`Sirius`)** | **`SDARS` / `DAB`** optical node (`0x253` virtualized via `ICM`) | **`SDAR`** receiver directly on **I-Bus `0x253` → `0x653`** |
| **Telematics / `OnStar`** | **`VCU` / `OnStar`** (`0x24D` or optical bridge) | **`OnStar` / `VCU`** directly on **I-Bus `0x25D` → `0x65D`** (or `0x24D` on non-`SRM` variants) |
| **Optical Ring Diagnostics (`0x251..0x258`)** | `ICM` (`0x247`) acts as the GMLAN-to-MOST Diagnostic Proxy (`AMP1=0x251`, `CDC=0x252`, `SDARS=0x253`, `DVD/NAV=0x254/0x255`, `TEL=0x256`, `AMP2=0x257`, `EHU=0x258`). When replacing `ICM2` on `MY03–06`, a **Virtual O-Bus Responder** answers `$1A` / `$A9` / `$3E` for configured optical slaves so Tech 2 reports zero "Missing O-Bus Node" faults (see [`openICM2`](https://github.com/jbsanderson92/openICM2)) | Native 11-bit SWCAN physical endpoints directly on pin 1 of the OBD-II DLC (`33.333 kbps`); no optical ring fitted (`0x257` is `ACM` Airbag on I-Bus) |

> [!NOTE]
> **Address Sharing Notes (`0x24D` & `0x257`):**
> - On GMLAN I-Bus, **`0x257`** is always `ACM` / `SDM` Airbag (see [`openACM`](https://github.com/jbsanderson92/openACM)); `MY03–06` optical `AMP2` only uses virtual sub-node/proxy addressing through `ICM`.
> - Diagnostic ID **`0x24D`** is used by `SRM` (Sunroof, see [`openSRM`](https://github.com/jbsanderson92/openSRM)) and by early `OnStar` (`gmlan_onstar_ibus_24d`), whereas primary `OnStar`/`VCU` telematics resides at **`0x25D`** (`gmlan_onstar_ibus_25d`).

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 2. Entertainment Head Unit (`EHU` — I-Bus `0x258` → `0x658`)

### 2.1 `EHU` Verified `$1A` Live-Data & Identification DIDs (`27` Entries)

| Service | DID / PID | Parameter Name | Byte.Bit | Width (b) | Sign | Scaling / Decode | Unit |
| :---: | :---: | :--- | :---: | :---: | :---: | :--- | :---: |
| `0x1A` | **`0x90`** | Vehicle Identification Number (VIN) | `0.0` | `136` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0x97`** | System Name / Engine Type | `0.0` | `128` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0xC1`** | Hardware Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xCB`** | End Model Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xC2`** | Software Module Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xCC`** | Base Model Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xDB`** | Calibration Alpha Code | `0.0` | `16` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0x99`** | Programming Date | `0.0` | `32` | `U` | `bcd_date` | — |
| `0x1A` | **`0x98`** | Repair Shop / Tester Serial | `0.0` | `80` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0x9A`** | Diagnostic Data / State | `0.0` | `16` | `U` | `hex` | — |
| `0x1A` | **`0xB0`** | ECU GMLAN Diagnostic Address | `0.0` | `8` | `U` | `hex` | — |
| `0x1A` | **`0x7B`** | EHU Sound System Setting ($7B) | `5.0` | `8` | `U` | `enum` | — |
| `0x1A` | **`0x7B`** | EHU Sound System Setting ($7B) | `6.0` | `8` | `U` | `enum` | — |
| `0x1A` | **`0x14`** | EHU No of loudspeakers ($14) | `2.1` | `2` | `U` | `enum` | — |
| `0x1A` | **`0x02`** | EHU Radio ($02) | `0.0` | `3` | `U` | `enum` | — |
| `0x1A` | **`0x08`** | EHU Radio ($08) | `2.3` | `3` | `U` | `enum` | — |
| `0x1A` | **`0x14`** | EHU Radio ($14) | `0.1` | `1` | `U` | `enum` | — |
| `0x1A` | **`0x14`** | EHU Radio ($14) | `1.7` | `1` | `U` | `enum` | — |
| `0x1A` | **`0x14`** | EHU No of loudspeakers ($14) | `0.6` | `1` | `U` | `enum` | — |
| `0x1A` | **`0x14`** | EHU No of loudspeakers ($14) | `2.5` | `1` | `U` | `enum` | — |
| `0x1A` | **`0x14`** | EHU No of loudspeakers ($14) | `2.6` | `1` | `U` | `enum` | — |
| `0x1A` | **`0x14`** | EHU No of loudspeakers ($14) | `2.0` | `1` | `U` | `enum` | — |
| `0x1A` | **`0x14`** | EHU Telephone ($14) | `2.4` | `1` | `U` | `enum` | — |
| `0x1A` | **`0x92`** | ECU Supplier Code ($92) | `0.0` | `72` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0xB2`** | ECU Manufacturing Data ($B2) | `0.0` | `40` | `U` | `hex` | — |
| `0x1A` | **`0xD1`** | ECU Software Version ($D1) | `0.0` | `16` | `U` | `hex` | — |
| `0x1A` | **`0xDC`** | Base Calibration Alpha Code ($DC) | `0.0` | `16` | `U` | ASCII / Hex string | — |

### 2.2 `EHU` Verified `$AE` (`DeviceControl`) Audio, Chime & Display CPIDs (`6` Entries)

| CPID | Actuator / Control Function | `param_len` | Activate Bytes | Release Bytes | Session | `$27` Gate | `0x3E` Keep-Alive |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| **`0x01`** | EHU System Warning Chime Tone Test | `1` | `0x01` | `0x00` | `0x10:0x02` | No | `2000 ms` |
| **`0x20`** | EHU Speaker Test Tone - Left Front | `1` | `0x01` | `0x00` | `0x10:0x02` | No | `2000 ms` |
| **`0x20`** | EHU Speaker Test Tone - Right Front | `1` | `0x02` | `0x00` | `0x10:0x02` | No | `2000 ms` |
| **`0x20`** | EHU Speaker Test Tone - Left Rear | `1` | `0x03` | `0x00` | `0x10:0x02` | No | `2000 ms` |
| **`0x20`** | EHU Speaker Test Tone - Right Rear | `1` | `0x04` | `0x00` | `0x10:0x02` | No | `2000 ms` |
| **`0x20`** | EHU Speaker Test Tone - Center Dash | `1` | `0x09` | `0x00` | `0x10:0x02` | No | `2000 ms` |

### 2.3 `EHU` Verified `$3B` (`THALIS`) Audio, EQ & Market Configurations (`20` Entries)

| DID | Len (B) | Byte | Mask (`Shift`) | Configuration Parameter | Encoded Option Values | Session | `$27` Gate |
| :---: | :---: | :---: | :---: | :--- | :--- | :---: | :---: |
| **`0x7B`** | `7` | `5` | `0xFF` (`>>0`) | EHU Sound System Setting | `0x00` = VIN 81100001 ->, `0x02` = VIN -> 81100000 | `0x10:0x02` | No |
| **`0x7B`** | `7` | `6` | `0xFF` (`>>0`) | EHU Sound System Setting | `0x00` = VIN 81100001 ->, `0x02` = VIN -> 81100000 | `0x10:0x02` | No |
| **`0x14`** | `4` | `2` | `0x06` (`>>1`) | EHU No of loudspeakers | `0x00` = 11, `0x04` = 12, `0x06` = 10 | `0x10:0x02` | No |
| **`0x7B`** | `7` | `5` | `0xFF` (`>>0`) | EHU No of loudspeakers | `0x01` = 12, `0x06` = 10, `0x08` = 11 | `0x10:0x02` | No |
| **`0x7B`** | `7` | `6` | `0xFF` (`>>0`) | EHU No of loudspeakers | `0x01` = 12, `0x06` = 10, `0x08` = 11 | `0x10:0x02` | No |
| **`0x14`** | `4` | `2` | `0x06` (`>>1`) | EHU Body Style | `0x00` = Sedan, `0x06` = Wagon | `0x10:0x02` | No |
| **`0x02`** | `1` | `0` | `0x07` (`>>0`) | EHU Radio | `0x00` = US / Japan / EU, `0x01` = Asia Pacific | `0x10:0x02` | No |
| **`0x08`** | `4` | `2` | `0x38` (`>>3`) | EHU Radio | `0x00` = US / EU / Japan, `0x08` = Asia Pacific | `0x10:0x02` | No |
| **`0x14`** | `4` | `0` | `0x02` (`>>1`) | EHU Radio | `0x00` = US / EU, `0x02` = Asia Pacific / Japan | `0x10:0x02` | No |
| **`0x14`** | `4` | `1` | `0x80` (`>>7`) | EHU Radio | `0x00` = EU / US, `0x80` = Japan / Asia Pacific | `0x10:0x02` | No |
| **`0x14`** | `4` | `0` | `0x02` (`>>1`) | EHU Market | `0x00` = US / EU, `0x02` = CA / GB | `0x10:0x02` | No |
| **`0x14`** | `4` | `0` | `0x40` (`>>6`) | EHU No of loudspeakers | `0x00` = 4 / 7, `0x40` = 9 / 8 | `0x10:0x02` | No |
| **`0x14`** | `4` | `2` | `0x20` (`>>5`) | EHU No of loudspeakers | `0x00` = 4 / 9, `0x20` = 7 | `0x10:0x02` | No |
| **`0x14`** | `4` | `2` | `0x40` (`>>6`) | EHU No of loudspeakers | `0x00` = 4, `0x40` = 7 | `0x10:0x02` | No |
| **`0x14`** | `4` | `2` | `0x01` (`>>0`) | EHU No of loudspeakers | `0x00` = 4 / 7, `0x01` = 8 | `0x10:0x02` | No |
| **`0x14`** | `4` | `2` | `0x10` (`>>4`) | EHU Telephone | `0x00` = Prepared without Microphone / OnStar, `0x10` = Prepared with Microphone | `0x10:0x02` | No |
| **`0x7B`** | `7` | `5` | `0xFF` (`>>0`) | EHU Telephone | `0x01` = OnStar, `0x02` = Prepared with Microphone, `0x03` = Prepared without Microphone | `0x10:0x02` | No |
| **`0x7B`** | `7` | `6` | `0xFF` (`>>0`) | EHU Telephone | `0x01` = OnStar, `0x02` = Prepared with Microphone, `0x03` = Prepared without Microphone | `0x10:0x02` | No |
| **`0x7B`** | `7` | `5` | `0xFF` (`>>0`) | EHU Model Year | `0x00` = 2006 / 2009, `0x01` = 2007 / 2010, `0x02` = 2008 | `0x10:0x02` | No |
| **`0x7B`** | `7` | `6` | `0xFF` (`>>0`) | EHU Model Year | `0x00` = 2006 / 2009, `0x01` = 2007 / 2010, `0x02` = 2008 | `0x10:0x02` | No |

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 3. Universal Handsfree Phone (`UHP` Bluetooth — I-Bus `0x259` → `0x659`)

### 3.1 `UHP` Verified `$1A` Live-Data & Identification DIDs (`15` Entries)

| Service | DID / PID | Parameter Name | Byte.Bit | Width (b) | Sign | Scaling / Decode | Unit |
| :---: | :---: | :--- | :---: | :---: | :---: | :--- | :---: |
| `0x1A` | **`0x90`** | Vehicle Identification Number (VIN) | `0.0` | `136` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0x97`** | System Name / Engine Type | `0.0` | `128` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0xC1`** | Hardware Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xCB`** | End Model Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xC2`** | Software Module Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xCC`** | Base Model Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xDB`** | Calibration Alpha Code | `0.0` | `16` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0x99`** | Programming Date | `0.0` | `32` | `U` | `bcd_date` | — |
| `0x1A` | **`0x98`** | Repair Shop / Tester Serial | `0.0` | `80` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0x9A`** | Diagnostic Data / State | `0.0` | `16` | `U` | `hex` | — |
| `0x1A` | **`0xB0`** | ECU GMLAN Diagnostic Address | `0.0` | `8` | `U` | `hex` | — |
| `0x1A` | **`0x92`** | ECU Supplier Code ($92) | `0.0` | `72` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0xB2`** | ECU Manufacturing Data ($B2) | `0.0` | `40` | `U` | `hex` | — |
| `0x1A` | **`0xD1`** | ECU Software Version ($D1) | `0.0` | `16` | `U` | `hex` | — |
| `0x1A` | **`0xDC`** | Base Calibration Alpha Code ($DC) | `0.0` | `16` | `U` | ASCII / Hex string | — |

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 4. Satellite Digital Audio Receiver (`SDAR` — I-Bus `0x253` → `0x653`)

### 4.1 `SDAR` Verified `$1A` Live-Data & Receiver ID DIDs (`15` Entries)

| Service | DID / PID | Parameter Name | Byte.Bit | Width (b) | Sign | Scaling / Decode | Unit |
| :---: | :---: | :--- | :---: | :---: | :---: | :--- | :---: |
| `0x1A` | **`0x90`** | Vehicle Identification Number (VIN) | `0.0` | `136` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0x97`** | System Name / Engine Type | `0.0` | `128` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0xC1`** | Hardware Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xCB`** | End Model Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xC2`** | Software Module Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xCC`** | Base Model Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xDB`** | Calibration Alpha Code | `0.0` | `16` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0x99`** | Programming Date | `0.0` | `32` | `U` | `bcd_date` | — |
| `0x1A` | **`0x98`** | Repair Shop / Tester Serial | `0.0` | `80` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0x9A`** | Diagnostic Data / State | `0.0` | `16` | `U` | `hex` | — |
| `0x1A` | **`0xB0`** | ECU GMLAN Diagnostic Address | `0.0` | `8` | `U` | `hex` | — |
| `0x1A` | **`0x92`** | ECU Supplier Code ($92) | `0.0` | `72` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0xB2`** | ECU Manufacturing Data ($B2) | `0.0` | `40` | `U` | `hex` | — |
| `0x1A` | **`0xD1`** | ECU Software Version ($D1) | `0.0` | `16` | `U` | `hex` | — |
| `0x1A` | **`0xDC`** | Base Calibration Alpha Code ($DC) | `0.0` | `16` | `U` | ASCII / Hex string | — |

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 5. OnStar / Telematics (`VCU` — I-Bus `0x25D` & `0x24D`)

### 5.1 `OnStar` (`0x25D` & `0x24D`) Verified `$1A` Live-Data DIDs (`17` Entries)

*(Both `0x25D` → `0x65D` and `0x24D` → `0x64D` expose the identical 17-DID & 2-`$3B` schema below:)*

| Service | DID / PID | Parameter Name | Byte.Bit | Width (b) | Sign | Scaling / Decode | Unit |
| :---: | :---: | :--- | :---: | :---: | :---: | :--- | :---: |
| `0x1A` | **`0x90`** | Vehicle Identification Number (VIN) | `0.0` | `136` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0x97`** | System Name / Engine Type | `0.0` | `128` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0xC1`** | Hardware Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xCB`** | End Model Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xC2`** | Software Module Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xCC`** | Base Model Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xDB`** | Calibration Alpha Code | `0.0` | `16` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0x99`** | Programming Date | `0.0` | `32` | `U` | `bcd_date` | — |
| `0x1A` | **`0x98`** | Repair Shop / Tester Serial | `0.0` | `80` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0x9A`** | Diagnostic Data / State | `0.0` | `16` | `U` | `hex` | — |
| `0x1A` | **`0xB0`** | ECU GMLAN Diagnostic Address | `0.0` | `8` | `U` | `hex` | — |
| `0x1A` | **`0x5C`** | ONSTAR Body Style ($5C) | `4.0` | `8` | `U` | `enum` | — |
| `0x1A` | **`0x5C`** | ONSTAR Body Style ($5C) | `1.0` | `8` | `U` | `enum` | — |
| `0x1A` | **`0x92`** | ECU Supplier Code ($92) | `0.0` | `72` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0xB2`** | ECU Manufacturing Data ($B2) | `0.0` | `40` | `U` | `hex` | — |
| `0x1A` | **`0xD1`** | ECU Software Version ($D1) | `0.0` | `16` | `U` | `hex` | — |
| `0x1A` | **`0xDC`** | Base Calibration Alpha Code ($DC) | `0.0` | `16` | `U` | ASCII / Hex string | — |

### 5.2 `OnStar` (`0x25D` & `0x24D`) Verified `$3B` (`THALIS`) Configurations (`2` Entries)

| DID | Len (B) | Byte | Mask (`Shift`) | Configuration Parameter | Encoded Option Values | Session | `$27` Gate |
| :---: | :---: | :---: | :---: | :--- | :--- | :---: | :---: |
| **`0x5C`** | `6` | `4` | `0xFF` (`>>0`) | ONSTAR Body Style | `0x00` = Sedan, `0x01` = Wagon | `0x10:0x02` | No |
| **`0x5C`** | `6` | `1` | `0xFF` (`>>0`) | ONSTAR Body Style | `0x00` = Sedan, `0x01` = Wagon | `0x10:0x02` | No |

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 6. Platform-Agnostic C99 Reference Implementation

See [`include/open_ehu.h`](include/open_ehu.h) for the standalone C99 header.

```c
#include <stdint.h>
#include <string.h>

#define EHU_IBUS_DIAG_RX_ID     0x258u
#define EHU_IBUS_DIAG_TX_ID     0x658u
#define UHP_IBUS_DIAG_RX_ID     0x259u
#define UHP_IBUS_DIAG_TX_ID     0x659u
#define SDAR_IBUS_DIAG_RX_ID    0x253u
#define SDAR_IBUS_DIAG_TX_ID    0x653u
#define ONSTAR_IBUS_DIAG_RX_ID  0x25Du
#define ONSTAR_IBUS_DIAG_TX_ID  0x65Du

static inline void ehu_build_ae_cmd(uint8_t can_sf[8], uint8_t cpid, uint8_t param) {
    memset(can_sf, 0, 8u);
    can_sf[0] = 0x03u;
    can_sf[1] = 0xAEu;
    can_sf[2] = cpid;
    can_sf[3] = param;
}
```

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 7. Saab 9-3 (9440) Open-Source Ecosystem

This specification is part of the **openLAN93ng** clean-room vehicle network documentation suite (27 public repositories):

| Repository | Target Module / Specification | Bus(es) | Focus |
| :--- | :--- | :---: | :--- |
| **[`openLAN93ng`](https://github.com/jbsanderson92/openLAN93ng)** | Master Vehicle Network & Diagnostic Guide | P + I + O + HPD | Topology, Tech 2 / CANdi architecture, GMLAN timing, `$27` flow & full CAN signal matrix |
| **[`openICM2`](https://github.com/jbsanderson92/openICM2)** | Infotainment Control Module 2 (`12782531 AA`) | P + I + O + HPD | Dual-bus gateway, `0x310` customization, `0x535` fuel & Virtual O-Bus coexistence |
| **[`openSID`](https://github.com/jbsanderson92/openSID)** | Saab Information Display (`SID` / `SID-HPD`) | I-Bus + HPD | Pre-MOST `0x241` I-Bus SID & `115.2 kbps` differential UART `SID-HPD` display protocol |
| **[`openCIM`](https://github.com/jbsanderson92/openCIM)** | Column Integration Module (`12842079 AA`) | P + I | P/I gateway, `M16C` 3-bank CRC, `93LC66A` NVM architecture, SAS `0x130` & stalks |
| **[`openECU`](https://github.com/jbsanderson92/openECU)** | Trionic 8 Engine Control Module (`55569581`) | P-Bus | Dual-`MC68332` T8 telemetry, `0x301` boost, `$23` SRAM / Mode `$01` polling & `$AE` CPIDs |
| **[`openTCM`](https://github.com/jbsanderson92/openTCM)** | Aisin `AW55-50SN` / `AF40` TCM (`55560822 AA`) | P-Bus | `SH7055` 512 KB map, `0x070000` shift/TCC calibration spec, `0x020B60` checksum & Module-03 flash |
| **[`openTCS`](https://github.com/jbsanderson92/openTCS)** | ABS / TCS / ESP Stability Module (`0x243`) | P-Bus | `0x280` wheel speeds, `0x380`/`0x091` brake/ESP telemetry & `0x210`/`0x310` ESP-OFF handshake |
| **[`openEHPS`](https://github.com/jbsanderson92/openEHPS)** | Electro-Hydraulic Power Steering (`0x244`) | P-Bus | Vehicle-speed & steering-angle pump current/RPM regulation & 15 `$1A` DIDs |
| **[`openAHL`](https://github.com/jbsanderson92/openAHL)** | Automatic Headlamp Leveling / AFL (`0x249`) | P-Bus | Bi-Xenon axle height & steering swivel telemetry, `CPID 0x01` (`0x0102` release) & `$3B` coding |
| **[`openRDCM`](https://github.com/jbsanderson92/openRDCM)** | Haldex XWD Rear Diff & `SCM` (`0x24F` / `0x7E3`) | P-Bus | XWD clutch / eLSD hydraulic pressure telemetry, 17+17 `$1A` DIDs & `$3B` coding |
| **[`openBCM`](https://github.com/jbsanderson92/openBCM)** | Body Control Module (`12779988 AA`) | I + P | Exterior lamps `0x300`, blink master `0x211`, RTC `0x520`, active-low `0xFF` `$AE` release & 20 `$3B` |
| **[`openMIU`](https://github.com/jbsanderson92/openMIU)** | Main Instrument Unit (`12763132 AA`) | I-Bus | Cluster gauges, odometer `0x450`, `0x535` `2.6 mL/tick` fuel integration, 8 `$AE` & 67 `$3B` |
| **[`openUEC`](https://github.com/jbsanderson92/openEUC)** | Underhood Electrical Center (`12783250 BE`) | I-Bus | Front lamps `0x370`, 4-stage `78K0` output pipeline, 20 `$AE` (`$AE F0` reset) & 13 `$3B` |
| **[`openREC`](https://github.com/jbsanderson92/openREC)** | Rear Electrical Center (`12772126 AE`) | I-Bus | Rear lamps/brake `0x380`, `PROFET` PWM banks, 22 `$AE` (`$AE F0` reset) & 4 `$3B` |
| **[`openACC`](https://github.com/jbsanderson92/openACC)** | Automatic Climate Control (`12758248 CA`) | I-Bus | `0x310` `DLC=7` getters, auto heated-seat engine (`0x070` SRS), `0x400`/`0x545` & 63-entry `$AE` table |
| **[`openDDM`](https://github.com/jbsanderson92/openDDM)** | Driver Door Module (`12772005 BA`) | I-Bus | Master window/mirror/lock arbitration `0x320`, 30 `$1A` DIDs, 15 `$AE` CPIDs & SPS map |
| **[`openPDM`](https://github.com/jbsanderson92/openPDM)** | Passenger Door Module (`12772004 BA`) | I-Bus | Passenger window/curb-mirror/lock status `0x330`, 30 `$1A` DIDs, 15 `$AE` CPIDs & SPS map |
| **[`openRDM`](https://github.com/jbsanderson92/openRDM)** | Rear Left & Right Door Modules (`0x24A` / `0x24B`) | I-Bus | `RLDM` (`0x340`) & `RRDM` (`0x350`) anti-pinch window/lock nodes, 31/30 DIDs & 6 `$AE` CPIDs |
| **[`openDSM`](https://github.com/jbsanderson92/openDSM)** | Driver & Passenger Seat Modules (`0x244` / `0x25A`) | I-Bus | Memory/power seat hall positioning, `AC3=0x20` 2-byte `$34` SPS quirk & 10 `$AE` motor CPIDs |
| **[`openSPA`](https://github.com/jbsanderson92/openSPA)** | Saab Parking Assistance (`12782474 AA`) | I-Bus | HCS12 `rd34_size=0`/`td36_sub=0x00` GBF stream, `0x500`/`0x183` distance/chime & `$AE` actuators |
| **[`openACM`](https://github.com/jbsanderson92/openACM)** | Airbag / Sensing & Diagnostic Module (`0x257`) | I-Bus | `0x070` SRS telltale & `b0[5]` passenger occupancy, 36 squib/sensor DIDs & 52 `$3B` `THALIS` configs |
| **[`openSRM`](https://github.com/jbsanderson92/openSRM)** | Sunroof Module (`12755983 EA`, `0x24D`) | I-Bus | `0x470` roof position/comfort-close broadcast, 28 `$1A` DIDs, 5 `$AE` CPIDs & HCS12 SPS map |
| **[`openSTC`](https://github.com/jbsanderson92/openSTC)** | Convertible Soft-Top Controller (`0x24E`) | I-Bus | Hydraulic pump/tonneau/bow latch state machine, 20 `$1A` DIDs, 2 `$AE` CPIDs & 7 `$3B` configs |
| **[`openTPMM`](https://github.com/jbsanderson92/openTPMM)** | Tire Pressure Monitoring Module (`0x25F`) | I-Bus | `0x530` 4-corner RF sensor ID/pressure/temp/battery telemetry, 24 `$1A` DIDs & 9 `$3B` placard configs |
| **[`openSLM`](https://github.com/jbsanderson92/openSLM)** | Shift Lock / Selector Lever Module (`0x25C`) | I-Bus | `0x230` PRNDM & Sentronic `M`/`+`/`-` gate broadcast, key/shift-lock solenoids & 2 `$AE` CPIDs |
| **[`openEHU`](https://github.com/jbsanderson92/openEHU)** | Entertainment Head Unit & Telematics (`0x258`+) | I-Bus + O-Bus | *(This repository)* MY07+ `EHU` (`0x258`), `UHP` (`0x259`), `SDAR` (`0x253`), `OnStar` (`0x24D`/`0x25D`) & MOST coexistence |
| **[`openAHM`](https://github.com/jbsanderson92/openAHM)** | Additional / Parking Heater Module (`0x25E`) | I-Bus | Fuel-fired combustion fan/glow-pin/metering-pump/coolant-pump telemetry, ACC wake & 15 `$1A` DIDs |

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 8. Support, Legal Notice & Disclaimer

If you find this specification useful and want to fuel more 3AM clean-room builds, consider donating via PayPal:

[![Donate via PayPal](https://img.shields.io/badge/Donate-PayPal-00457C?style=for-the-badge&logo=paypal&logoColor=white)](https://www.paypal.com/donate/?business=KK8LANY5RT7ZC&no_recurring=0&item_name=to+support+more+3AM+projects&currency_code=USD)

### Legal Notice & Trademark Disclaimer
- **License:** Released under the **[MIT License](LICENSE)** — free to use, study, modify, and redistribute with attribution.
- **Independent Clean-Room Interoperability Specification:** Created solely for vehicle diagnostics, repair, education, bench testing, and aftermarket hardware interoperability (consistent with lawful interoperability analysis principles such as 17 U.S.C. § 1201(f) and right-to-repair).
- **No OEM Assets Distributed:** No OEM firmware images, calibration archives, copyrighted code, or proprietary diagnostic software tools are hosted, distributed, or linked in this repository.
- **Security Exclusion:** Anti-theft, vehicle security, key-authentication, seed-to-key algorithms, and immobilizer access-control secrets are intentionally excluded from this documentation.
- **Trademarks:** `Saab`, `General Motors`, `GMLAN`, `Tech 2`, `TIS2000`, `GlobalTIS`, `Trionic`, `Aisin`, `Haldex`, `Valeo`, `Delphi`, `Bosch`, `Lear`, `Continental`, `Hella`, `Webasto`, `Eberspächer`, `Freescale`/`NXP`, `Renesas`, `NEC`, `Motorola`, and all referenced part numbers are trademarks or property of their respective owners and are used nominatively solely for compatibility identification. This project is independent and not affiliated with or endorsed by any manufacturer.
- **Warranty & Safety Disclaimer:** Provided strictly **"AS IS"** without warranty of any kind, express or implied. Users are solely responsible for verifying vehicle wiring, bus termination, fusing, safety interlocks, emissions compliance, lighting/restraint/brake regulations, and off-road or bench validation before operation. Maintain functional turn-signal, warning, and park-assist acoustic chimes at all times.
