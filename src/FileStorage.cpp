#include "FileStorage.h"

#include <filesystem>
#include <fstream>
#include <system_error>

#include "Exceptions.h"

namespace ReliefOps {
namespace Storage {

namespace {

namespace fs = std::filesystem;

// Replaces "target" with "temporary".
void replaceFile(const std::string& temporary, const std::string& target) {
    std::error_code error;
    fs::rename(temporary, target, error);  // [UNIT IV: Atomic File Update - rename]
    if (!error) {
        return;
    }

    // Some old MinGW libraries cannot rename over an existing file.
    // Fallback: keep the old file as a backup until the new one is in place.
    std::error_code ignored;
    if (fs::is_regular_file(target, ignored)) {
        const std::string backup = target + ".bak";
        fs::remove(backup, ignored);
        std::error_code backupError;
        fs::rename(target, backup, backupError);
        if (!backupError) {
            std::error_code secondError;
            fs::rename(temporary, target, secondError);
            if (!secondError) {
                fs::remove(backup, ignored);
                return;
            }
            fs::rename(backup, target, ignored);  // put the old file back
        }
    }
    fs::remove(temporary, ignored);
    throw FileStorageException("could not replace '" + target + "' (" + error.message() +
                               "); the old file was kept");
}

// [UNIT IV: Function Template] One save routine for both record types.
template <typename Record>
void saveRecords(const std::string& path, std::int32_t magic, const std::vector<Record>& records) {
    if (records.size() > static_cast<std::size_t>(MAX_RECORDS)) {
        throw FileStorageException("too many records to save");
    }
    const std::string temporary = path + ".tmp";  // [UNIT IV: Atomic update - step 1]

    FileHeader header;
    header.magic = magic;
    header.version = FORMAT_VERSION;
    header.recordSize = static_cast<std::int32_t>(sizeof(Record));
    header.recordCount = static_cast<std::int32_t>(records.size());

    // [UNIT IV: Binary Output with std::fstream]
    std::fstream out(temporary, std::ios::out | std::ios::binary | std::ios::trunc);
    if (!out) {
        throw FileStorageException("cannot create '" + temporary + "'; the old file was kept");
    }
    out.write(reinterpret_cast<const char*>(&header), sizeof(header));
    for (std::size_t i = 0; i < records.size(); ++i) {
        out.write(reinterpret_cast<const char*>(&records[i]), sizeof(Record));
    }
    out.flush();  // [UNIT IV: Atomic update - step 2: flush and close]
    const bool written = out.good();
    out.close();
    if (!written || out.fail()) {
        std::error_code ignored;
        fs::remove(temporary, ignored);
        throw FileStorageException("writing '" + temporary + "' failed; the old file was kept");
    }

    replaceFile(temporary, path);  // [UNIT IV: Atomic update - step 3]
}

// Makes sure a char array read from disk really ends with '\0'.
template <std::size_t N>
void terminate(char (&text)[N]) {
    text[N - 1] = '\0';
}

void sanitize(TransitLogRecord& record) {
    terminate(record.status);
    terminate(record.vehicleName);
    terminate(record.destination);
    terminate(record.remark);
}

void sanitize(ManifestAuditRecord& record) {
    terminate(record.manifestId);
    terminate(record.cargoName);
}

// [UNIT IV: Function Template] One load routine with full validation.
template <typename Record>
void loadRecords(const std::string& path, std::int32_t magic, std::vector<Record>& records) {
    // [UNIT IV: Binary Input with std::fstream]
    std::fstream in(path, std::ios::in | std::ios::binary);
    if (!in) {
        throw FileStorageException("cannot open '" + path + "'");
    }

    FileHeader header;
    if (!in.read(reinterpret_cast<char*>(&header), sizeof(header))) {
        throw FileStorageException("'" + path + "' is too short to contain a header");
    }
    if (header.magic != magic) {
        throw FileStorageException("'" + path + "' has the wrong magic number");
    }
    if (header.version != FORMAT_VERSION ||
        header.recordSize != static_cast<std::int32_t>(sizeof(Record))) {
        throw FileStorageException("'" + path + "' uses an unsupported format");
    }
    if (header.recordCount < 0 || header.recordCount > MAX_RECORDS) {
        throw FileStorageException("'" + path + "' has an invalid record count");
    }

    // The file size must match the record count exactly (detects half-written files).
    in.seekg(0, std::ios::end);
    const std::streamoff actualSize = in.tellg();
    const std::streamoff expectedSize =
        static_cast<std::streamoff>(sizeof(FileHeader)) +
        static_cast<std::streamoff>(header.recordCount) *
            static_cast<std::streamoff>(sizeof(Record));
    if (actualSize != expectedSize) {
        throw FileStorageException("'" + path + "' is truncated or damaged");
    }
    in.seekg(sizeof(FileHeader), std::ios::beg);

    std::vector<Record> loaded;
    for (std::int32_t i = 0; i < header.recordCount; ++i) {
        Record record;
        if (!in.read(reinterpret_cast<char*>(&record), sizeof(Record))) {
            throw FileStorageException("could not read all records from '" + path + "'");
        }
        sanitize(record);
        loaded.push_back(record);
    }
    records.swap(loaded);  // only now is the caller's data replaced
}

}  // namespace

void saveTransitLogs(const std::string& path, const std::vector<TransitLogRecord>& records) {
    saveRecords(path, TRANSIT_LOG_MAGIC, records);
}

void saveAuditRecords(const std::string& path, const std::vector<ManifestAuditRecord>& records) {
    saveRecords(path, MANIFEST_AUDIT_MAGIC, records);
}

void loadTransitLogs(const std::string& path, std::vector<TransitLogRecord>& records) {
    loadRecords(path, TRANSIT_LOG_MAGIC, records);
}

void loadAuditRecords(const std::string& path, std::vector<ManifestAuditRecord>& records) {
    loadRecords(path, MANIFEST_AUDIT_MAGIC, records);
}

}  // namespace Storage
}  // namespace ReliefOps
