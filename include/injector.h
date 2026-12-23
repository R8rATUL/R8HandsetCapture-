#pragma once

#include <Arduino.h>

#include "config.h"

class Injector {
 public:
  Injector();

  bool begin(const DeviceConfig& config);
  bool injectFrame(const uint8_t* frame, size_t length);
  bool setChannel(uint8_t channel);

  bool enabled() const;
  bool supported() const;

 private:
  bool enabled_;
};
