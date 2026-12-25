#include "gpsbackup.h"
#include "nvsstore.h"

namespace {
// Not in the namespace of GpsRecoveryState, which gets erased with every fix.
constexpr char GPS_BACKUP_NAMESPACE[] = "obsgpsbackup";
constexpr char GPS_BACKUP_LAST_SEEN_KEY[] = "last_seen";
}

uint32_t GpsBackupState::loadLastSeen() {
  NvsStore store(GPS_BACKUP_NAMESPACE);
  return store.getU32(GPS_BACKUP_LAST_SEEN_KEY, 0);
}

bool GpsBackupState::saveLastSeen(uint32_t time) {
  NvsStore store(GPS_BACKUP_NAMESPACE, false);
  return store.setU32(GPS_BACKUP_LAST_SEEN_KEY, time) && store.commit();
}

bool GpsBackupState::clear() {
  NvsStore store(GPS_BACKUP_NAMESPACE, false);
  return store.eraseAll() && store.commit();
}
