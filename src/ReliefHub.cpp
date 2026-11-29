#include "ReliefHub.h"

#include <algorithm>
#include <cstring>

#include "Exceptions.h"
#include "Utils.h"

namespace ReliefOps {
namespace Logistics {

using Inventory::CargoType;
using Inventory::DistributionDepot;
using Inventory::ReliefCargo;
using Storage::ManifestAuditRecord;
using Storage::TransitLogRecord;

ReliefHub::ReliefHub()
    : depots_(),
      depotIndex_(),
      fleet_(),
      corridors_(),
      queue_(),
      missions_(),
      transitLogs_(),
      auditRecords_() {}

ReliefHub::~ReliefHub() {
    // [UNIT III: Fleet deallocation through base-class pointers]
    for (std::size_t i = 0; i < fleet_.size(); ++i) {
        std::cout << "  delete ReliefVehicle* -> " << fleet_[i]->getName() << '\n';
        delete fleet_[i];  // [UNIT III: virtual destructor runs the correct derived destructor]
        fleet_[i] = nullptr;
    }
    fleet_.clear();

    for (std::size_t i = 0; i < depots_.size(); ++i) {
        delete depots_[i];  // [UNIT II: delete]
        depots_[i] = nullptr;
    }
    depots_.clear();
    depotIndex_.clear();
}

// ------------------------------------ Depots ------------------------------------

DistributionDepot& ReliefHub::createDepot(int depotId, const std::string& name,
                                          const std::string& location, double latitude,
                                          double longitude, double capacityKg) {
    if (findDepot(depotId) != nullptr) {
        throw ValidationException("a depot with id " + std::to_string(depotId) + " already exists");
    }
    DistributionDepot* depot =
        new DistributionDepot(depotId, name, location, latitude, longitude, capacityKg);
    depots_.push_back(depot);
    depotIndex_[depotId] = depot;
    return *depot;  // [UNIT I: Return by Reference]
}

DistributionDepot* ReliefHub::findDepot(int depotId) const {
    // [UNIT IV: std::unordered_map lookup]
    std::unordered_map<int, DistributionDepot*>::const_iterator it = depotIndex_.find(depotId);
    return it == depotIndex_.end() ? nullptr : it->second;
}

DistributionDepot& ReliefHub::getDepot(int depotId) const {
    DistributionDepot* depot = findDepot(depotId);
    if (depot == nullptr) {
        throw ValidationException("no depot with id " + std::to_string(depotId));
    }
    return *depot;
}

const std::vector<DistributionDepot*>& ReliefHub::getDepots() const {
    return depots_;
}

void ReliefHub::restockDepot(int depotId, const ReliefCargo& cargo) {
    DistributionDepot& depot = getDepot(depotId);
    // One cargo id must mean the same item in every depot.
    for (std::size_t i = 0; i < depots_.size(); ++i) {
        const ReliefCargo* existing = depots_[i]->findCargo(cargo.getId());
        if (existing != nullptr && !(*existing == cargo)) {
            throw ValidationException("cargo id " + std::to_string(cargo.getId()) +
                                      " is already used for '" + existing->getName() +
                                      "' with a different type or unit weight");
        }
    }
    depot += cargo;  // [UNIT II: operator+= in use]
}

// ------------------------------------ Vehicles ------------------------------------

void ReliefHub::addVehicle(ReliefVehicle* vehicle) {
    if (vehicle == nullptr) {
        throw ValidationException("vehicle is missing");
    }
    if (findVehicle(vehicle->getVehicleId()) != nullptr) {
        const int duplicateId = vehicle->getVehicleId();
        delete vehicle;  // we own it, so we must free it before reporting the error
        throw ValidationException("a vehicle with id " + std::to_string(duplicateId) +
                                  " already exists");
    }
    fleet_.push_back(vehicle);
}

ReliefVehicle* ReliefHub::findVehicle(int vehicleId) const {
    for (std::size_t i = 0; i < fleet_.size(); ++i) {
        if (fleet_[i]->getVehicleId() == vehicleId) {
            return fleet_[i];
        }
    }
    return nullptr;
}

const std::vector<ReliefVehicle*>& ReliefHub::getFleet() const {
    return fleet_;
}

const std::vector<Corridor>& ReliefHub::getCorridors() const {
    return corridors_;
}

// ------------------------------------ Requests ------------------------------------

int ReliefHub::createVolumeRequest(int depotId, int corridorIndex, CargoType type, double volumeKg,
                                   int priority) {
    DistributionDepot& depot = getDepot(depotId);
    if (corridorIndex < 0 || corridorIndex >= static_cast<int>(corridors_.size())) {
        throw ValidationException("unknown corridor number");
    }
    DispatchRequest request;
    request.depotId = depotId;
    request.medicalTriage = false;
    request.patientCount = 0;
    request.cargo = allocateSupplies(depot, type, volumeKg);  // [UNIT I: overload (a)]
    request.cargo.setPriority(priority);
    request.priority = priority;
    request.route =
        makeRoute(depot.getLatitude(), depot.getLongitude(), corridors_[corridorIndex]);
    return addRequest(request);
}

int ReliefHub::createTriageRequest(int depotId, int corridorIndex, CargoType type, int patientCount,
                                   int priority) {
    DistributionDepot& depot = getDepot(depotId);
    if (corridorIndex < 0 || corridorIndex >= static_cast<int>(corridors_.size())) {
        throw ValidationException("unknown corridor number");
    }
    DispatchRequest request;
    request.depotId = depotId;
    request.medicalTriage = true;
    request.patientCount = patientCount;
    request.cargo = allocateSupplies(depot, type, patientCount, priority);  // [UNIT I: overload (b)]
    request.priority = priority;
    request.route =
        makeRoute(depot.getLatitude(), depot.getLongitude(), corridors_[corridorIndex]);
    return addRequest(request);
}

int ReliefHub::addRequest(DispatchRequest& request) {
    request.requestId = static_cast<int>(missions_.size()) + 1;
    request.arrivalOrder = request.requestId;

    Mission mission;
    mission.missionId = request.requestId;
    mission.priority = request.priority;
    mission.destination = request.route.name;
    mission.status = "PENDING";
    mission.vehicleId = 0;
    mission.distanceKm = request.route.distanceKm;

    missions_.push_back(mission);
    queue_.push(request);
    return request.requestId;
}

Mission& ReliefHub::getMission(int missionId) {  // [UNIT I: Return by Reference]
    for (std::size_t i = 0; i < missions_.size(); ++i) {
        if (missions_[i].missionId == missionId) {
            return missions_[i];
        }
    }
    throw ValidationException("no mission with id " + std::to_string(missionId));
}

const std::vector<Mission>& ReliefHub::getMissions() const {
    return missions_;
}

const std::vector<DispatchRequest>& ReliefHub::getPendingRequests() const {
    return queue_.items();
}

// ------------------------------------ Dispatch ------------------------------------

void ReliefHub::dispatchWithVehicle(const DispatchRequest& request, ReliefVehicle& vehicle) {
    DistributionDepot& depot = getDepot(request.depotId);

    // All checks happen BEFORE anything is changed.
    const double fuelNeeded = checkMissionFeasibility(vehicle, request.cargo, request.route);

    depot -= request.cargo;  // [UNIT II: operator-= deducts stock on departure]
    try {
        vehicle.loadCargo(request.cargo);
    } catch (...) {
        depot += request.cargo;  // [UNIT IV: Exception Safety] undo the deduction
        throw;                   // pass the same exception on
    }
    vehicle.consumeFuel(fuelNeeded);
    vehicle.getGPS().update(request.route.destinationLatitude, request.route.destinationLongitude,
                            100 - request.route.damagePercent / 2);
    if (request.medicalTriage) {
        vehicle.activateLifeSupport();  // [UNIT III: virtual call]
    }

    // Manifest audit: one record for every item on board.
    const TransportVehicle& manifest = vehicle.getManifest();
    for (int i = 0; i < manifest.getManifestSize(); ++i) {
        const ReliefCargo& item = manifest.getItem(i);
        ManifestAuditRecord record;
        std::memset(&record, 0, sizeof(record));  // no random bytes go into the file
        record.auditId = static_cast<std::int32_t>(auditRecords_.size()) + 1;
        record.requestId = request.requestId;
        record.vehicleId = vehicle.getVehicleId();
        record.cargoId = item.getId();
        record.cargoType = static_cast<std::int32_t>(item.getType());
        record.quantity = item.getQuantity();
        record.unitWeightKg = item.getUnitWeightKg();
        record.totalWeightKg = item.getTotalWeightKg();
        Utils::copyText(record.manifestId, sizeof(record.manifestId), manifest.getManifestId());
        Utils::copyText(record.cargoName, sizeof(record.cargoName), item.getName());
        auditRecords_.push_back(record);
    }

    const double payload = vehicle.getCurrentPayloadKg();
    addTransitLog(request.requestId, &vehicle, request.depotId, request.priority,
                  request.route.distanceKm, fuelNeeded, payload, "DISPATCHED", request.route.name,
                  "delivered");
    ReliefVehicle::addDispatchedKg(payload);  // [UNIT II: static analytics]
    updateMissionStatus(getMission(request.requestId), "DISPATCHED", vehicle.getVehicleId());

    vehicle.unloadAll();  // cargo handed over at the destination
}

bool ReliefHub::processNextRequest(DispatchRequest& handled, std::ostream& out) {
    if (queue_.empty()) {
        out << "The dispatch queue is empty.\n";
        return false;
    }
    handled = queue_.pop();  // most urgent first

    out << "\nRequest #" << handled.requestId << " [P" << handled.priority << ", "
        << (handled.medicalTriage ? "medical triage" : "volume") << "] "
        << handled.cargo.getQuantity() << " x " << handled.cargo.getName() << " ("
        << Utils::formatNumber(handled.cargo.getTotalWeightKg()) << " kg) -> "
        << handled.route.name << ", " << Utils::formatNumber(handled.route.distanceKm) << " km\n";

    std::vector<ReliefVehicle*> candidates = fleet_;  // copies the pointers only
    std::sort(candidates.begin(), candidates.end(), EconomicalVehicleFirst());  // [UNIT IV]

    std::string lastProblem = "the fleet is empty";
    for (std::size_t i = 0; i < candidates.size(); ++i) {
        ReliefVehicle& vehicle = *candidates[i];
        try {  // [UNIT IV: try / catch]
            dispatchWithVehicle(handled, vehicle);
            out << "  DISPATCHED with " << vehicle.getName() << " (" << vehicle.getTypeName()
                << "), fuel left " << Utils::formatNumber(vehicle.getFuelLevel()) << " L\n";
            return true;
        } catch (const InsufficientStockException& e) {
            // A depot problem: trying another vehicle cannot help.
            out << "  STOCK  : " << e.what() << '\n';
            lastProblem = e.what();
            break;
        } catch (const ReliefException& e) {  // [UNIT IV: catch by base-class reference]
            out << "  skip " << vehicle.getName() << " -> [" << e.typeName() << "] " << e.what()
                << '\n';
            lastProblem = e.what();
        }
    }

    out << "  Request #" << handled.requestId << " could not be dispatched.\n";
    addTransitLog(handled.requestId, nullptr, handled.depotId, handled.priority,
                  handled.route.distanceKm, 0.0, 0.0, "REJECTED", handled.route.name, lastProblem);
    updateMissionStatus(getMission(handled.requestId), "ON HOLD", 0);
    return false;
}

bool ReliefHub::processNextWithVehicle(int vehicleId, std::ostream& out) {
    if (queue_.empty()) {
        out << "The dispatch queue is empty.\n";
        return false;
    }
    ReliefVehicle* vehicle = findVehicle(vehicleId);
    if (vehicle == nullptr) {
        throw ValidationException("no vehicle with id " + std::to_string(vehicleId));
    }
    const DispatchRequest request = queue_.peek();
    try {
        dispatchWithVehicle(request, *vehicle);
    } catch (const ReliefException& e) {  // [UNIT IV: catch by base-class reference]
        out << "  Request #" << request.requestId << " NOT dispatched -> [" << e.typeName() << "] "
            << e.what() << "\n  The request stays in the queue.\n";
        return false;
    }
    queue_.pop();
    out << "  Request #" << request.requestId << " DISPATCHED with " << vehicle->getName() << '\n';
    return true;
}

void ReliefHub::processAllRequests(std::ostream& out) {
    if (queue_.empty()) {
        out << "The dispatch queue is empty.\n";
        return;
    }
    std::vector<DispatchRequest> held;
    int dispatched = 0;
    while (!queue_.empty()) {
        DispatchRequest handled;
        if (processNextRequest(handled, out)) {
            ++dispatched;
        } else {
            held.push_back(handled);
        }
    }
    // Failed requests wait in the queue for restocking or refuelling.
    for (std::size_t i = 0; i < held.size(); ++i) {
        queue_.push(held[i]);
    }
    out << "\nSummary: " << dispatched << " dispatched, " << held.size() << " kept on hold.\n";
}

void ReliefHub::returnToQueue(const DispatchRequest& request) {
    queue_.push(request);
}

void ReliefHub::cancelRequest(int requestId) {
    updateMissionStatus(getMission(requestId), "CANCELLED", 0);
}

// ------------------------------------ Records ------------------------------------

void ReliefHub::addTransitLog(int requestId, const ReliefVehicle* vehicle, int depotId,
                              int priority, double distanceKm, double fuelUsed, double payloadKg,
                              const std::string& status, const std::string& destination,
                              const std::string& remark) {
    TransitLogRecord record;
    std::memset(&record, 0, sizeof(record));
    record.logId = static_cast<std::int32_t>(transitLogs_.size()) + 1;
    record.requestId = requestId;
    record.vehicleId = vehicle != nullptr ? vehicle->getVehicleId() : 0;
    record.depotId = depotId;
    record.priority = priority;
    record.distanceKm = distanceKm;
    record.fuelUsed = fuelUsed;
    record.payloadKg = payloadKg;
    Utils::copyText(record.status, sizeof(record.status), status);
    Utils::copyText(record.vehicleName, sizeof(record.vehicleName),
                    vehicle != nullptr ? vehicle->getName() : "(none)");
    Utils::copyText(record.destination, sizeof(record.destination), destination);
    Utils::copyText(record.remark, sizeof(record.remark), remark);
    transitLogs_.push_back(record);
}

void ReliefHub::recordOverride(const ReliefVehicle& vehicle, int depotId, double payloadKg,
                               const std::string& remark) {
    addTransitLog(0, &vehicle, depotId, 1, 0.0, 0.0, payloadKg, "OVERRIDE", "-", remark);
}

std::unordered_map<std::string, int> ReliefHub::getCargoTotals() const {
    std::unordered_map<std::string, int> totals;  // [UNIT IV: std::unordered_map]
    for (std::size_t i = 0; i < depots_.size(); ++i) {
        const std::vector<ReliefCargo>& stock = depots_[i]->getStock();
        for (std::size_t j = 0; j < stock.size(); ++j) {
            totals[stock[j].getName()] += stock[j].getQuantity();
        }
    }
    return totals;
}

const std::vector<TransitLogRecord>& ReliefHub::getTransitLogs() const {
    return transitLogs_;
}

const std::vector<ManifestAuditRecord>& ReliefHub::getAuditRecords() const {
    return auditRecords_;
}

void ReliefHub::saveRecords(const std::string& logFile, const std::string& auditFile) const {
    Storage::saveTransitLogs(logFile, transitLogs_);
    Storage::saveAuditRecords(auditFile, auditRecords_);
}

void ReliefHub::loadRecords(const std::string& logFile, const std::string& auditFile) {
    // Load into temporary lists first: if either file is bad, nothing changes.
    std::vector<TransitLogRecord> logs;
    std::vector<ManifestAuditRecord> audits;
    Storage::loadTransitLogs(logFile, logs);
    Storage::loadAuditRecords(auditFile, audits);
    transitLogs_.swap(logs);
    auditRecords_.swap(audits);

    // Rebuild the tonnage analytics from the restored history.
    double dispatchedKg = 0.0;
    for (std::size_t i = 0; i < transitLogs_.size(); ++i) {
        if (std::string(transitLogs_[i].status) == "DISPATCHED") {
            dispatchedKg += transitLogs_[i].payloadKg;
        }
    }
    ReliefVehicle::setTotalDispatchedTonnage(Utils::kgToTonnes(dispatchedKg));
}

void ReliefHub::clearRecords() {
    transitLogs_.clear();
    auditRecords_.clear();
}

}  // namespace Logistics
}  // namespace ReliefOps
