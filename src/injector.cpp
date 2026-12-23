#include "injector.h"

#include "capabilities.h"
#include "config.h"

#if CAP_PLATFORM_IS_ESP32
#include "esp_wifi.h"
#endif

Injector::Injector() : enabled_(false) {}

bool Injector::begin(const DeviceConfig& config) {
  enabled_ = (config.flags & capcfg::FLAG_INJECTION) != 0;
  return true;
}

bool Injector::injectFrame(const uint8_t* frame, size_t length) {
#if CAP_HAS_RAW_INJECTION && CAP_PLATFORM_IS_ESP32
  if (!enabled_ || frame == nullptr || length < 10 || length > 2304) {
    return false;
  }
  return esp_wifi_80211_tx(WIFI_IF_AP, frame, static_cast<int>(length), true) == ESP_OK;
#else
  (void)frame;
  (void)length;
  return false;
#endif
}

bool Injector::setChannel(uint8_t channel) {
#if CAP_PLATFORM_IS_ESP32
  if (channel < 1 || channel > 13) {
    return false;
  }
  return esp_wifi_set_channel(channel, WIFI_SECOND_CHAN_NONE) == ESP_OK;
#else
  (void)channel;
  return false;
#endif
}

bool Injector::enabled() const { return enabled_; }

bool Injector::supported() const { return CAP_HAS_RAW_INJECTION != 0; }
