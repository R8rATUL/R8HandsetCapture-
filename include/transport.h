#pragma once

#include <Arduino.h>
#include <stddef.h>
#include <stdint.h>

#if defined(ESP32) || defined(CAP_PLATFORM_ESP32)
#include <WiFi.h>
#elif defined(ESP8266) || defined(CAP_PLATFORM_ESP8266)
#include <ESP8266WiFi.h>
#else
#error "HandshakeCapture requires ESP32 or ESP8266"
#endif

#include "capabilities.h"
#include "config.h"
#include "protocol.h"

#if CAP_HAS_BT_CLASSIC
#include <BluetoothSerial.h>
#endif

class Transport {
 public:
  using BleWriteHook = size_t (*)(const uint8_t* data, size_t length);

  Transport();

  void setBleWriteHook(BleWriteHook hook);
  bool begin(const DeviceConfig& config);
  void poll();

  bool sendLog(const char* text);
  bool sendStatusJson(const char* json);
  bool sendStatusText(const char* text);
  bool sendPcapHeader();
  bool sendPcapFrame(const uint8_t* frame, size_t frameLength, uint32_t tsSeconds,
                     uint32_t tsMicros);
  bool sendPacket(uint8_t type, const uint8_t* payload, size_t payloadLength);

  bool wifiClientConnected();

 private:
  bool writeAll(const uint8_t* data, size_t length);

  Stream* serial_;
  WiFiServer server_;
  WiFiClient client_;
  bool wifiEnabled_;
  bool btEnabled_;
  BleWriteHook bleWriteHook_;
  uint16_t sequence_;
  uint8_t txFrame_[protocol::kFrameHeaderSize + protocol::kMaxPayload];
  uint8_t pcapRecord_[protocol::kPcapRecordHeaderSize + 2400];

#if CAP_HAS_BT_CLASSIC
  BluetoothSerial bluetooth_;
#endif
};
