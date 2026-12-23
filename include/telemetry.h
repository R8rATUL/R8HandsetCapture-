#pragma once

#include <Arduino.h>
#include <stdint.h>

class StateMachine;
class Scanner;
class Transport;

class Telemetry {
 public:
  Telemetry();

  void begin(uint32_t intervalMs);
  void setInterval(uint32_t intervalMs);
  uint32_t interval() const;

  void update(uint32_t nowMs, const StateMachine& stateMachine, const Scanner& scanner,
              Transport& transport, bool force = false);

  bool sendStatusJson(uint32_t nowMs, const StateMachine& stateMachine,
                      const Scanner& scanner, Transport& transport);
  bool sendStatusText(uint32_t nowMs, const StateMachine& stateMachine,
                      const Scanner& scanner, Transport& transport);

 private:
  uint32_t intervalMs_;
  uint32_t lastMs_;
  bool started_;
};
