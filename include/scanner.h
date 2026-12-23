#pragma once

#include <Arduino.h>
#include <stdint.h>

#include "config.h"

struct ScannerStats {
  uint32_t frames;
  uint32_t management;
  uint32_t data;
  uint32_t eapol;
  uint32_t dropped;
  uint32_t lastFrameMs;
};

class Scanner {
 public:
  using FrameCallback = void (*)(const uint8_t* frame, uint16_t length, int8_t rssi,
                                uint8_t channel, void* user);

  Scanner();

  bool begin(const DeviceConfig& config, FrameCallback callback, void* user);
  bool start();
  void stop();
  void poll();

  void setChannel(uint8_t channel);
  uint8_t channel() const;

  bool isRunning() const;
  const ScannerStats& stats() const;
  void resetStats();

  static bool isEapolFrame(const uint8_t* frame, uint16_t length);
  static void platformRx(const uint8_t* frame, uint16_t length, int8_t rssi,
                         uint8_t channel);

 private:
  void handleFrame(const uint8_t* frame, uint16_t length, int8_t rssi, uint8_t channel);

  static Scanner* active_;

  DeviceConfig config_;
  FrameCallback callback_;
  void* user_;
  uint8_t lockMac_[6];
  bool hasLock_;
  bool running_;
  uint8_t channel_;
  uint32_t lastHopMs_;
  ScannerStats stats_;
};
