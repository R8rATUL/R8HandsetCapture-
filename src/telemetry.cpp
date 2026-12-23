#include "telemetry.h"

#include <stdio.h>

#include "capabilities.h"
#include "config.h"
#include "scanner.h"
#include "state_machine.h"
#include "transport.h"

Telemetry::Telemetry()
    : intervalMs_(capcfg::TELEMETRY_INTERVAL_MS), lastMs_(0), started_(false) {}

void Telemetry::begin(uint32_t intervalMs) {
  intervalMs_ = intervalMs == 0 ? capcfg::TELEMETRY_INTERVAL_MS : intervalMs;
  lastMs_ = 0;
  started_ = false;
}

void Telemetry::setInterval(uint32_t intervalMs) {
  intervalMs_ = intervalMs == 0 ? capcfg::TELEMETRY_INTERVAL_MS : intervalMs;
}

uint32_t Telemetry::interval() const { return intervalMs_; }

void Telemetry::update(uint32_t nowMs, const StateMachine& stateMachine,
                       const Scanner& scanner, Transport& transport, bool force) {
  if (!started_ || force || (nowMs - lastMs_) >= intervalMs_) {
    started_ = true;
    lastMs_ = nowMs;
    sendStatusJson(nowMs, stateMachine, scanner, transport);
    sendStatusText(nowMs, stateMachine, scanner, transport);
  }
}

bool Telemetry::sendStatusJson(uint32_t nowMs, const StateMachine& stateMachine,
                               const Scanner& scanner, Transport& transport) {
  const ScannerStats& stats = scanner.stats();
  char buffer[384];
  const int written = snprintf(
      buffer, sizeof(buffer),
      "{\"fw\":\"handshake-capture\",\"platform\":\"%s\",\"state\":\"%s\","
      "\"running\":%s,\"channel\":%u,\"frames\":%lu,\"management\":%lu,"
      "\"data\":%lu,\"eapol\":%lu,\"dropped\":%lu,\"uptime_ms\":%lu}\n",
      CAP_PLATFORM_NAME, stateMachine.stateName(),
      scanner.isRunning() ? "true" : "false", static_cast<unsigned>(scanner.channel()),
      static_cast<unsigned long>(stats.frames),
      static_cast<unsigned long>(stats.management), static_cast<unsigned long>(stats.data),
      static_cast<unsigned long>(stats.eapol), static_cast<unsigned long>(stats.dropped),
      static_cast<unsigned long>(nowMs));
  if (written <= 0) {
    return false;
  }
  return transport.sendStatusJson(buffer);
}

bool Telemetry::sendStatusText(uint32_t nowMs, const StateMachine& stateMachine,
                               const Scanner& scanner, Transport& transport) {
  const ScannerStats& stats = scanner.stats();
  char buffer[256];
  const int written = snprintf(
      buffer, sizeof(buffer),
      "cap platform=%s state=%s run=%u ch=%u frames=%lu mgmt=%lu data=%lu "
      "eapol=%lu drop=%lu up=%lums\n",
      CAP_PLATFORM_NAME, stateMachine.stateName(), scanner.isRunning() ? 1u : 0u,
      static_cast<unsigned>(scanner.channel()),
      static_cast<unsigned long>(stats.frames),
      static_cast<unsigned long>(stats.management), static_cast<unsigned long>(stats.data),
      static_cast<unsigned long>(stats.eapol), static_cast<unsigned long>(stats.dropped),
      static_cast<unsigned long>(nowMs));
  if (written <= 0) {
    return false;
  }
  return transport.sendStatusText(buffer);
}
