#include "protocol.h"

#include <string.h>

namespace {

void writeLe16(uint8_t* out, uint16_t value) {
  out[0] = static_cast<uint8_t>(value & 0xFFu);
  out[1] = static_cast<uint8_t>((value >> 8) & 0xFFu);
}

void writeLe32(uint8_t* out, uint32_t value) {
  out[0] = static_cast<uint8_t>(value & 0xFFu);
  out[1] = static_cast<uint8_t>((value >> 8) & 0xFFu);
  out[2] = static_cast<uint8_t>((value >> 16) & 0xFFu);
  out[3] = static_cast<uint8_t>((value >> 24) & 0xFFu);
}

uint16_t readLe16(const uint8_t* in) {
  return static_cast<uint16_t>(in[0]) | (static_cast<uint16_t>(in[1]) << 8);
}

uint32_t readLe32(const uint8_t* in) {
  return static_cast<uint32_t>(in[0]) | (static_cast<uint32_t>(in[1]) << 8) |
         (static_cast<uint32_t>(in[2]) << 16) | (static_cast<uint32_t>(in[3]) << 24);
}

}

namespace protocol {

uint32_t crc32(const uint8_t* data, size_t length) {
  uint32_t crc = 0xFFFFFFFFu;
  if (data != nullptr) {
    for (size_t i = 0; i < length; ++i) {
      crc ^= data[i];
      for (uint8_t bit = 0; bit < 8; ++bit) {
        if ((crc & 1u) != 0u) {
          crc = (crc >> 1) ^ 0xEDB88320u;
        } else {
          crc >>= 1;
        }
      }
    }
  }
  return ~crc;
}

size_t encodeFrame(uint8_t type, const uint8_t* payload, size_t payloadLength,
                   uint16_t sequence, uint8_t* out, size_t outCapacity) {
  if (out == nullptr) {
    return 0;
  }
  if (payloadLength > 0 && payload == nullptr) {
    return 0;
  }
  if (payloadLength > kMaxPayload) {
    return 0;
  }
  const size_t total = kFrameHeaderSize + payloadLength;
  if (outCapacity < total) {
    return 0;
  }

  writeLe16(out, kMagic);
  out[2] = kVersion;
  out[3] = type;
  writeLe16(out + 4, static_cast<uint16_t>(payloadLength));
  writeLe16(out + 6, sequence);
  writeLe32(out + 8, crc32(payload, payloadLength));
  if (payloadLength > 0) {
    memcpy(out + kFrameHeaderSize, payload, payloadLength);
  }
  return total;
}

bool decodeFrame(const uint8_t* data, size_t length, FrameView& view) {
  if (data == nullptr || length < kFrameHeaderSize) {
    return false;
  }
  if (readLe16(data) != kMagic || data[2] != kVersion) {
    return false;
  }
  const uint16_t payloadLength = readLe16(data + 4);
  if (payloadLength > kMaxPayload) {
    return false;
  }
  if (length < kFrameHeaderSize + payloadLength) {
    return false;
  }
  const uint32_t expected = readLe32(data + 8);
  if (crc32(data + kFrameHeaderSize, payloadLength) != expected) {
    return false;
  }

  view.type = static_cast<FrameType>(data[3]);
  view.sequence = readLe16(data + 6);
  view.payload = data + kFrameHeaderSize;
  view.length = payloadLength;
  return true;
}

void buildPcapGlobalHeader(uint8_t* out, size_t outCapacity, uint32_t snapLength) {
  if (out == nullptr || outCapacity < kPcapGlobalHeaderSize) {
    return;
  }
  writeLe32(out, 0xA1B2C3D4u);
  writeLe16(out + 4, 2);
  writeLe16(out + 6, 4);
  writeLe32(out + 8, 0);
  writeLe32(out + 12, 0);
  writeLe32(out + 16, snapLength);
  writeLe32(out + 20, kPcapLinkTypeIeee80211);
}

size_t buildPcapPacket(uint8_t* out, size_t outCapacity, const uint8_t* frame,
                       size_t frameLength, uint32_t tsSeconds, uint32_t tsMicros,
                       uint32_t originalLength) {
  if (out == nullptr || frame == nullptr || frameLength == 0) {
    return 0;
  }
  const size_t included = frameLength > 65535u ? 65535u : frameLength;
  if (outCapacity < kPcapRecordHeaderSize + included) {
    return 0;
  }

  writeLe32(out, tsSeconds);
  writeLe32(out + 4, tsMicros);
  writeLe32(out + 8, static_cast<uint32_t>(included));
  writeLe32(out + 12, originalLength == 0 ? static_cast<uint32_t>(frameLength)
                                           : originalLength);
  memcpy(out + kPcapRecordHeaderSize, frame, included);
  return kPcapRecordHeaderSize + included;
}

}
