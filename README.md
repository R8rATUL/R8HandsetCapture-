HandshakeCapture

ESP32 / ESP8266 Firmware for Passive Wi-Fi Capture & PCAP Transport

Owner & Project Author: R8rATUL

Project Type: Embedded Wi-Fi Firmware
Supported Platforms: ESP32 & ESP8266
Framework: PlatformIO
Firmware Version: 1.0.0

---

1. Project Overview

HandshakeCapture is a self-contained ESP32/ESP8266 firmware project designed for passive 802.11 EAPOL frame monitoring, PCAP-formatted data transport, and periodic device telemetry.

The firmware provides a modular architecture with platform-specific feature guards, persistent configuration storage, structured transport framing, and a state-driven capture workflow.

It supports multiple data transport interfaces, including USB Serial and Wi-Fi SoftAP/TCP, with optional ESP32 Bluetooth transport support.

The project is designed for authorized wireless security research, network diagnostics, and controlled laboratory testing.

2. Default Configuration

All default settings are defined in "include/config.h" and managed through EEPROM-based persistent storage.

Configuration| Default Value
Target SSID| "R8rAIHAN"
BSSID Lock| Disabled
Wi-Fi Password| "R8rAIHAN"
ESP32 Bluetooth Name| "R8rAIHAN"
Bluetooth PIN| "R8rAIHAN"
SoftAP SSID| "R8rAIHAN"
SoftAP Password| "R8rAIHAN"
TCP Port| "5000"
Serial Baud Rate| "115200"

Configuration Note: The default BSSID lock value is not a valid six-byte MAC address. Therefore, MAC-based filtering remains disabled, and the configured SSID is used instead.

3. System Architecture

The firmware follows a modular architecture consisting of the following components:

Platform & Capability Management

- "include/capabilities.h"
- ESP32 and ESP8266 platform detection.
- Conditional feature availability.
- Promiscuous-mode capability guards.
- PCAP and transport feature definitions.
- Bluetooth Classic and BLE platform guards.

Configuration Management

- "include/config.h"
- "src/config_store.cpp"
- Runtime configuration structure.
- EEPROM-based persistence.
- Default configuration initialization.
- MAC address parsing and validation.

Wireless Scanner

- "include/scanner.h"
- "src/scanner.cpp"
- Passive Wi-Fi frame monitoring.
- Channel management.
- Optional BSSID filtering.
- EAPOL frame identification.
- Capture statistics.

Injection Interface

- "include/injector.h"
- "src/injector.cpp"
- Guarded raw 802.11 transmission interface.
- ESP32-specific implementation hooks.
- ESP8266 safe stub.
- Disabled by default.

Security Note: Raw injection is not part of the default operating workflow. The firmware does not generate deauthentication or disassociation frames.

Transport Protocol

- "include/protocol.h"
- "src/protocol.cpp"
- Binary transport framing.
- Sequence tracking.
- CRC32 integrity checking.
- PCAP global-header generation.
- PCAP packet-record formatting.

State Machine

- "include/state_machine.h"
- "src/state_machine.cpp"

Supported states:

- "IDLE"
- "SCAN"
- "CAPTURE"
- "TRANSPORT"
- "ERROR"

Telemetry System

- "include/telemetry.h"
- "src/telemetry.cpp"
- Periodic device status reporting.
- JSON telemetry messages.
- Text-based status frames.
- Runtime monitoring.

Transport Management

- "include/transport.h"
- "src/transport.cpp"

Supported interfaces:

- USB Serial
- Wi-Fi SoftAP
- TCP Server
- Optional ESP32 Bluetooth Classic
- ESP32 BLE write interface

Main Application

- "src/main.cpp"
- Firmware initialization.
- Scanner callback handling.
- Capture-state management.
- PCAP data formatting.
- Transport output.
- Periodic telemetry processing.

4. State Management Workflow

The firmware uses a state-machine-based architecture to organize its runtime operations.

             ┌──────────┐
             │   IDLE   │
             └────┬─────┘
                  │
                  ▼
             ┌──────────┐
             │   SCAN   │
             └────┬─────┘
                  │
             EAPOL Detection
                  │
                  ▼
           ┌─────────────┐
           │   CAPTURE   │
           └──────┬──────┘
                  │
             Capture Complete
                  │
                  ▼
           ┌─────────────┐
           │  TRANSPORT  │
           └──────┬──────┘
                  │
                  ▼
             ┌──────────┐
             │   SCAN   │
             └──────────┘

       Any Active State
                  │
                  ▼
             ┌──────────┐
             │  ERROR   │
             └────┬─────┘
                  │
                  ▼
             ┌──────────┐
             │   IDLE   │
             └──────────┘

The state machine manages the transition between scanning, capture, data transport, and error recovery.

5. Binary Transport Protocol

Every outgoing transport message follows a structured binary frame format.

+----------+---------+------+--------+----------+--------+---------+
| Magic(2) | Version | Type | Length | Sequence | CRC32  | Payload |
+----------+---------+------+--------+----------+--------+---------+

Frame Fields

- Magic: Frame identification.
- Version: Protocol version.
- Type: Message category.
- Length: Payload length.
- Sequence: Frame sequence number.
- CRC32: Data integrity verification.
- Payload: Actual message content.

Supported Frame Types

- Log
- PCAP Header
- PCAP Packet
- Status JSON
- Status Text
- Heartbeat
- Control

The PCAP helper uses link type "105" ("LINKTYPE_IEEE802_11").

6. Platform Compatibility

Feature| ESP32| ESP8266
Wi-Fi Monitoring| Supported| Platform-dependent
Serial Transport| Supported| Supported
SoftAP Transport| Supported| Supported
TCP Transport| Supported| Supported
PCAP Formatting| Supported| Supported
Bluetooth Classic| Optional| Not Supported
BLE Transport| Optional Hook| Not Supported
Raw Injection Hook| Guarded| Safe Stub

Platform-specific headers and implementations are conditionally included to maintain compatibility between the two targets.

7. Build & Development

The project uses PlatformIO for firmware compilation.

Requirements

- PlatformIO Core
- Python environment
- ESP32 development board
- ESP8266 development board
- Compatible USB programming interface

Build Commands

ESP32:

pio run -e esp32dev

ESP8266:

pio run -e esp8266

8. Continuous Integration

The project includes a GitHub Actions workflow:

".github/workflows/build-bins.yml"

The workflow automatically:

1. Runs on push and manual dispatch.
2. Installs PlatformIO.
3. Builds the ESP32 firmware.
4. Builds the ESP8266 firmware.
5. Collects generated firmware binaries.
6. Uploads build artifacts to GitHub Actions.

Generated firmware artifacts:

firmware/
├── esp32dev/
│   └── firmware.bin
└── esp8266/
    └── firmware.bin

9. Project Design Principles

- Modular and maintainable firmware architecture.
- ESP32/ESP8266 conditional compilation.
- Persistent configuration management.
- Structured PCAP data formatting.
- CRC32-based frame integrity checking.
- Periodic device telemetry.
- Multiple transport interfaces.
- Passive monitoring by default.
- No deauthentication or disassociation functionality.

10. Project Ownership

Project Name: HandshakeCapture
Owner: R8rATUL
Author: R8rATUL
Platform: ESP32 / ESP8266
Development Framework: PlatformIO

This project is developed and maintained under the R8rATUL identity.

Unauthorized redistribution or misrepresentation of project ownership is discouraged.

---

HandshakeCapture — Built for Embedded Wireless Research.

Developed & Maintained by R8rATUL.
