#include "transport.h"

#include <string.h>

Transport::Transport()
    : serial_(nullptr),
      server_(capcfg::TCP_PORT),
      client_(),
      wifiEnabled_(false),
      btEnabled_(false),
      bleWriteHook_(nullptr),
      sequence_(0),
      txFrame_{0},
      pcapRecord_{0}
#if CAP_HAS_BT_CLASSIC
      ,
      bluetooth_()
#endif
{
}

void Transport::setBleWriteHook(BleWriteHook hook) { bleWriteHook_ = hook; }

bool Transport::begin(const DeviceConfig& config) {
  serial_ = &Serial;
  serial_->begin(capcfg::SERIAL_BAUD);
  wifiEnabled_ = false;
  btEnabled_ = false;
  sequence_ = 0;
  client_ = WiFiClient();

#if CAP_HAS_AP
  if ((config.flags & capcfg::FLAG_WIFI_TRANSPORT) != 0) {
    WiFi.mode(WIFI_AP);
    const uint8_t channel =
        (config.wifiChannel >= 1 && config.wifiChannel <= 13) ? config.wifiChannel : 1;
    if (WiFi.softAP(config.apSsid, config.apPassword, channel)) {
      server_.begin();
      wifiEnabled_ = true;
    }
  }
#endif

#if CAP_HAS_BT_CLASSIC
  if ((config.flags & capcfg::FLAG_BT_TRANSPORT) != 0) {
    btEnabled_ = bluetooth_.begin(config.btName);
    if (btEnabled_) {
      bluetooth_.setPin(config.btPin);
    }
  }
#endif

  return serial_ != nullptr;
}

void Transport::poll() {
  if (!wifiEnabled_) {
    return;
  }
  WiFiClient incoming = server_.available();
  if (incoming.connected()) {
    if (client_.connected()) {
      client_.stop();
    }
    client_ = incoming;
    sendLog("tcp client connected");
  }
}

bool Transport::sendLog(const char* text) {
  if (text == nullptr) {
    return false;
  }
  size_t length = strlen(text);
  if (length > protocol::kMaxPayload) {
    length = protocol::kMaxPayload;
  }
  return sendPacket(static_cast<uint8_t>(protocol::FrameType::LOG),
                    reinterpret_cast<const uint8_t*>(text), length);
}

bool Transport::sendStatusJson(const char* json) {
  if (json == nullptr) {
    return false;
  }
  size_t length = strlen(json);
  if (length > protocol::kMaxPayload) {
    length = protocol::kMaxPayload;
  }
  return sendPacket(static_cast<uint8_t>(protocol::FrameType::STATUS_JSON),
                    reinterpret_cast<const uint8_t*>(json), length);
}

bool Transport::sendStatusText(const char* text) {
  if (text == nullptr) {
    return false;
  }
  size_t length = strlen(text);
  if (length > protocol::kMaxPayload) {
    length = protocol::kMaxPayload;
  }
  return sendPacket(static_cast<uint8_t>(protocol::FrameType::STATUS_TEXT),
                    reinterpret_cast<const uint8_t*>(text), length);
}

bool Transport::sendPcapHeader() {
  uint8_t header[protocol::kPcapGlobalHeaderSize];
  protocol::buildPcapGlobalHeader(header, sizeof(header));
  return sendPacket(static_cast<uint8_t>(protocol::FrameType::PCAP_HEADER), header,
                    sizeof(header));
}

bool Transport::sendPcapFrame(const uint8_t* frame, size_t frameLength, uint32_t tsSeconds,
                              uint32_t tsMicros) {
  if (frame == nullptr || frameLength == 0) {
    return false;
  }
  const size_t maximumFrame = sizeof(pcapRecord_) - protocol::kPcapRecordHeaderSize;
  if (frameLength > maximumFrame) {
    return false;
  }
  const size_t recordLength =
      protocol::buildPcapPacket(pcapRecord_, sizeof(pcapRecord_), frame, frameLength,
                                tsSeconds, tsMicros);
  if (recordLength == 0) {
    return false;
  }
  return sendPacket(static_cast<uint8_t>(protocol::FrameType::PCAP_PACKET), pcapRecord_,
                    recordLength);
}

bool Transport::sendPacket(uint8_t type, const uint8_t* payload, size_t payloadLength) {
  if (payloadLength > protocol::kMaxPayload) {
    return false;
  }
  if (payloadLength > 0 && payload == nullptr) {
    return false;
  }
  const size_t total =
      protocol::encodeFrame(type, payload, payloadLength, sequence_++, txFrame_,
                            sizeof(txFrame_));
  if (total == 0) {
    return false;
  }
  return writeAll(txFrame_, total);
}

bool Transport::wifiClientConnected() { return client_.connected(); }

bool Transport::writeAll(const uint8_t* data, size_t length) {
  bool wrote = false;
  if (serial_ != nullptr) {
    if (serial_->write(data, length) == length) {
      wrote = true;
    }
  }
  if (client_.connected()) {
    if (client_.write(data, length) == length) {
      wrote = true;
    }
  }
#if CAP_HAS_BT_CLASSIC
  if (btEnabled_) {
    if (bluetooth_.write(data, length) == length) {
      wrote = true;
    }
  }
#endif
#if CAP_HAS_BLE
  if (bleWriteHook_ != nullptr) {
    if (bleWriteHook_(data, length) == length) {
      wrote = true;
    }
  }
#endif
  return wrote;
}
