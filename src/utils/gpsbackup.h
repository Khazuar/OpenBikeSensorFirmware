#ifndef OBS_GPSBACKUP_H
#define OBS_GPSBACKUP_H

#include <cstdint>

/* What happened to the clock of the GPS module while the OBS was off. Its RTC
 * is only kept running by the backup supply (battery) of the module. */
enum class GpsBackupClock : uint8_t {
  UNKNOWN,         // module did not answer (completely)
  NOT_POWERED_OFF, // only the ESP restarted, says nothing about the backup supply
  RETAINED,
  LOST,
};

/* Pure decision logic, kept free of Arduino dependencies for the host tests. */
class GpsBackup {
  public:
    /* Both start with the same supply, tolerate the differing boot times. */
    static constexpr uint32_t UPTIME_TOLERANCE_MS = 3000;

    static GpsBackupClock evaluateClock(bool uptimeKnown, uint32_t gpsUptimeMs, uint32_t espUptimeMs,
                                        bool timeReplied, bool timeValid);

    /* Seconds between the last known GPS time and the start of the OBS,
     * 0 if unknown. All times but the uptime in unix time. */
    static uint32_t secondsOff(uint32_t lastSeen, uint32_t now, uint32_t espUptimeS);
};

/* Persists the last GPS time seen in NVS. */
class GpsBackupState {
  public:
    /* 0 if there is none. */
    static uint32_t loadLastSeen();
    static bool saveLastSeen(uint32_t time);
    static bool clear();
};

#endif
