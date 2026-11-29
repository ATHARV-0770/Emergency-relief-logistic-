#include "ReliefVehicle.h"

#include <iostream>

#include "Exceptions.h"
#include "Utils.h"

namespace ReliefOps {
namespace Logistics {

// [UNIT II: Definition of static data members]
double ReliefVehicle::totalDispatchedTonnage_ = 0.0;
int ReliefVehicle::totalOperationalVehicles_ = 0;

ReliefVehicle::ReliefVehicle(int vehicleId, const std::string& name, double fuelLevel,
                             double maxPayloadKg)
    : vehicleId_(vehicleId),
      name_(),
      fuelLevel_(0.0),
      maxPayloadKg_(1.0),
      currentPayloadKg_(0.0),
      manifest_("MF-" + std::to_string(vehicleId), 4),  // [UNIT II: Dynamic Constructor used]
      gps_() {
    if (vehicleId <= 0 || vehicleId > MAX_ID) {
        throw ValidationException("vehicle id must be between 1 and " + std::to_string(MAX_ID));
    }
    setName(name);
    setFuelLevel(fuelLevel);
    setMaxPayloadKg(maxPayloadKg);
    ++totalOperationalVehicles_;  // counted only when construction succeeds
}

// [UNIT III: Virtual Destructor]
ReliefVehicle::~ReliefVehicle() {
    --totalOperationalVehicles_;
    std::cout << "    [dtor] ~ReliefVehicle       : " << name_ << " (base part, destroyed once)\n";
}

int ReliefVehicle::getVehicleId() const {
    return vehicleId_;
}

const std::string& ReliefVehicle::getName() const {
    return name_;
}

double ReliefVehicle::getFuelLevel() const {
    return fuelLevel_;
}

double ReliefVehicle::getMaxPayloadKg() const {
    return maxPayloadKg_;
}

double ReliefVehicle::getCurrentPayloadKg() const {
    return currentPayloadKg_;
}

const TransportVehicle& ReliefVehicle::getManifest() const {
    return manifest_;
}

GPSBeacon& ReliefVehicle::getGPS() {
    return gps_;
}

const GPSBeacon& ReliefVehicle::getGPS() const {
    return gps_;
}

void ReliefVehicle::setName(const std::string& name) {
    if (!Utils::isValidLabel(name, MAX_NAME_LENGTH)) {
        throw ValidationException("vehicle name must be 1-31 characters without '|'");
    }
    name_ = name;
}

void ReliefVehicle::setFuelLevel(double fuelLevel) {
    if (!(fuelLevel >= 0.0 && fuelLevel <= MAX_FUEL)) {
        throw ValidationException("fuel level must be between 0 and 10000 litres");
    }
    fuelLevel_ = fuelLevel;
}

void ReliefVehicle::setMaxPayloadKg(double maxPayloadKg) {
    if (!(maxPayloadKg > 0.0 && maxPayloadKg <= MAX_PAYLOAD_LIMIT_KG)) {
        throw ValidationException("maximum payload must be more than 0 and at most 100000 kg");
    }
    maxPayloadKg_ = maxPayloadKg;
}

void ReliefVehicle::refuel(double litres) {
    if (!(litres > 0.0)) {
        throw ValidationException("refuel amount must be above 0");
    }
    setFuelLevel(fuelLevel_ + litres);
}

void ReliefVehicle::checkPayload(double extraKg) const {
    const double total = currentPayloadKg_ + extraKg;
    if (total > maxPayloadKg_ + 1e-6) {
        throw CargoOverweightException(name_, total, maxPayloadKg_);  // [UNIT IV: throw]
    }
}

void ReliefVehicle::checkFuel(double requiredFuel) const {
    if (requiredFuel > fuelLevel_ + 1e-6) {
        throw FuelDepletionException(name_, requiredFuel, fuelLevel_);  // [UNIT IV: throw]
    }
}

void ReliefVehicle::consumeFuel(double litres) {
    if (!(litres >= 0.0)) {
        throw ValidationException("fuel used cannot be negative");
    }
    checkFuel(litres);
    fuelLevel_ -= litres;
    if (fuelLevel_ < 0.0) {
        fuelLevel_ = 0.0;
    }
}

void ReliefVehicle::loadCargo(const Inventory::ReliefCargo& cargo) {
    checkPayload(cargo.getTotalWeightKg());
    manifest_.addCargo(cargo);
    currentPayloadKg_ = manifest_.getTotalWeightKg();
}

void ReliefVehicle::unloadAll() {
    manifest_.clear();
    currentPayloadKg_ = 0.0;
}

void ReliefVehicle::activateLifeSupport() {
    // Ordinary vehicles carry no life support unit, so there is nothing to do.
}

void ReliefVehicle::printCommonDetails() const {
    std::cout << "[" << vehicleId_ << "] " << name_ << " - " << getTypeName() << '\n'
              << "      Fuel " << Utils::formatNumber(fuelLevel_) << " L ("
              << Utils::formatNumber(getFuelPerKm(), 2) << " L/km) | Payload "
              << Utils::formatNumber(currentPayloadKg_) << " / "
              << Utils::formatNumber(maxPayloadKg_) << " kg ("
              << Utils::formatNumber(
                     Utils::calcPayloadPercent(currentPayloadKg_, maxPayloadKg_))  // inline
              << "%)\n"
              << "      " << gps_.toString() << '\n';
}

// [UNIT II: Static Member Functions]
double ReliefVehicle::getTotalDispatchedTonnage() {
    return totalDispatchedTonnage_;
}

int ReliefVehicle::getTotalOperationalVehicles() {
    return totalOperationalVehicles_;
}

void ReliefVehicle::addDispatchedKg(double kg) {
    if (kg > 0.0) {
        totalDispatchedTonnage_ += Utils::kgToTonnes(kg);
    }
}

void ReliefVehicle::setTotalDispatchedTonnage(double tonnes) {
    totalDispatchedTonnage_ = tonnes > 0.0 ? tonnes : 0.0;
}

}  // namespace Logistics
}  // namespace ReliefOps
