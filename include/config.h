#pragma once

#include <Arduino.h>
#include "capabilities.h"

namespace capcfg {

static constexpr char WIFI_SSID[] = "R8rAIHAN";
static constexpr char WIFI_BSSID[] = "R8rAIHAN";
static constexpr char WIFI_PASSWORD[] = "R8rAIHAN";

static constexpr char AP_SSID[] = "R8rAIHAN";
static constexpr char AP_PASSWORD[] = "R8rAIHAN";

static constexpr char BT_DEVICE_NAME[] = "R8rAIHAN";
static constexpr char BT_PIN[] = "R8rAIHAN";
static constexpr char BT_PASSKEY[] = "R8rAIHAN";

static constexpr uint32_t SERIAL_BAUD = 115200;
static constexpr uint16_t TCP_PORT = 5000;
static constexpr uint8_t WIFI_CHANNEL = 1;
static constexpr uint32_t TELEMETRY_INTERVAL_MS = 2000;
static constexpr uint32_t CHANNEL_HOP_INTERVAL_MS = 150;
static constexpr uint32_t CAPTURE_IDLE_MS = 4000;

static constexpr uint8_t FLAG_WIFI_TRANSPORT = 0x01;
static constexpr uint8_t FLAG_BT_TRANSPORT = 0x02;
static constexpr uint8_t FLAG_INJECTION = 0x04;
static constexpr uint8_t FLAG_CHANNEL_HOP = 0x08;
static constexpr uint8_t FLAG_PROMISCUOUS = 0x10;

static constexpr uint8_t DEFAULT_FLAGS =
    FLAG_WIFI_TRANSPORT | FLAG_CHANNEL_HOP | FLAG_PROMISCUOUS;

}

struct DeviceConfig {
  char ssid[33];
  char password[65];
  char bssidLock[18];
  char apSsid[33];
  char apPassword[65];
  char btName[32];
  char btPin[17];
  char btPasskey[17];
  uint8_t wifiChannel;
  uint8_t flags;
  uint32_t telemetryMs;
  uint32_t hopMs;
  uint32_t captureIdleMs;
};

namespace capcfg {
void fillDefaultConfig(DeviceConfig& out);
}

class ConfigStore {
 public:
  ConfigStore();

  bool begin();
  bool save();
  void resetDefaults();

  const DeviceConfig& get() const;
  DeviceConfig& mutableConfig();

  static bool parseMac(const char* text, uint8_t out[6]);

 private:
  DeviceConfig config_;
};
