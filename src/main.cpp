#include <Arduino.h>
#include <stdio.h>
#include <string.h>

#if defined(ESP32) || defined(CAP_PLATFORM_ESP32)
#include <WiFi.h>
#elif defined(ESP8266) || defined(CAP_PLATFORM_ESP8266)
#include <ESP8266WiFi.h>
#else
#error "HandshakeCapture requires ESP32 or ESP8266"
#endif

#include "capabilities.h"
#include "config.h"
#include "injector.h"
#include "protocol.h"
#include "scanner.h"
#include "state_machine.h"
#include "telemetry.h"
#include "transport.h"

namespace {

constexpr size_t kMaxCapturedFrame = 2400;

struct CaptureSlot {
  uint8_t data[kMaxCapturedFrame];
  uint16_t length;
  int8_t rssi;
  uint8_t channel;
  uint32_t ms;
  volatile bool ready;
};

ConfigStore g_config;
Scanner g_scanner;
Injector g_injector;
StateMachine g_state;
Telemetry g_telemetry;
Transport g_transport;
CaptureSlot g_capture;
uint32_t g_captureIdleMs = capcfg::CAPTURE_IDLE_MS;
uint32_t g_lastCaptureMs = 0;
bool g_pcapHeaderSent = false;

void onStateChange(StateMachine::State from, StateMachine::State to, void* user) {
  (void)user;
  if (to == StateMachine::CAPTURE) {
    g_pcapHeaderSent = false;
  }
  char line[96];
  snprintf(line, sizeof(line), "state %s -> %s", StateMachine::stateName(from),
           StateMachine::stateName(to));
  g_transport.sendLog(line);
}

void onWifiFrame(const uint8_t* frame, uint16_t length, int8_t rssi, uint8_t channel,
                 void* user) {
  (void)user;
  if (!Scanner::isEapolFrame(frame, length)) {
    return;
  }
  if (g_capture.ready) {
    return;
  }
  if (length == 0 || static_cast<size_t>(length) > sizeof(g_capture.data)) {
    return;
  }
  memcpy(g_capture.data, frame, length);
  g_capture.length = length;
  g_capture.rssi = rssi;
  g_capture.channel = channel;
  g_capture.ms = millis();
  __sync_synchronize();
  g_capture.ready = true;
}

void processCaptureSlot() {
  if (!g_capture.ready) {
    return;
  }
  __sync_synchronize();

  if (g_state.state() == StateMachine::SCAN) {
    if (!g_state.transitionTo(StateMachine::CAPTURE)) {
      g_capture.ready = false;
      return;
    }
  }

  if (g_state.state() == StateMachine::CAPTURE) {
    if (!g_pcapHeaderSent) {
      if (!g_transport.sendPcapHeader()) {
        g_capture.ready = false;
        return;
      }
      g_pcapHeaderSent = true;
    }
    g_transport.sendPcapFrame(g_capture.data, g_capture.length, g_capture.ms / 1000u,
                              (g_capture.ms % 1000u) * 1000u);
    g_lastCaptureMs = millis();
  }

  __sync_synchronize();
  g_capture.ready = false;
}

}

void setup() {
  g_config.begin();
  const DeviceConfig& config = g_config.get();
  g_captureIdleMs = config.captureIdleMs;

  g_transport.begin(config);
  g_state.begin(StateMachine::IDLE);
  g_state.setCallback(onStateChange, nullptr);
  g_telemetry.begin(config.telemetryMs);
  g_injector.begin(config);
  g_scanner.begin(config, onWifiFrame, nullptr);

  char line[160];
  snprintf(line, sizeof(line),
           "boot platform=%s ssid=%s ap=%s bssid_lock=%s bt=%s injection=%s",
           CAP_PLATFORM_NAME, config.ssid, config.apSsid, config.bssidLock,
           (config.flags & capcfg::FLAG_BT_TRANSPORT) != 0 ? "on" : "off",
           (config.flags & capcfg::FLAG_INJECTION) != 0 ? "on" : "off");
  g_transport.sendLog(line);

  if (g_scanner.start()) {
    g_state.transitionTo(StateMachine::SCAN);
  } else {
    g_transport.sendLog("scanner start failed");
    g_state.transitionTo(StateMachine::ERROR);
  }
}

void loop() {
  g_transport.poll();
  if (!g_transport.wifiClientConnected()) {
    g_scanner.poll();
  }
  processCaptureSlot();

  const StateMachine::State current = g_state.state();
  if (current == StateMachine::CAPTURE) {
    if (!g_capture.ready && g_captureIdleMs > 0 &&
        (millis() - g_lastCaptureMs) >= g_captureIdleMs) {
      g_state.transitionTo(StateMachine::TRANSPORT);
    }
  } else if (current == StateMachine::TRANSPORT) {
    g_transport.sendLog("capture transport complete");
    g_state.transitionTo(StateMachine::SCAN);
  }

  g_telemetry.update(millis(), g_state, g_scanner, g_transport);
  delay(1);
}
