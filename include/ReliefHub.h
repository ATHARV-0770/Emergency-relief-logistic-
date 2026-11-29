#ifndef ERLHUB_RELIEF_HUB_H
#define ERLHUB_RELIEF_HUB_H

#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

#include "Cargo.h"
#include "Depot.h"
#include "Dispatch.h"
#include "FileStorage.h"
#include "PriorityDispatchQueue.h"
#include "ReliefVehicle.h"
#include "Route.h"

namespace ReliefOps {
namespace Logistics {

/*
 * The control room: it owns all depots and vehicles, keeps the dispatch queue
 * and records what happens.
 *
 * It owns raw pointers (created with new), so its destructor deletes them and
 * copying is disabled to prevent "double delete".
 */
class ReliefHub {
public:
    ReliefHub();
    ~ReliefHub();
    ReliefHub(const ReliefHub&) = delete;
    ReliefHub& operator=(const ReliefHub&) = delete;

    void loadSampleData();

    // ---- Depots ----
    Inventory::DistributionDepot& createDepot(int depotId, const std::string& name,
                                              const std::string& location, double latitude,
                                              double longitude, double capacityKg);
    Inventory::DistributionDepot* findDepot(int depotId) const;  // nullptr if missing
    Inventory::DistributionDepot& getDepot(int depotId) const;   // throws if missing
    const std::vector<Inventory::DistributionDepot*>& getDepots() const;
    void restockDepot(int depotId, const Inventory::ReliefCargo& cargo);  // uses operator+=

    // ---- Vehicles ----
    void addVehicle(ReliefVehicle* vehicle);  // the hub takes ownership
    ReliefVehicle* findVehicle(int vehicleId) const;
    const std::vector<ReliefVehicle*>& getFleet() const;

    // ---- Corridors ----
    const std::vector<Corridor>& getCorridors() const;

    // ---- Requests and missions ----
    // "corridorIndex" starts at 0. Both functions return the new request id.
    int createVolumeRequest(int depotId, int corridorIndex, Inventory::CargoType type,
                            double volumeKg, int priority);
    int createTriageRequest(int depotId, int corridorIndex, Inventory::CargoType type,
                            int patientCount, int priority);
    Mission& getMission(int missionId);  // [UNIT I: Return by Reference]
    const std::vector<Mission>& getMissions() const;
    const std::vector<DispatchRequest>& getPendingRequests() const;

    // Sends one request with one vehicle. Throws a ReliefException if impossible.
    void dispatchWithVehicle(const DispatchRequest& request, ReliefVehicle& vehicle);

    // Takes the most urgent request and tries the vehicles one by one.
    // "handled" receives the request that was taken from the queue.
    bool processNextRequest(DispatchRequest& handled, std::ostream& out);
    bool processNextWithVehicle(int vehicleId, std::ostream& out);
    void processAllRequests(std::ostream& out);
    void returnToQueue(const DispatchRequest& request);
    void cancelRequest(int requestId);

    // ---- Records and analytics ----
    void recordOverride(const ReliefVehicle& vehicle, int depotId, double payloadKg,
                        const std::string& remark);
    // [UNIT IV: std::unordered_map] cargo name -> total units in all depots
    std::unordered_map<std::string, int> getCargoTotals() const;
    const std::vector<Storage::TransitLogRecord>& getTransitLogs() const;
    const std::vector<Storage::ManifestAuditRecord>& getAuditRecords() const;
    void saveRecords(const std::string& logFile, const std::string& auditFile) const;
    void loadRecords(const std::string& logFile, const std::string& auditFile);
    void clearRecords();

private:
    int addRequest(DispatchRequest& request);
    void addTransitLog(int requestId, const ReliefVehicle* vehicle, int depotId, int priority,
                       double distanceKm, double fuelUsed, double payloadKg,
                       const std::string& status, const std::string& destination,
                       const std::string& remark);

    std::vector<Inventory::DistributionDepot*> depots_;              // [UNIT IV: std::vector]
    std::unordered_map<int, Inventory::DistributionDepot*> depotIndex_;  // [UNIT IV: unordered_map]
    std::vector<ReliefVehicle*> fleet_;  // [UNIT III: base-class pointers]
    std::vector<Corridor> corridors_;
    PriorityDispatchQueue<DispatchRequest, UrgentMedicalFirst> queue_;  // [UNIT IV: template]
    std::vector<Mission> missions_;
    std::vector<Storage::TransitLogRecord> transitLogs_;
    std::vector<Storage::ManifestAuditRecord> auditRecords_;
};

}  // namespace Logistics
}  // namespace ReliefOps

#endif  // ERLHUB_RELIEF_HUB_H
