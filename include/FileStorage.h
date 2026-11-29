#ifndef ERLHUB_FILE_STORAGE_H
#define ERLHUB_FILE_STORAGE_H

#include <cstdint>
#include <string>
#include <vector>

/*
 * [UNIT IV: Binary File Persistence]
 *
 * File layout:   [ FileHeader ][ record 0 ][ record 1 ] ... [ record n-1 ]
 *
 * Only plain fixed-size data is written (numbers and char arrays). A
 * std::string or a pointer must never be written directly, because it only
 * holds a memory address that is meaningless after the program ends.
 */
namespace ReliefOps {
namespace Storage {

const std::int32_t TRANSIT_LOG_MAGIC = 0x45524C31;    // "ERL1"
const std::int32_t MANIFEST_AUDIT_MAGIC = 0x45524C32;  // "ERL2"
const std::int32_t FORMAT_VERSION = 1;
const std::int32_t MAX_RECORDS = 1000000;

struct FileHeader {
    std::int32_t magic;        // identifies the type of file
    std::int32_t version;      // format version
    std::int32_t recordSize;   // size of one record in bytes
    std::int32_t recordCount;  // number of records that follow
};

struct TransitLogRecord {
    std::int32_t logId;
    std::int32_t requestId;
    std::int32_t vehicleId;
    std::int32_t depotId;
    std::int32_t priority;
    double distanceKm;
    double fuelUsed;
    double payloadKg;
    char status[16];  // DISPATCHED, REJECTED or OVERRIDE
    char vehicleName[32];
    char destination[32];
    char remark[112];
};

struct ManifestAuditRecord {
    std::int32_t auditId;
    std::int32_t requestId;
    std::int32_t vehicleId;
    std::int32_t cargoId;
    std::int32_t cargoType;
    std::int32_t quantity;
    double unitWeightKg;
    double totalWeightKg;
    char manifestId[16];
    char cargoName[32];
};

// Saving is atomic: the old file is replaced only after the new one is complete.
// All functions throw FileStorageException on failure.
void saveTransitLogs(const std::string& path, const std::vector<TransitLogRecord>& records);
void saveAuditRecords(const std::string& path, const std::vector<ManifestAuditRecord>& records);

// [UNIT I: Call by Reference] "records" is changed only if the whole file is valid.
void loadTransitLogs(const std::string& path, std::vector<TransitLogRecord>& records);
void loadAuditRecords(const std::string& path, std::vector<ManifestAuditRecord>& records);

}  // namespace Storage
}  // namespace ReliefOps

#endif  // ERLHUB_FILE_STORAGE_H
