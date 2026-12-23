⚡ HandshakeCapture

🔷 ESP32 / ESP8266 | Passive Wi-Fi Monitoring | EAPOL Capture | PCAP Transport

<p align="center">
  <img src="https://img.shields.io/badge/PROJECT-HandshakeCapture-00B8D9?style=for-the-badge" />
  <img src="https://img.shields.io/badge/OWNER-R8rATUL-8BD8E5?style=for-the-badge" />
  <img src="https://img.shields.io/badge/PLATFORM-ESP32%20%7C%20ESP8266-00979D?style=for-the-badge" />
</p><p align="center">
  <img src="https://img.shields.io/badge/FRAMEWORK-PlatformIO-orange?style=flat-square" />
  <img src="https://img.shields.io/badge/LANGUAGE-C%2B%2B-blue?style=flat-square" />
  <img src="https://img.shields.io/badge/PROTOCOL-IEEE%20802.11-purple?style=flat-square" />
  <img src="https://img.shields.io/badge/STATUS-Development-success?style=flat-square" />
</p>---

📌 About The Project

HandshakeCapture is a self-contained embedded firmware project developed for ESP32 and ESP8266 platforms.

It provides a modular framework for passive IEEE 802.11 wireless monitoring, EAPOL frame identification, PCAP-formatted data handling, structured binary transport, and periodic device telemetry.

The firmware is designed with a platform-aware architecture, persistent configuration storage, state-machine-based operation, and multiple communication interfaces.

Project Goals:

- Passive 802.11 wireless monitoring.
- EAPOL frame identification.
- PCAP-compatible data formatting.
- Structured binary data transport.
- Real-time device telemetry.
- ESP32 and ESP8266 platform compatibility.
- Modular and maintainable firmware architecture.

---

🚀 Key Features

Feature| Description
📡 Wi-Fi Monitoring| Passive wireless frame monitoring
🔍 EAPOL Detection| EAPOL frame identification
📦 PCAP Support| Standard PCAP header and packet formatting
🔄 Channel Management| Configurable channel scanning
💾 EEPROM Storage| Persistent configuration management
📊 Telemetry| Periodic JSON and text status
🔌 USB Serial| Serial-based data transport
🌐 Wi-Fi SoftAP| Wireless transport interface
🔗 TCP Server| Network-based data communication
🟦 Bluetooth| Optional ESP32 Bluetooth support
🛡️ CRC32| Transport frame integrity verification
⚙️ State Machine| Structured firmware state management

---

🧩 System Architecture

The project follows a modular source-code structure.

HandshakeCapture/
│
├── include/
│   ├── capabilities.h
│   ├── config.h
│   ├── scanner.h
│   ├── injector.h
│   ├── protocol.h
│   ├── state_machine.h
│   ├── telemetry.h
│   └── transport.h
│
├── src/
│   ├── config_store.cpp
│   ├── scanner.cpp
│   ├── injector.cpp
│   ├── protocol.cpp
│   ├── state_machine.cpp
│   ├── telemetry.cpp
│   ├── transport.cpp
│   └── main.cpp
│
├── .github/
│   └── workflows/
│       └── build-bins.yml
│
├── platformio.ini
└── README.md

📂 Core Modules

1. capabilities.h

- ESP32 / ESP8266 platform detection.
- Feature availability guards.
- Conditional Bluetooth support.
- Platform-specific compilation.

2. config.h & config_store.cpp

- Runtime configuration.
- Default settings.
- EEPROM persistence.
- MAC address validation.

3. scanner.h & scanner.cpp

- Passive Wi-Fi monitoring.
- Channel management.
- Optional BSSID filtering.
- EAPOL identification.
- Frame statistics.

4. protocol.h & protocol.cpp

- Binary transport framing.
- Sequence management.
- CRC32 verification.
- PCAP global-header generation.
- PCAP packet-record formatting.

5. state_machine.h & state_machine.cpp

- Runtime state management.
- State transitions.
- Error handling.
- Capture workflow management.

6. telemetry.h & telemetry.cpp

- Periodic device status.
- JSON telemetry.
- Text-based status messages.
- Runtime monitoring.

7. transport.h & transport.cpp

- USB Serial communication.
- Wi-Fi SoftAP.
- TCP Server.
- Optional ESP32 Bluetooth transport.
- BLE write interface.

---

⚙️ Default Configuration

Default configuration is stored in "include/config.h".

Parameter| Default
Target SSID| "R8rAIHAN"
BSSID Lock| Disabled
Wi-Fi Password| "R8rAIHAN"
Bluetooth Name| "R8rAIHAN"
Bluetooth PIN| "R8rAIHAN"
SoftAP SSID| "R8rAIHAN"
SoftAP Password| "R8rAIHAN"
TCP Port| "5000"
Serial Baud| "115200"

Note: The default BSSID lock value is not a valid MAC address. MAC filtering therefore remains disabled.

Security: Replace demonstration credentials before deploying the firmware. Do not expose transport credentials publicly.

---

🔄 Firmware State Machine

The firmware uses a structured state machine to manage its runtime workflow.

        ┌─────────────┐
        │    IDLE     │
        └──────┬──────┘
               │
               ▼
        ┌─────────────┐
        │    SCAN     │
        └──────┬──────┘
               │
               ▼
        ┌─────────────┐
        │   CAPTURE   │
        └──────┬──────┘
               │
               ▼
        ┌─────────────┐
        │  TRANSPORT  │
        └──────┬──────┘
               │
               ▼
        ┌─────────────┐
        │    SCAN     │
        └─────────────┘

        ERROR → IDLE

Available States:

- "IDLE"
- "SCAN"
- "CAPTURE"
- "TRANSPORT"
- "ERROR"

---

📦 Binary Transport Protocol

Each transport message follows a structured binary frame format.

+----------+---------+------+--------+----------+--------+---------+
| Magic(2) | Version | Type | Length | Sequence | CRC32  | Payload |
+----------+---------+------+--------+----------+--------+---------+

Frame Components:

Field| Purpose
Magic| Frame identification
Version| Protocol version
Type| Message category
Length| Payload length
Sequence| Frame sequence number
CRC32| Integrity verification
Payload| Actual message data

Supported Frame Types:

- LOG
- PCAP_HEADER
- PCAP_PACKET
- STATUS_JSON
- STATUS_TEXT
- HEARTBEAT
- CONTROL

PCAP Link Type: "105" — "LINKTYPE_IEEE802_11"

---

🔌 Platform Compatibility

Capability| ESP32| ESP8266
Wi-Fi Monitoring| ✅| Platform-dependent
USB Serial| ✅| ✅
Wi-Fi SoftAP| ✅| ✅
TCP Transport| ✅| ✅
PCAP Formatting| ✅| ✅
Bluetooth Classic| Optional| ❌
BLE Interface| Optional Hook| ❌
Raw Injection Hook| Guarded| Safe Stub

Important: Platform-specific functionality depends on the selected board, SDK, and firmware implementation.

---

🛠️ Requirements

Before building the firmware, make sure you have:

- PlatformIO Core
- Python Environment
- ESP32 Development Board
- ESP8266 Development Board
- Compatible USB Programming Interface
- Required PlatformIO dependencies

---

💻 Build Instructions

1. Clone Repository

git clone YOUR_REPOSITORY_URL

2. Enter Project Directory

cd HandshakeCapture

3. Build ESP32 Firmware

pio run -e esp32dev

4. Build ESP8266 Firmware

pio run -e esp8266

5. Firmware Output

.pio/
└── build/
    ├── esp32dev/
    │   └── firmware.bin
    │
    └── esp8266/
        └── firmware.bin

---

🤖 GitHub Actions — Automated Builds

The repository includes an automated CI workflow:

".github/workflows/build-bins.yml"

Workflow Features:

- Automatic build on push.
- Manual workflow dispatch.
- PlatformIO installation.
- ESP32 firmware compilation.
- ESP8266 firmware compilation.
- Firmware binary collection.
- GitHub Actions artifact upload.

This makes it easier to validate both firmware targets through a single CI workflow.

---

🛡️ Security & Responsible Use

HandshakeCapture is designed around passive wireless monitoring and authorized laboratory research.

Security Principles:

- Passive monitoring by default.
- Raw injection disabled by default.
- No deauthentication frame generation.
- No disassociation frame generation.
- Platform-specific feature guards.
- Structured transport integrity checking.
- Configuration-based operation.

Use this firmware only with networks and devices you own or have explicit permission to test.

---

👨‍💻 Project Information

Information| Details
Project| HandshakeCapture
Owner| R8rATUL
Author| R8rATUL
Platform| ESP32 / ESP8266
Framework| PlatformIO
Language| C++
Protocol| IEEE 802.11 / PCAP
Transport| Serial / TCP / Optional Bluetooth

---

© Ownership & Attribution

HandshakeCapture is an original project maintained under the R8rATUL identity.

Project ownership and development attribution should remain with the original author when the project is redistributed or referenced.

Please do not misrepresent the project's authorship or remove its original attribution.

---

<p align="center">
  <b>⚡ HandshakeCapture</b>
  <br/>
  <i>Passive Wireless Monitoring. Structured Data. Embedded Engineering.</i>
  <br/><br/>
  <b>Developed & Maintained by R8rATUL</b>
</p>
