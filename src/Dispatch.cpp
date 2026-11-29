#include "Dispatch.h"

#include <cmath>

#include "Exceptions.h"

namespace ReliefOps {
namespace Logistics {

using Inventory::CargoType;
using Inventory::DistributionDepot;
using Inventory::ReliefCargo;

namespace {

const int MAX_PATIENTS = 100000;

// Basic relief standard: units needed for a number of patients.
int unitsForPatients(CargoType type, int patientCount) {
    switch (type) {
        case CargoType::RATION_KIT:
            return patientCount;
        case CargoType::TRIAGE_MEDICINE:
            return patientCount * 2;
        case CargoType::WATER_TANK:
            return (patientCount + 49) / 50;  // one tank serves 50 people
        case CargoType::THERMAL_BLANKET:
            return patientCount * 2;
    }
    return patientCount;
}

}  // namespace

// [UNIT I: Function Overloading - version (a): by weight/volume]
ReliefCargo allocateSupplies(DistributionDepot& depot, CargoType type, double volumeKg) {
    if (!(volumeKg > 0.0)) {
        throw ValidationException("requested volume must be above 0 kg");
    }
    // [UNIT I: Return by Reference in use] no copy of the stock item is made here
    const ReliefCargo& stock = depot.getStockRef(type);

    const double units = std::floor(volumeKg / stock.getUnitWeightKg() + 1e-9);
    if (units < 1.0) {
        throw ValidationException("requested volume is smaller than one unit of " +
                                  stock.getName());
    }
    if (units > ReliefCargo::MAX_QUANTITY) {
        throw ValidationException("requested volume is too large");
    }
    ReliefCargo allocation = stock;
    allocation.setQuantity(static_cast<int>(units));
    return allocation;
}

// [UNIT I: Function Overloading - version (b): by medical triage]
ReliefCargo allocateSupplies(DistributionDepot& depot, CargoType type, int patientCount,
                             int triagePriority) {
    if (patientCount <= 0 || patientCount > MAX_PATIENTS) {
        throw ValidationException("patient count must be between 1 and 100000");
    }
    const ReliefCargo& stock = depot.getStockRef(type);

    int units = unitsForPatients(type, patientCount);
    if (triagePriority == ReliefCargo::MIN_PRIORITY) {
        units += (units + 4) / 5;  // critical cases get a 20% reserve (rounded up)
    }
    ReliefCargo allocation = stock;
    allocation.setQuantity(units);
    allocation.setPriority(triagePriority);  // validates 1..5
    return allocation;
}

void updateMissionStatus(Mission& mission, const std::string& status, int vehicleId) {
    mission.status = status;  // changes the caller's object: [UNIT I: Call by Reference]
    mission.vehicleId = vehicleId;
}

double checkMissionFeasibility(const ReliefVehicle& vehicle, const ReliefCargo& cargo,
                               const Route& route) {
    // 1. Can this kind of vehicle use the corridor at all?
    if (!vehicle.canTraverse(route)) {  // [UNIT III: Runtime Polymorphism]
        throw DamagedCorridorException(  // [UNIT IV: throw]
            route.name, route.damagePercent,
            vehicle.getTypeName() + " cannot pass (" + describeCondition(route) + ")");
    }
    // 2. Is the load within the weight limit?
    vehicle.checkPayload(cargo.getTotalWeightKg());
    // 3. Is there enough fuel for the distance?
    const double fuelNeeded = vehicle.evaluateRoute(route);  // [UNIT III: virtual call]
    vehicle.checkFuel(fuelNeeded);
    return fuelNeeded;
}

}  // namespace Logistics
}  // namespace ReliefOps
