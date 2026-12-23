#include "scanner.h"

#include <string.h>

#if defined(ESP32) || defined(CAP_PLATFORM_ESP32)
#include <WiFi.h>
#elif defined(ESP8266) || defined(CAP_PLATFORM_ESP8266)
#include <ESP8266WiFi.h>
#endif

#if CAP_PLATFORM_ESP32
#include "esp_wifi.h"
#elif CAP_PLATFORM_ESP8266
#include "user_interface.h"
#endif

namespace {

#if CAP_PLATFORM_ESP32
void esp32PromiscuousThunk(void* buffer, wifi_promiscuous_pkt_type_t type) {
  (void)type;
  if (buffer == nullptr) {
    return;
  }
  const wifi_promiscuous_pkt_t* packet =
      static_cast<const wifi_promiscuous_pkt_t*>(buffer);
  const uint16_t length = static_cast<uint16_t>(packet->rx_ctrl.sig_len);
  if (length == 0) {
    return;
  }
  Scanner::platformRx(packet->payload, length, static_cast<int8_t>(packet->rx_ctrl.rssi),
                      static_cast<uint8_t>(packet->rx_ctrl.channel));
}
#endif

#if CAP_PLATFORM_ESP8266
void esp8266PromiscuousThunk(uint8_t* buffer, uint16_t length) {
  if (buffer == nullptr || length == 0) {
    return;
  }
  Scanner::platformRx(buffer, length, 0, static_cast<uint8_t>(wifi_get_channel()));
}
#endif

}

Scanner* Scanner::active_ = nullptr;

Scanner::Scanner()
    : config_(),
      callback_(nullptr),
      user_(nullptr),
      lockMac_{0, 0, 0, 0, 0, 0},
      hasLock_(false),
      running_(false),
      channel_(1),
      lastHopMs_(0),
      stats_{0, 0, 0, 0, 0, 0} {}

bool Scanner::begin(const DeviceConfig& config, FrameCallback callback, void* user) {
  config_ = config;
  callback_ = callback;
  user_ = user;
  hasLock_ = ConfigStore::parseMac(config_.bssidLock, lockMac_);
  channel_ = (config_.wifiChannel >= 1 && config_.wifiChannel <= 13) ? config_.wifiChannel : 1;
  running_ = false;
  resetStats();
  active_ = this;
  return CAP_HAS_WIFI_PROMISCUOUS != 0;
}

bool Scanner::start() {
  if (running_) {
    return true;
  }
  if ((config_.flags & capcfg::FLAG_PROMISCUOUS) == 0) {
    return false;
  }
  if (active_ == nullptr) {
    active_ = this;
  }
  if (WiFi.getMode() == WIFI_OFF) {
    WiFi.mode(WIFI_AP);
  }

#if CAP_PLATFORM_ESP32
  wifi_promiscuous_filter_t filter;
  memset(&filter, 0, sizeof(filter));
  filter.filter_mask = WIFI_PROMIS_FILTER_MASK_MGMT | WIFI_PROMIS_FILTER_MASK_DATA;
  if (esp_wifi_set_promiscuous_filter(&filter) != ESP_OK) {
    return false;
  }
  if (esp_wifi_set_promiscuous_rx_cb(esp32PromiscuousThunk) != ESP_OK) {
    return false;
  }
  if (esp_wifi_set_channel(channel_, WIFI_SECOND_CHAN_NONE) != ESP_OK) {
    return false;
  }
  if (esp_wifi_set_promiscuous(true) != ESP_OK) {
    return false;
  }
#elif CAP_PLATFORM_ESP8266
  wifi_set_promiscuous_rx_cb(esp8266PromiscuousThunk);
  wifi_set_channel(channel_);
  wifi_promiscuous_enable(1);
#endif

  running_ = true;
  lastHopMs_ = millis();
  return true;
}

void Scanner::stop() {
  if (!running_) {
    return;
  }
#if CAP_PLATFORM_ESP32
  esp_wifi_set_promiscuous(false);
#elif CAP_PLATFORM_ESP8266
  wifi_promiscuous_enable(0);
#endif
  running_ = false;
}

void Scanner::poll() {
  if (!running_) {
    return;
  }
  if ((config_.flags & capcfg::FLAG_CHANNEL_HOP) == 0) {
    return;
  }
  const uint32_t interval =
      config_.hopMs == 0 ? capcfg::CHANNEL_HOP_INTERVAL_MS : config_.hopMs;
  const uint32_t now = millis();
  if (now - lastHopMs_ < interval) {
    return;
  }
  lastHopMs_ = now;
  const uint8_t next = channel_ >= 13 ? 1 : static_cast<uint8_t>(channel_ + 1);
  setChannel(next);
}

void Scanner::setChannel(uint8_t channel) {
  if (channel < 1 || channel > 13) {
    return;
  }
  channel_ = channel;
  if (!running_) {
    return;
  }
#if CAP_PLATFORM_ESP32
  esp_wifi_set_channel(channel_, WIFI_SECOND_CHAN_NONE);
#elif CAP_PLATFORM_ESP8266
  wifi_set_channel(channel_);
#endif
}

uint8_t Scanner::channel() const { return channel_; }

bool Scanner::isRunning() const { return running_; }

const ScannerStats& Scanner::stats() const { return stats_; }

void Scanner::resetStats() { stats_ = ScannerStats{0, 0, 0, 0, 0, 0}; }

void Scanner::platformRx(const uint8_t* frame, uint16_t length, int8_t rssi,
                         uint8_t channel) {
  if (active_ != nullptr) {
    active_->handleFrame(frame, length, rssi, channel);
  }
}

void Scanner::handleFrame(const uint8_t* frame, uint16_t length, int8_t rssi,
                          uint8_t channel) {
  if (frame == nullptr || length < 10) {
    ++stats_.dropped;
    return;
  }

  ++stats_.frames;
  const uint16_t frameControl = static_cast<uint16_t>(frame[0]) |
                                (static_cast<uint16_t>(frame[1]) << 8);
  const uint8_t type = static_cast<uint8_t>((frameControl >> 2) & 0x03u);
  if (type == 0) {
    ++stats_.management;
  } else if (type == 2) {
    ++stats_.data;
  }

  if (hasLock_ && length >= 24) {
    const bool matches = memcmp(frame + 4, lockMac_, 6) == 0 ||
                         memcmp(frame + 10, lockMac_, 6) == 0 ||
                         memcmp(frame + 16, lockMac_, 6) == 0;
    if (!matches) {
      return;
    }
  }

  if (isEapolFrame(frame, length)) {
    ++stats_.eapol;
  }
  stats_.lastFrameMs = millis();

  if (callback_ != nullptr) {
    callback_(frame, length, rssi, channel, user_);
  }
}

bool Scanner::isEapolFrame(const uint8_t* frame, uint16_t length) {
  if (frame == nullptr || length < 32) {
    return false;
  }
  const uint16_t frameControl = static_cast<uint16_t>(frame[0]) |
                                (static_cast<uint16_t>(frame[1]) << 8);
  const uint8_t type = static_cast<uint8_t>((frameControl >> 2) & 0x03u);
  if (type != 2) {
    return false;
  }

  static const uint8_t pattern[8] = {0xAA, 0xAA, 0x03, 0x00,
                                     0x00, 0x00, 0x88, 0x8E};
  const size_t limit = length < 64 ? static_cast<size_t>(length) : 64u;
  for (size_t offset = 24; offset + sizeof(pattern) <= limit; ++offset) {
    if (memcmp(frame + offset, pattern, sizeof(pattern)) == 0) {
      return true;
    }
  }
  return false;
}
