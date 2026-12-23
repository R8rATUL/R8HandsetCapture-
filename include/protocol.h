#pragma once

#include <Arduino.h>
#include <stddef.h>
#include <stdint.h>

namespace protocol {

static constexpr uint16_t kMagic = 0xCA70;
static constexpr uint8_t kVersion = 1;
static constexpr size_t kFrameHeaderSize = 12;
static constexpr size_t kPcapGlobalHeaderSize = 24;
static constexpr size_t kPcapRecordHeaderSize = 16;
static constexpr size_t kMaxPayload = 4096;
static constexpr uint32_t kPcapLinkTypeIeee80211 = 105;

enum class FrameType : uint8_t {
  LOG = 1,
  PCAP_HEADER = 2,
  PCAP_PACKET = 3,
  STATUS_JSON = 4,
  STATUS_TEXT = 5,
  HEARTBEAT = 6,
  CONTROL = 7,
};

struct FrameView {
  FrameType type;
  uint16_t sequence;
  const uint8_t* payload;
  uint16_t length;
};

uint32_t crc32(const uint8_t* data, size_t length);

size_t encodeFrame(uint8_t type, const uint8_t* payload, size_t payloadLength,
                   uint16_t sequence, uint8_t* out, size_t outCapacity);

bool decodeFrame(const uint8_t* data, size_t length, FrameView& view);

void buildPcapGlobalHeader(uint8_t* out, size_t outCapacity, uint32_t snapLength = 65535);

size_t buildPcapPacket(uint8_t* out, size_t outCapacity, const uint8_t* frame,
                       size_t frameLength, uint32_t tsSeconds, uint32_t tsMicros,
                       uint32_t originalLength = 0);

}
