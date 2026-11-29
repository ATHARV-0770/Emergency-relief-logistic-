#include "Vehicles.h"

#include <iostream>

#include "Exceptions.h"
#include "Utils.h"

namespace ReliefOps {
namespace Logistics {

// =============================== AerialTransport ===============================

AerialTransport::AerialTransport(int vehicleId, const std::string& name, double fuelLevel,
                                 double maxPayloadKg, Kind kind)
    : ReliefVehicle(vehicleId, name, fuelLevel, maxPayloadKg),
      kind_(kind),
      // The helicopter is medically equipped; the small quadcopter is not.
      lifeSupport_(kind == Kind::HELICOPTER ? 90 : 0, kind == Kind::HELICOPTER ? 12 : 0) {}

AerialTransport::~AerialTransport() {
    std::cout << "    [dtor] ~AerialTransport     : " << getName() << '\n';
}

std::string AerialTransport::getTypeName() const {
    return kind_ == Kind::HELICOPTER ? "Medical Helicopter" : "SAR Quadcopter";
}

double AerialTransport::getFuelPerKm() const {
    return kind_ == Kind::HELICOPTER ? HELICOPTER_FUEL_PER_KM : QUADCOPTER_FUEL_PER_KM;
}

bool AerialTransport::canTraverse(const Route&) const {
    return true;  // flies over damaged, flooded and blocked ground
}

double AerialTransport::evaluateRoute(const Route& route) const {  // [UNIT III: Overriding]
    return Utils::calcFuelNeeded(route.distanceKm, getFuelPerKm());
}

void AerialTransport::describe() const {
    printCommonDetails();
    std::cout << "      Flies over ground damage. " << lifeSupport_.toString() << '\n';
}

void AerialTransport::activateLifeSupport() {
    if (lifeSupport_.activate()) {
        std::cout << "      " << getName() << ": life support activated. "
                  << lifeSupport_.toString() << '\n';
        lifeSupport_.useMedKit();
        lifeSupport_.deactivate();
    }
}

const EmergencyLifeSupportUnit& AerialTransport::getLifeSupport() const {
    return lifeSupport_;
}

// =============================== GroundConvoy ===============================

GroundConvoy::GroundConvoy(int vehicleId, const std::string& name, double fuelLevel,
                           double maxPayloadKg, int axleCount)
    : ReliefVehicle(vehicleId, name, fuelLevel, maxPayloadKg), axleCount_(axleCount) {}

GroundConvoy::~GroundConvoy() {
    std::cout << "    [dtor] ~GroundConvoy        : " << getName() << '\n';
}

std::string GroundConvoy::getTypeName() const {
    return "Heavy All-Terrain Truck";
}

double GroundConvoy::getFuelPerKm() const {
    return FUEL_PER_KM;
}

bool GroundConvoy::canTraverse(const Route& route) const {
    return !route.blocked && !route.flooded && route.damagePercent < MAX_PASSABLE_DAMAGE;
}

double GroundConvoy::evaluateRoute(const Route& route) const {
    // 30% road damage means 30% more fuel.
    const double difficulty = 1.0 + route.damagePercent / 100.0;
    return Utils::calcFuelNeeded(route.distanceKm, getFuelPerKm(), difficulty);
}

void GroundConvoy::describe() const {
    printCommonDetails();
    std::cout << "      " << axleCount_ << "-axle ground vehicle; road damage raises fuel use.\n";
}

int GroundConvoy::getAxleCount() const {
    return axleCount_;
}

// =============================== AmphibiousCraft ===============================

AmphibiousCraft::AmphibiousCraft(int vehicleId, const std::string& name, double fuelLevel,
                                 double maxPayloadKg, double draftMetres)
    : ReliefVehicle(vehicleId, name, fuelLevel, maxPayloadKg), draftMetres_(draftMetres) {}

AmphibiousCraft::~AmphibiousCraft() {
    std::cout << "    [dtor] ~AmphibiousCraft     : " << getName() << '\n';
}

std::string AmphibiousCraft::getTypeName() const {
    return "Amphibious Boat";
}

double AmphibiousCraft::getFuelPerKm() const {
    return FUEL_PER_KM;
}

bool AmphibiousCraft::canTraverse(const Route& route) const {
    return route.flooded && !route.blocked;
}

double AmphibiousCraft::evaluateRoute(const Route& route) const {
    return Utils::calcFuelNeeded(route.distanceKm, getFuelPerKm());
}

void AmphibiousCraft::describe() const {
    printCommonDetails();
    std::cout << "      Needs flooded corridors; hull draft "
              << Utils::formatNumber(draftMetres_) << " m.\n";
}

double AmphibiousCraft::getDraftMetres() const {
    return draftMetres_;
}

// ======================== AmphibiousMobileMedicalUnit ========================

// [UNIT III: Virtual Base Initialisation]
// The most derived class calls ReliefVehicle(...) directly. The ReliefVehicle
// calls written inside GroundConvoy and AmphibiousCraft are skipped here.
AmphibiousMobileMedicalUnit::AmphibiousMobileMedicalUnit(int vehicleId, const std::string& name,
                                                         double fuelLevel, double maxPayloadKg)
    : ReliefVehicle(vehicleId, name, fuelLevel, maxPayloadKg),
      GroundConvoy(vehicleId, name, fuelLevel, maxPayloadKg, 4),
      AmphibiousCraft(vehicleId, name, fuelLevel, maxPayloadKg, 0.8),
      lifeSupport_(95, 20) {}

AmphibiousMobileMedicalUnit::~AmphibiousMobileMedicalUnit() {
    std::cout << "    [dtor] ~AmphibiousMobileMedicalUnit : " << getName() << '\n';
}

std::string AmphibiousMobileMedicalUnit::getTypeName() const {
    return "Amphibious Medical Unit";
}

double AmphibiousMobileMedicalUnit::getFuelPerKm() const {
    return HYBRID_FUEL_PER_KM;
}

bool AmphibiousMobileMedicalUnit::canTraverse(const Route& route) const {
    // Can use a route if EITHER parent's abilities allow it.
    // (The :: operator picks which parent's version to call.)
    return GroundConvoy::canTraverse(route) || AmphibiousCraft::canTraverse(route);
}

double AmphibiousMobileMedicalUnit::evaluateRoute(const Route& route) const {
    if (route.flooded) {
        return AmphibiousCraft::evaluateRoute(route);  // travels as a boat
    }
    return GroundConvoy::evaluateRoute(route);  // travels as a truck
}

void AmphibiousMobileMedicalUnit::describe() const {
    printCommonDetails();  // no ambiguity: only one ReliefVehicle sub-object
    std::cout << "      Hybrid: " << getAxleCount() << " axles + hull draft "
              << Utils::formatNumber(getDraftMetres()) << " m. " << lifeSupport_.toString()
              << '\n';
}

void AmphibiousMobileMedicalUnit::activateLifeSupport() {
    if (lifeSupport_.activate()) {
        std::cout << "      " << getName() << ": life support activated. "
                  << lifeSupport_.toString() << '\n';
        lifeSupport_.useMedKit();
        lifeSupport_.deactivate();
    }
}

const EmergencyLifeSupportUnit& AmphibiousMobileMedicalUnit::getLifeSupport() const {
    return lifeSupport_;
}

// =============================== Factory function ===============================

ReliefVehicle* makeVehicle(VehicleType type, int vehicleId, const std::string& name,
                           double fuelLevel, double maxPayloadKg) {
    switch (type) {  // [UNIT II: new - dynamic object creation]
        case VehicleType::HEAVY_TRUCK:
            return new GroundConvoy(vehicleId, name, fuelLevel, maxPayloadKg);
        case VehicleType::MEDICAL_HELICOPTER:
            return new AerialTransport(vehicleId, name, fuelLevel, maxPayloadKg,
                                       AerialTransport::Kind::HELICOPTER);
        case VehicleType::SAR_QUADCOPTER:
            return new AerialTransport(vehicleId, name, fuelLevel, maxPayloadKg,
                                       AerialTransport::Kind::QUADCOPTER);
        case VehicleType::AMPHIBIOUS_BOAT:
            return new AmphibiousCraft(vehicleId, name, fuelLevel, maxPayloadKg);
        case VehicleType::HYBRID_MEDICAL_UNIT:
            return new AmphibiousMobileMedicalUnit(vehicleId, name, fuelLevel, maxPayloadKg);
    }
    throw ValidationException("unknown vehicle type");
}

}  // namespace Logistics
}  // namespace ReliefOps
