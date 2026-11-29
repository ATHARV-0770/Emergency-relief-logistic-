#include "Depot.h"

#include "Exceptions.h"
#include "Manipulators.h"
#include "Utils.h"

namespace ReliefOps {
namespace Inventory {

// [UNIT II: Default Constructor]
DistributionDepot::DistributionDepot()
    : depotId_(0),
      name_("Unnamed Depot"),
      location_("Unknown"),
      latitude_(0.0),
      longitude_(0.0),
      capacityKg_(1000.0),
      stock_() {}

// [UNIT II: Parameterized Constructor]
DistributionDepot::DistributionDepot(int depotId, const std::string& name,
                                     const std::string& location, double latitude,
                                     double longitude, double capacityKg)
    : depotId_(0),
      name_(),
      location_(),
      latitude_(0.0),
      longitude_(0.0),
      capacityKg_(0.0),
      stock_() {
    setDepotId(depotId);
    setName(name);
    setLocation(location);
    setCoordinates(latitude, longitude);
    setCapacityKg(capacityKg);
}

int DistributionDepot::getDepotId() const {
    return depotId_;
}

const std::string& DistributionDepot::getName() const {
    return name_;
}

const std::string& DistributionDepot::getLocation() const {
    return location_;
}

double DistributionDepot::getLatitude() const {
    return latitude_;
}

double DistributionDepot::getLongitude() const {
    return longitude_;
}

double DistributionDepot::getCapacityKg() const {
    return capacityKg_;
}

double DistributionDepot::getUsedCapacityKg() const {
    double total = 0.0;
    for (std::size_t i = 0; i < stock_.size(); ++i) {
        total += stock_[i].getTotalWeightKg();
    }
    return total;
}

const std::vector<ReliefCargo>& DistributionDepot::getStock() const {
    return stock_;
}

void DistributionDepot::setDepotId(int depotId) {
    if (depotId <= 0 || depotId > MAX_ID) {
        throw ValidationException("depot id must be between 1 and " + std::to_string(MAX_ID));
    }
    depotId_ = depotId;
}

void DistributionDepot::setName(const std::string& name) {
    if (!Utils::isValidLabel(name, MAX_TEXT_LENGTH)) {
        throw ValidationException("depot name must be 1-31 characters without '|'");
    }
    name_ = name;
}

void DistributionDepot::setLocation(const std::string& location) {
    if (!Utils::isValidLabel(location, MAX_TEXT_LENGTH)) {
        throw ValidationException("location must be 1-31 characters without '|'");
    }
    location_ = location;
}

void DistributionDepot::setCoordinates(double latitude, double longitude) {
    if (!(latitude >= -90.0 && latitude <= 90.0 && longitude >= -180.0 && longitude <= 180.0)) {
        throw ValidationException("latitude must be -90..90 and longitude -180..180");
    }
    latitude_ = latitude;
    longitude_ = longitude;
}

void DistributionDepot::setCapacityKg(double capacityKg) {
    if (!(capacityKg > 0.0 && capacityKg <= MAX_CAPACITY_KG)) {
        throw ValidationException("capacity must be more than 0 and at most 10000000 kg");
    }
    if (capacityKg < getUsedCapacityKg()) {
        throw ValidationException("capacity cannot be smaller than the stock already stored");
    }
    capacityKg_ = capacityKg;
}

const ReliefCargo* DistributionDepot::findCargo(int cargoId) const {
    for (std::size_t i = 0; i < stock_.size(); ++i) {
        if (stock_[i].getId() == cargoId) {
            return &stock_[i];
        }
    }
    return nullptr;
}

// [UNIT I: Return by Reference]
ReliefCargo& DistributionDepot::getStockRef(int cargoId) {
    for (std::size_t i = 0; i < stock_.size(); ++i) {
        if (stock_[i].getId() == cargoId) {
            return stock_[i];
        }
    }
    throw InsufficientStockException(name_, "cargo id " + std::to_string(cargoId), 0, 0);
}

// [UNIT I: Return by Reference + Function Overloading]
ReliefCargo& DistributionDepot::getStockRef(CargoType type) {
    // Prefer an item of this type that still has units left.
    for (std::size_t i = 0; i < stock_.size(); ++i) {
        if (stock_[i].getType() == type && stock_[i].getQuantity() > 0) {
            return stock_[i];
        }
    }
    for (std::size_t i = 0; i < stock_.size(); ++i) {
        if (stock_[i].getType() == type) {
            return stock_[i];
        }
    }
    throw InsufficientStockException(name_, cargoTypeToString(type), 0, 0);
}

// [UNIT II: Operator Overloading +=] Restock: merge if the same cargo id exists.
DistributionDepot& DistributionDepot::operator+=(const ReliefCargo& cargo) {
    if (cargo.getId() <= 0 || cargo.getQuantity() <= 0) {
        throw ValidationException("restock needs a valid cargo id and a quantity above 0");
    }
    const double newWeight = getUsedCapacityKg() + cargo.getTotalWeightKg();
    if (newWeight > capacityKg_ + 1e-6) {
        throw CargoOverweightException(name_ + " (depot capacity)", newWeight, capacityKg_);
    }

    for (std::size_t i = 0; i < stock_.size(); ++i) {
        if (stock_[i].getId() == cargo.getId()) {
            if (!(stock_[i] == cargo)) {  // [UNIT II: using operator==]
                throw ValidationException("cargo id " + std::to_string(cargo.getId()) +
                                          " already belongs to a different item");
            }
            applyStockChange(stock_[i], cargo.getQuantity());
            return *this;
        }
    }
    stock_.push_back(cargo);
    return *this;  // [UNIT I: Return by Reference]
}

// [UNIT II: Operator Overloading -=] Deduct stock; throws if there is not enough.
DistributionDepot& DistributionDepot::operator-=(const ReliefCargo& cargo) {
    for (std::size_t i = 0; i < stock_.size(); ++i) {
        if (stock_[i].getId() == cargo.getId()) {
            if (!(stock_[i] == cargo)) {
                throw ValidationException("cargo id matches but the item details differ");
            }
            if (cargo.getQuantity() > stock_[i].getQuantity()) {
                throw InsufficientStockException(name_, cargo.getName(), cargo.getQuantity(),
                                                 stock_[i].getQuantity());
            }
            applyStockChange(stock_[i], -cargo.getQuantity());
            return *this;
        }
    }
    throw InsufficientStockException(name_, cargo.getName(), cargo.getQuantity(), 0);
}

void DistributionDepot::printStock(std::ostream& os) const {
    os << Manip::tableHeader;  // [UNIT IV: Manipulator]
    if (stock_.empty()) {
        os << "  (no stock)\n";
    }
    for (std::size_t i = 0; i < stock_.size(); ++i) {
        stock_[i].printRow(os);
    }
    os << Manip::tableDivider;
}

// [UNIT II: Operator Overloading <<]
std::ostream& operator<<(std::ostream& os, const DistributionDepot& depot) {
    os << "Depot " << depot.depotId_ << " : " << depot.name_ << " (" << depot.location_ << ")\n"
       << "GPS " << Utils::formatNumber(depot.latitude_, 4) << ", "
       << Utils::formatNumber(depot.longitude_, 4) << " | Used "
       << Utils::formatNumber(depot.getUsedCapacityKg()) << " of "
       << Utils::formatNumber(depot.capacityKg_) << " kg\n";
    depot.printStock(os);
    return os;
}

}  // namespace Inventory
}  // namespace ReliefOps
