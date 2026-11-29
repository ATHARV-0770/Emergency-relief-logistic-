#ifndef ERLHUB_DISPATCH_H
#define ERLHUB_DISPATCH_H

#include <string>

#include "Cargo.h"
#include "Depot.h"
#include "ReliefVehicle.h"
#include "Route.h"

namespace ReliefOps {
namespace Logistics {

// A job waiting in the priority queue.
struct DispatchRequest {
    int requestId = 0;
    int arrivalOrder = 0;  // smaller number = arrived earlier
    int depotId = 0;
    int priority = 5;  // 1 (critical) .. 5 (routine)
    bool medicalTriage = false;
    int patientCount = 0;  // used only for medical triage requests
    Inventory::ReliefCargo cargo;
    Route route;
};

// Tracks what happened to a request.
struct Mission {
    int missionId = 0;
    int priority = 5;
    std::string destination;
    std::string status;  // PENDING, DISPATCHED, ON HOLD, CANCELLED ...
    int vehicleId = 0;   // 0 = no vehicle yet
    double distanceKm = 0.0;
};

// [UNIT IV: Functor] Most urgent triage first; equal priority = first come, first served.
struct UrgentMedicalFirst {
    bool operator()(const DispatchRequest& a, const DispatchRequest& b) const {
        if (a.priority != b.priority) {
            return a.priority < b.priority;
        }
        return a.arrivalOrder < b.arrivalOrder;
    }
};

// [UNIT IV: Functor] Vehicles that burn less fuel per km are tried first.
struct EconomicalVehicleFirst {
    bool operator()(const ReliefVehicle* a, const ReliefVehicle* b) const {
        if (a->getFuelPerKm() != b->getFuelPerKm()) {
            return a->getFuelPerKm() < b->getFuelPerKm();
        }
        return a->getVehicleId() < b->getVehicleId();
    }
};

// [UNIT I: Function Overloading]  (a) volume-based payload
Inventory::ReliefCargo allocateSupplies(Inventory::DistributionDepot& depot,
                                        Inventory::CargoType type, double volumeKg);

// [UNIT I: Function Overloading]  (b) priority emergency medical triage
Inventory::ReliefCargo allocateSupplies(Inventory::DistributionDepot& depot,
                                        Inventory::CargoType type, int patientCount,
                                        int triagePriority);

// [UNIT I: Call by Reference] Updates the caller's mission object.
void updateMissionStatus(Mission& mission, const std::string& status, int vehicleId);

// Checks route, weight and fuel. Returns the fuel needed.
// Throws DamagedCorridorException, CargoOverweightException or FuelDepletionException.
double checkMissionFeasibility(const ReliefVehicle& vehicle, const Inventory::ReliefCargo& cargo,
                               const Route& route);

}  // namespace Logistics
}  // namespace ReliefOps

#endif  // ERLHUB_DISPATCH_H
