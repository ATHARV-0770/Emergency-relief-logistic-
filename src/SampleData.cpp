// Built-in sample data: 3 depots, 4 cargo types, 6 vehicles, 5 corridors, 6 requests.
#include "ReliefHub.h"

#include "Vehicles.h"

namespace ReliefOps {
namespace Logistics {

namespace {

using Inventory::CargoType;
using Inventory::DistributionDepot;
using Inventory::ReliefCargo;

// Adds the four standard supplies to a depot using operator+=.
void stockDepot(DistributionDepot& depot, int rations, int medicine, int water, int blankets) {
    depot += ReliefCargo(201, "Family Ration Kit", CargoType::RATION_KIT, rations, 12.0, 3);
    depot += ReliefCargo(202, "Trauma Triage Medicine", CargoType::TRIAGE_MEDICINE, medicine, 2.5,
                         1);
    depot += ReliefCargo(203, "Clean Water Tank", CargoType::WATER_TANK, water, 200.0, 2);
    depot += ReliefCargo(204, "Thermal Blanket", CargoType::THERMAL_BLANKET, blankets, 1.5, 4);
}

}  // namespace

void ReliefHub::loadSampleData() {
    // ---- Depots ----
    stockDepot(createDepot(101, "Alpha Field Hub", "North-West Sector", 23.2500, 69.6700, 40000.0),
               1000, 100, 10, 600);
    stockDepot(createDepot(102, "Bravo Relief Depot", "Central Sector", 23.1100, 70.0300, 40000.0),
               400, 200, 40, 300);
    stockDepot(createDepot(103, "Charlie Medical Hub", "Eastern Sector", 23.3000, 70.3400, 40000.0),
               200, 500, 5, 200);

    // ---- Fleet: one of every type, plus a second truck ----
    addVehicle(makeVehicle(VehicleType::MEDICAL_HELICOPTER, 11, "Garuda-H1", 800.0, 3000.0));
    addVehicle(makeVehicle(VehicleType::SAR_QUADCOPTER, 12, "Netra-Q1", 60.0, 25.0));
    addVehicle(makeVehicle(VehicleType::HEAVY_TRUCK, 21, "Shakti-T1", 100.0, 8000.0));
    addVehicle(makeVehicle(VehicleType::HEAVY_TRUCK, 22, "Shakti-T2", 20.0, 8000.0));
    addVehicle(makeVehicle(VehicleType::AMPHIBIOUS_BOAT, 31, "JalRakshak-B1", 150.0, 2000.0));
    addVehicle(makeVehicle(VehicleType::HYBRID_MEDICAL_UNIT, 41, "Sanjeevani-AM1", 250.0, 4000.0));
    for (std::size_t i = 0; i < fleet_.size(); ++i) {
        fleet_[i]->getGPS().update(23.2500, 69.6700, 95);
    }

    // ---- Corridors: name, latitude, longitude, damage %, flooded, blocked ----
    corridors_.push_back(Corridor{"Rampur Village (highway)", 23.3800, 69.8000, 20, false, false});
    corridors_.push_back(Corridor{"Old Town (collapsed bridge)", 23.4500, 70.1000, 95, false, true});
    corridors_.push_back(Corridor{"Riverside Camp (flooded)", 23.2000, 70.2000, 40, true, false});
    corridors_.push_back(Corridor{"Hill School (cracked road)", 23.4000, 69.5500, 70, false, false});
    corridors_.push_back(Corridor{"Coastal Village (far south)", 21.9000, 69.1000, 30, false, false});

    // ---- Dispatch requests (corridor numbers here start at 0) ----
    createVolumeRequest(101, 0, CargoType::RATION_KIT, 1200.0, 3);    // #1
    createTriageRequest(103, 1, CargoType::TRIAGE_MEDICINE, 40, 1);   // #2 critical
    createVolumeRequest(102, 2, CargoType::WATER_TANK, 3000.0, 2);    // #3
    createTriageRequest(101, 3, CargoType::THERMAL_BLANKET, 150, 4);  // #4
    createTriageRequest(102, 2, CargoType::TRIAGE_MEDICINE, 4, 1);    // #5 critical
    createVolumeRequest(101, 4, CargoType::RATION_KIT, 6000.0, 5);    // #6 long distance
}

}  // namespace Logistics
}  // namespace ReliefOps
