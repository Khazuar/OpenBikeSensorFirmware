#include "gpsbackup.h"

#include <cassert>

int main() {
  using Clock = GpsBackupClock;

  // Normal power on, GPS module slightly ahead or behind the ESP.
  assert(GpsBackup::evaluateClock(true, 2500, 2000, true, true) == Clock::RETAINED);
  assert(GpsBackup::evaluateClock(true, 1500, 2000, true, false) == Clock::LOST);
  assert(GpsBackup::evaluateClock(true, 5000, 2000, true, false) == Clock::LOST);

  // Only the ESP restarted, whatever the clock says.
  assert(GpsBackup::evaluateClock(true, 5001, 2000, true, true) == Clock::NOT_POWERED_OFF);
  assert(GpsBackup::evaluateClock(true, 3600000, 2000, true, false) == Clock::NOT_POWERED_OFF);

  // Missing answers must never be reported as a lost clock.
  assert(GpsBackup::evaluateClock(false, 0, 2000, true, false) == Clock::UNKNOWN);
  assert(GpsBackup::evaluateClock(true, 2000, 2000, false, false) == Clock::UNKNOWN);

  assert(GpsBackup::secondsOff(0, 1700000000, 30) == 0);
  assert(GpsBackup::secondsOff(1700000000, 1700003630, 30) == 3600);
  assert(GpsBackup::secondsOff(1700000000, 1700000010, 30) == 0);
  assert(GpsBackup::secondsOff(1700000000, 1600000000, 30) == 0);
}
