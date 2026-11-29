#include "Reports.h"

#include <string>
#include <unordered_map>

#include "Manipulators.h"
#include "Utils.h"

namespace ReliefOps {
namespace App {

// [UNIT IV: User-defined manipulators used for every table]
using Manip::column;
using Manip::tableDivider;
using Utils::fitText;
using Utils::formatNumber;

void printDepotList(std::ostream& os, const std::vector<Inventory::DistributionDepot*>& depots) {
    os << tableDivider;
    os << column(7) << "ID" << column(24) << "Depot Name" << column(22) << "Location"
       << column(13) << "Used kg" << column(13) << "Capacity kg" << "Items" << '\n';
    os << tableDivider;
    if (depots.empty()) {
        os << "  (no depots)\n";
    }
    for (std::size_t i = 0; i < depots.size(); ++i) {
        const Inventory::DistributionDepot& depot = *depots[i];
        os << column(7) << depot.getDepotId()
           << column(24) << fitText(depot.getName(), 24)
           << column(22) << fitText(depot.getLocation(), 22)
           << column(13) << formatNumber(depot.getUsedCapacityKg())
           << column(13) << formatNumber(depot.getCapacityKg())
           << depot.getStock().size() << '\n';
    }
    os << tableDivider;
}

void printFleet(std::ostream& os, const std::vector<Logistics::ReliefVehicle*>& fleet) {
    os << tableDivider;
    os << column(7) << "ID" << column(18) << "Name" << column(25) << "Type"
       << column(10) << "Fuel L" << column(11) << "Max kg" << column(11) << "Load kg"
       << "Signal" << '\n';
    os << tableDivider;
    if (fleet.empty()) {
        os << "  (no vehicles)\n";
    }
    for (std::size_t i = 0; i < fleet.size(); ++i) {
        const Logistics::ReliefVehicle& vehicle = *fleet[i];
        os << column(7) << vehicle.getVehicleId()
           << column(18) << fitText(vehicle.getName(), 18)
           << column(25) << fitText(vehicle.getTypeName(), 25)  // virtual call
           << column(10) << formatNumber(vehicle.getFuelLevel())
           << column(11) << formatNumber(vehicle.getMaxPayloadKg())
           << column(11) << formatNumber(vehicle.getCurrentPayloadKg())
           << vehicle.getGPS().getSignalStrength() << "%\n";
    }
    os << tableDivider;
}

void printCorridors(std::ostream& os, const std::vector<Logistics::Corridor>& corridors) {
    os << tableDivider;
    os << column(5) << "No" << column(34) << "Destination / Corridor" << column(10) << "Damage"
       << column(10) << "Flooded" << column(10) << "Blocked" << "GPS" << '\n';
    os << tableDivider;
    for (std::size_t i = 0; i < corridors.size(); ++i) {
        const Logistics::Corridor& corridor = corridors[i];
        os << column(5) << (i + 1)
           << column(34) << fitText(corridor.name, 34)
           << column(10) << (std::to_string(corridor.damagePercent) + "%")
           << column(10) << (corridor.flooded ? "yes" : "no")
           << column(10) << (corridor.blocked ? "YES" : "no")
           << formatNumber(corridor.latitude, 2) << ", " << formatNumber(corridor.longitude, 2)
           << '\n';
    }
    os << tableDivider;
}

void printRequests(std::ostream& os, const std::vector<Logistics::DispatchRequest>& requests) {
    os << tableDivider;
    os << column(5) << "Req" << column(5) << "Pri" << column(8) << "Mode" << column(7) << "Depot"
       << column(24) << "Cargo" << column(6) << "Qty" << column(9) << "Kg" << "Destination"
       << '\n';
    os << tableDivider;
    if (requests.empty()) {
        os << "  (no pending requests)\n";
    }
    for (std::size_t i = 0; i < requests.size(); ++i) {
        const Logistics::DispatchRequest& request = requests[i];
        os << column(5) << request.requestId
           << column(5) << ("P" + std::to_string(request.priority))
           << column(8) << (request.medicalTriage ? "triage" : "volume")
           << column(7) << request.depotId
           << column(24) << fitText(request.cargo.getName(), 24)
           << column(6) << request.cargo.getQuantity()
           << column(9) << formatNumber(request.cargo.getTotalWeightKg())
           << fitText(request.route.name, 29) << '\n';
    }
    os << tableDivider;
}

void printMissions(std::ostream& os, const std::vector<Logistics::Mission>& missions) {
    os << tableDivider;
    os << column(9) << "Mission" << column(6) << "Pri" << column(34) << "Destination"
       << column(10) << "Km" << column(14) << "Status" << "Vehicle" << '\n';
    os << tableDivider;
    if (missions.empty()) {
        os << "  (no missions)\n";
    }
    for (std::size_t i = 0; i < missions.size(); ++i) {
        const Logistics::Mission& mission = missions[i];
        os << column(9) << mission.missionId
           << column(6) << ("P" + std::to_string(mission.priority))
           << column(34) << fitText(mission.destination, 34)
           << column(10) << formatNumber(mission.distanceKm)
           << column(14) << mission.status
           << (mission.vehicleId == 0 ? std::string("-") : std::to_string(mission.vehicleId))
           << '\n';
    }
    os << tableDivider;
}

void printTransitLogs(std::ostream& os, const std::vector<Storage::TransitLogRecord>& records) {
    os << tableDivider;
    os << column(5) << "Log" << column(5) << "Req" << column(12) << "Status" << column(17)
       << "Vehicle" << column(28) << "Destination" << column(8) << "Km" << column(8) << "Fuel L"
       << "Load kg" << '\n';
    os << tableDivider;
    if (records.empty()) {
        os << "  (no transit logs)\n";
    }
    for (std::size_t i = 0; i < records.size(); ++i) {
        const Storage::TransitLogRecord& record = records[i];
        os << column(5) << record.logId
           << column(5) << record.requestId
           << column(12) << record.status
           << column(17) << fitText(record.vehicleName, 17)
           << column(28) << fitText(record.destination, 28)
           << column(8) << formatNumber(record.distanceKm)
           << column(8) << formatNumber(record.fuelUsed)
           << formatNumber(record.payloadKg) << '\n';
    }
    os << tableDivider;
}

void printAuditRecords(std::ostream& os,
                       const std::vector<Storage::ManifestAuditRecord>& records) {
    os << tableDivider;
    os << column(7) << "Audit" << column(6) << "Req" << column(9) << "Vehicle" << column(12)
       << "Manifest" << column(8) << "Cargo" << column(28) << "Name" << column(9) << "Qty"
       << "Total kg" << '\n';
    os << tableDivider;
    if (records.empty()) {
        os << "  (no audit records)\n";
    }
    for (std::size_t i = 0; i < records.size(); ++i) {
        const Storage::ManifestAuditRecord& record = records[i];
        os << column(7) << record.auditId
           << column(6) << record.requestId
           << column(9) << record.vehicleId
           << column(12) << record.manifestId
           << column(8) << record.cargoId
           << column(28) << fitText(record.cargoName, 28)
           << column(9) << record.quantity
           << formatNumber(record.totalWeightKg) << '\n';
    }
    os << tableDivider;
}

void printCargoTotals(std::ostream& os, const Logistics::ReliefHub& hub) {
    // [UNIT IV: std::unordered_map and iterator]
    const std::unordered_map<std::string, int> totals = hub.getCargoTotals();
    os << tableDivider;
    os << column(40) << "Cargo (all depots)" << "Total units" << '\n';
    os << tableDivider;
    for (std::unordered_map<std::string, int>::const_iterator it = totals.begin();
         it != totals.end(); ++it) {
        os << column(40) << it->first << it->second << '\n';
    }
    os << tableDivider;
}

void printAnalytics(std::ostream& os, const Logistics::ReliefHub& hub) {
    int dispatched = 0;
    int onHold = 0;
    for (std::size_t i = 0; i < hub.getMissions().size(); ++i) {
        if (hub.getMissions()[i].status == "DISPATCHED") {
            ++dispatched;
        } else if (hub.getMissions()[i].status == "ON HOLD") {
            ++onHold;
        }
    }
    os << "\n--- Real-time Logistics Analytics ---\n";
    // [UNIT II: calling static member functions with ClassName::function()]
    os << "  Total dispatched tonnage    : "
       << formatNumber(Logistics::ReliefVehicle::getTotalDispatchedTonnage(), 3)
       << " metric tonnes\n";
    os << "  Total operational vehicles  : "
       << Logistics::ReliefVehicle::getTotalOperationalVehicles() << '\n';
    os << "  Depots                      : " << hub.getDepots().size() << '\n';
    os << "  Missions dispatched/on hold : " << dispatched << " / " << onHold << '\n';
    os << "  Requests waiting in queue   : " << hub.getPendingRequests().size() << '\n';
    os << "  Transit logs / audit records: " << hub.getTransitLogs().size() << " / "
       << hub.getAuditRecords().size() << '\n';
    printCargoTotals(os, hub);
    printFleet(os, hub.getFleet());
}

}  // namespace App
}  // namespace ReliefOps
