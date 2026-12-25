#include "gpsbackup.h"

GpsBackupClock GpsBackup::evaluateClock(bool uptimeKnown, uint32_t gpsUptimeMs, uint32_t espUptimeMs,
                                        bool timeReplied, bool timeValid) {
  if (!uptimeKnown || !timeReplied) {
    return GpsBackupClock::UNKNOWN;
  }
  if (gpsUptimeMs > espUptimeMs && gpsUptimeMs - espUptimeMs > UPTIME_TOLERANCE_MS) {
    return GpsBackupClock::NOT_POWERED_OFF;
  }
  return timeValid ? GpsBackupClock::RETAINED : GpsBackupClock::LOST;
}

uint32_t GpsBackup::secondsOff(uint32_t lastSeen, uint32_t now, uint32_t espUptimeS) {
  if (lastSeen == 0 || now < lastSeen || now - lastSeen < espUptimeS) {
    return 0;
  }
  return now - lastSeen - espUptimeS;
}
