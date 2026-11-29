#ifndef ERLHUB_INCIDENT_COMMANDER_H
#define ERLHUB_INCIDENT_COMMANDER_H

#include <string>

#include "Cargo.h"
#include "Depot.h"
#include "ReliefVehicle.h"

namespace ReliefOps {
namespace Logistics {

/*
 * [UNIT I: Friend Class]
 *
 * ReliefCargo, DistributionDepot, TransportVehicle and ReliefVehicle each
 * declare "friend class IncidentCommander". So only this class may read and
 * change their private members, and it does so during a "critical triage
 * override" - for example to load a vehicle beyond its weight limit.
 */
class IncidentCommander {
public:
    explicit IncidentCommander(const std::string& name);

    const std::string& getName() const;
    int getOverrideCount() const;

    // [UNIT I: Function Overloading] four different emergency overrides

    // 1. Force cargo from a depot onto a vehicle, IGNORING the weight limit.
    //    Returns the cargo that was moved.
    Inventory::ReliefCargo emergencyOverride(Inventory::DistributionDepot& depot,
                                             ReliefVehicle& vehicle, int cargoId, int quantity);

    // 2. Force-reassign one cargo item from one vehicle to another.
    //    Returns the weight moved in kg.
    double emergencyOverride(ReliefVehicle& from, ReliefVehicle& to, int cargoId);

    // 3. Change the priority of an item stored in a depot.
    void emergencyOverride(Inventory::DistributionDepot& depot, int cargoId, int newPriority);

    // 4. Return everything on a vehicle to a depot. Returns the weight returned in kg.
    double emergencyOverride(ReliefVehicle& vehicle, Inventory::DistributionDepot& depot);

    // Reads private data directly and prints it.
    void printPrivateReport(const Inventory::DistributionDepot& depot,
                            const ReliefVehicle& vehicle) const;

private:
    std::string name_;
    int overrideCount_;
};

}  // namespace Logistics
}  // namespace ReliefOps

#endif  // ERLHUB_INCIDENT_COMMANDER_H
