#include "Components.h"

#include "Exceptions.h"
#include "Utils.h"

namespace ReliefOps {
namespace Logistics {

// ---------------- GPSBeacon ----------------

GPSBeacon::GPSBeacon() : latitude_(0.0), longitude_(0.0), signalStrength_(0) {}

GPSBeacon::GPSBeacon(double latitude, double longitude, int signalStrength)
    : latitude_(0.0), longitude_(0.0), signalStrength_(0) {
    update(latitude, longitude, signalStrength);
}

void GPSBeacon::update(double latitude, double longitude, int signalStrength) {
    if (!(latitude >= -90.0 && latitude <= 90.0 && longitude >= -180.0 && longitude <= 180.0)) {
        throw ValidationException("GPS position is outside the valid range");
    }
    if (signalStrength < 0 || signalStrength > 100) {
        throw ValidationException("signal strength must be 0-100");
    }
    latitude_ = latitude;
    longitude_ = longitude;
    signalStrength_ = signalStrength;
}

double GPSBeacon::getLatitude() const {
    return latitude_;
}

double GPSBeacon::getLongitude() const {
    return longitude_;
}

int GPSBeacon::getSignalStrength() const {
    return signalStrength_;
}

std::string GPSBeacon::toString() const {
    return "GPS(" + Utils::formatNumber(latitude_, 4) + ", " +
           Utils::formatNumber(longitude_, 4) + ") signal " + std::to_string(signalStrength_) + "%";
}

// ---------------- EmergencyLifeSupportUnit ----------------

EmergencyLifeSupportUnit::EmergencyLifeSupportUnit()
    : oxygenLevel_(0), medKits_(0), active_(false) {}

EmergencyLifeSupportUnit::EmergencyLifeSupportUnit(int oxygenLevel, int medKits)
    : oxygenLevel_(oxygenLevel), medKits_(medKits), active_(false) {
    if (oxygenLevel < 0 || oxygenLevel > 100 || medKits < 0) {
        throw ValidationException("life support needs oxygen 0-100 and medKits of 0 or more");
    }
}

bool EmergencyLifeSupportUnit::check() const {
    return oxygenLevel_ >= MIN_OXYGEN_TO_OPERATE && medKits_ > 0;
}

bool EmergencyLifeSupportUnit::activate() {
    active_ = check();
    return active_;
}

bool EmergencyLifeSupportUnit::useMedKit() {
    if (!active_ || medKits_ <= 0) {
        return false;
    }
    --medKits_;
    oxygenLevel_ = oxygenLevel_ >= 5 ? oxygenLevel_ - 5 : 0;
    if (!check()) {
        active_ = false;
    }
    return true;
}

void EmergencyLifeSupportUnit::deactivate() {
    active_ = false;
}

int EmergencyLifeSupportUnit::getOxygenLevel() const {
    return oxygenLevel_;
}

int EmergencyLifeSupportUnit::getMedKits() const {
    return medKits_;
}

bool EmergencyLifeSupportUnit::isActive() const {
    return active_;
}

std::string EmergencyLifeSupportUnit::toString() const {
    return "LifeSupport(O2 " + std::to_string(oxygenLevel_) + "%, medKits " +
           std::to_string(medKits_) + ", " + (active_ ? "ACTIVE" : "standby") + ")";
}

}  // namespace Logistics
}  // namespace ReliefOps
