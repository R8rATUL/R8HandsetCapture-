#pragma once

#if defined(ESP32) || defined(ARDUINO_ARCH_ESP32) || defined(CAP_PLATFORM_ESP32)

#ifndef CAP_PLATFORM_ESP32
#define CAP_PLATFORM_ESP32 1
#endif

#define CAP_PLATFORM_IS_ESP32 1

#elif defined(ESP8266) || defined(ARDUINO_ARCH_ESP8266) || defined(CAP_PLATFORM_ESP8266)

#ifndef CAP_PLATFORM_ESP8266
#define CAP_PLATFORM_ESP8266 1
#endif

#define CAP_PLATFORM_IS_ESP8266 1

#else
#error "HandshakeCapture requires ESP32 or ESP8266"
#endif

#if CAP_PLATFORM_IS_ESP32

#define CAP_PLATFORM_NAME "esp32"
#define CAP_HAS_WIFI_PROMISCUOUS 1
#define CAP_HAS_RAW_INJECTION 1
#define CAP_HAS_AP 1
#define CAP_HAS_PCAP 1
#define CAP_HAS_BLE 1

#if defined(CONFIG_IDF_TARGET_ESP32S2) || defined(CONFIG_IDF_TARGET_ESP32S3) || \
    defined(CONFIG_IDF_TARGET_ESP32C3) || defined(CONFIG_IDF_TARGET_ESP32C6) || \
    defined(CONFIG_IDF_TARGET_ESP32H2)
#define CAP_HAS_BT_CLASSIC 0
#else
#define CAP_HAS_BT_CLASSIC 1
#endif

#elif CAP_PLATFORM_IS_ESP8266

#define CAP_PLATFORM_NAME "esp8266"
#define CAP_HAS_WIFI_PROMISCUOUS 1
#define CAP_HAS_RAW_INJECTION 0
#define CAP_HAS_AP 1
#define CAP_HAS_PCAP 1
#define CAP_HAS_BT_CLASSIC 0
#define CAP_HAS_BLE 0

#endif
