#include "Exceptions.h"

#include "Utils.h"

namespace ReliefOps {

// ---------------- ReliefException ----------------

ReliefException::ReliefException(const std::string& message) : message_(message) {}

const char* ReliefException::what() const noexcept {  // [UNIT IV: Overriding what()]
    return message_.c_str();
}

const char* ReliefException::typeName() const noexcept {
    return "ReliefException";
}

// ---------------- CargoOverweightException ----------------

CargoOverweightException::CargoOverweightException(const std::string& subject, double weightKg,
                                                   double limitKg)
    : ReliefException("Overweight: " + subject + " would carry " + Utils::formatNumber(weightKg) +
                      " kg but the limit is " + Utils::formatNumber(limitKg) + " kg"),
      weightKg_(weightKg),
      limitKg_(limitKg) {}

double CargoOverweightException::getWeightKg() const {
    return weightKg_;
}

double CargoOverweightException::getLimitKg() const {
    return limitKg_;
}

const char* CargoOverweightException::typeName() const noexcept {
    return "CargoOverweightException";
}

// ---------------- FuelDepletionException ----------------

FuelDepletionException::FuelDepletionException(const std::string& vehicleName, double requiredFuel,
                                               double availableFuel)
    : ReliefException("Not enough fuel: " + vehicleName + " needs " +
                      Utils::formatNumber(requiredFuel) + " L but has only " +
                      Utils::formatNumber(availableFuel) + " L"),
      requiredFuel_(requiredFuel),
      availableFuel_(availableFuel) {}

double FuelDepletionException::getRequiredFuel() const {
    return requiredFuel_;
}

double FuelDepletionException::getAvailableFuel() const {
    return availableFuel_;
}

const char* FuelDepletionException::typeName() const noexcept {
    return "FuelDepletionException";
}

// ---------------- DamagedCorridorException ----------------

DamagedCorridorException::DamagedCorridorException(const std::string& routeName, int damagePercent,
                                                   const std::string& reason)
    : ReliefException("Corridor '" + routeName + "' unusable: " + reason),
      routeName_(routeName),
      damagePercent_(damagePercent) {}

const std::string& DamagedCorridorException::getRouteName() const {
    return routeName_;
}

int DamagedCorridorException::getDamagePercent() const {
    return damagePercent_;
}

const char* DamagedCorridorException::typeName() const noexcept {
    return "DamagedCorridorException";
}

// ---------------- InsufficientStockException ----------------

InsufficientStockException::InsufficientStockException(const std::string& depotName,
                                                       const std::string& cargoName, int requested,
                                                       int available)
    : ReliefException(requested <= 0
                          ? "Insufficient stock: " + depotName + " does not stock " + cargoName
                          : "Insufficient stock at " + depotName + ": requested " +
                                std::to_string(requested) + " of " + cargoName + ", available " +
                                std::to_string(available)),
      requested_(requested),
      available_(available) {}

int InsufficientStockException::getRequested() const {
    return requested_;
}

int InsufficientStockException::getAvailable() const {
    return available_;
}

const char* InsufficientStockException::typeName() const noexcept {
    return "InsufficientStockException";
}

// ---------------- ValidationException ----------------

ValidationException::ValidationException(const std::string& message)
    : ReliefException("Invalid value: " + message) {}

const char* ValidationException::typeName() const noexcept {
    return "ValidationException";
}

// ---------------- FileStorageException ----------------

FileStorageException::FileStorageException(const std::string& message)
    : ReliefException("File error: " + message) {}

const char* FileStorageException::typeName() const noexcept {
    return "FileStorageException";
}

}  // namespace ReliefOps
