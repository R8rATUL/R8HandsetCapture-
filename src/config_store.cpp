#include "config.h"

#include <EEPROM.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

namespace {

constexpr uint32_t kStoreMagic = 0x48435331u;
constexpr uint16_t kStoreVersion = 1;

struct StoredBlob {
  uint32_t magic;
  uint16_t version;
  DeviceConfig config;
  uint32_t checksum;
};

uint32_t configChecksum(const DeviceConfig& config) {
  const uint8_t* bytes = reinterpret_cast<const uint8_t*>(&config);
  uint32_t hash = 2166136261u;
  for (size_t i = 0; i < sizeof(DeviceConfig); ++i) {
    hash ^= bytes[i];
    hash *= 16777619u;
  }
  return hash;
}

void copyText(char* destination, size_t capacity, const char* source) {
  if (destination == nullptr || capacity == 0) {
    return;
  }
  if (source == nullptr) {
    destination[0] = '\0';
    return;
  }
  snprintf(destination, capacity, "%s", source);
}

uint8_t hexValue(char c) {
  if (c >= '0' && c <= '9') {
    return static_cast<uint8_t>(c - '0');
  }
  if (c >= 'a' && c <= 'f') {
    return static_cast<uint8_t>(c - 'a' + 10);
  }
  return static_cast<uint8_t>(c - 'A' + 10);
}

}

namespace capcfg {

void fillDefaultConfig(DeviceConfig& out) {
  memset(&out, 0, sizeof(out));
  copyText(out.ssid, sizeof(out.ssid), WIFI_SSID);
  copyText(out.password, sizeof(out.password), WIFI_PASSWORD);
  copyText(out.bssidLock, sizeof(out.bssidLock), WIFI_BSSID);
  copyText(out.apSsid, sizeof(out.apSsid), AP_SSID);
  copyText(out.apPassword, sizeof(out.apPassword), AP_PASSWORD);
  copyText(out.btName, sizeof(out.btName), BT_DEVICE_NAME);
  copyText(out.btPin, sizeof(out.btPin), BT_PIN);
  copyText(out.btPasskey, sizeof(out.btPasskey), BT_PASSKEY);
  out.wifiChannel = WIFI_CHANNEL;
  out.flags = DEFAULT_FLAGS;
  out.telemetryMs = TELEMETRY_INTERVAL_MS;
  out.hopMs = CHANNEL_HOP_INTERVAL_MS;
  out.captureIdleMs = CAPTURE_IDLE_MS;
}

}

ConfigStore::ConfigStore() { capcfg::fillDefaultConfig(config_); }

bool ConfigStore::begin() {
  capcfg::fillDefaultConfig(config_);
  if (!EEPROM.begin(sizeof(StoredBlob))) {
    return false;
  }

  StoredBlob blob;
  EEPROM.get(0, blob);
  if (blob.magic == kStoreMagic && blob.version == kStoreVersion &&
      blob.checksum == configChecksum(blob.config)) {
    config_ = blob.config;
    return true;
  }
  return save();
}

bool ConfigStore::save() {
  StoredBlob blob;
  memset(&blob, 0, sizeof(blob));
  blob.magic = kStoreMagic;
  blob.version = kStoreVersion;
  blob.config = config_;
  blob.checksum = configChecksum(blob.config);
  EEPROM.put(0, blob);
  return EEPROM.commit();
}

void ConfigStore::resetDefaults() { capcfg::fillDefaultConfig(config_); }

const DeviceConfig& ConfigStore::get() const { return config_; }

DeviceConfig& ConfigStore::mutableConfig() { return config_; }

bool ConfigStore::parseMac(const char* text, uint8_t out[6]) {
  if (text == nullptr || out == nullptr) {
    return false;
  }

  char hex[12];
  size_t count = 0;
  for (const char* cursor = text; *cursor != '\0'; ++cursor) {
    const char c = *cursor;
    if (c == ':' || c == '-' || c == ' ' || c == '.') {
      continue;
    }
    if (!isxdigit(static_cast<unsigned char>(c))) {
      return false;
    }
    if (count >= sizeof(hex)) {
      return false;
    }
    hex[count++] = c;
  }

  if (count != sizeof(hex)) {
    return false;
  }

  for (size_t i = 0; i < 6; ++i) {
    out[i] = static_cast<uint8_t>((hexValue(hex[i * 2]) << 4) | hexValue(hex[i * 2 + 1]));
  }
  return true;
}
