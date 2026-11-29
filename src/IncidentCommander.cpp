#include "IncidentCommander.h"

#include <iostream>

#include "Exceptions.h"
#include "Utils.h"

namespace ReliefOps {
namespace Logistics {

using Inventory::DistributionDepot;
using Inventory::ReliefCargo;

IncidentCommander::IncidentCommander(const std::string& name) : name_(name), overrideCount_(0) {}

const std::string& IncidentCommander::getName() const {
    return name_;
}

int IncidentCommander::getOverrideCount() const {
    return overrideCount_;
}

// Override 1: bypass the weight limit.
ReliefCargo IncidentCommander::emergencyOverride(DistributionDepot& depot, ReliefVehicle& vehicle,
                                                 int cargoId, int quantity) {
    if (quantity <= 0) {
        throw ValidationException("override quantity must be above 0");
    }
    // [UNIT I: Friend access] reading the private vector depot.stock_
    for (std::size_t i = 0; i < depot.stock_.size(); ++i) {
        ReliefCargo& item = depot.stock_[i];
        if (item.id_ == cargoId) {  // private member of ReliefCargo
            if (quantity > item.quantity_) {
                // Even a commander cannot create supplies that do not exist.
                throw InsufficientStockException(depot.name_, item.name_, quantity,
                                                 item.quantity_);
            }
            ReliefCargo moved = item;
            moved.quantity_ = quantity;
            moved.priority_ = ReliefCargo::MIN_PRIORITY;  // marked critical

            vehicle.manifest_.addCargo(moved);  // private member: skips checkPayload()
            vehicle.currentPayloadKg_ = vehicle.manifest_.getTotalWeightKg();
            item.quantity_ -= quantity;  // private member changed directly
            ++overrideCount_;
            return moved;
        }
    }
    throw InsufficientStockException(depot.name_, "cargo id " + std::to_string(cargoId), quantity,
                                     0);
}

// Override 2: move cargo between vehicles.
double IncidentCommander::emergencyOverride(ReliefVehicle& from, ReliefVehicle& to, int cargoId) {
    if (&from == &to) {
        throw ValidationException("source and destination vehicle must be different");
    }
    TransportVehicle& source = from.manifest_;  // private member
    for (int i = 0; i < source.manifestSize_; ++i) {
        if (source.items_[i].id_ == cargoId) {  // private dynamic array
            const ReliefCargo moved = source.items_[i];
            to.manifest_.addCargo(moved);
            source.removeCargo(cargoId);
            from.currentPayloadKg_ = source.getTotalWeightKg();
            to.currentPayloadKg_ = to.manifest_.getTotalWeightKg();
            ++overrideCount_;
            return moved.getTotalWeightKg();
        }
    }
    throw ValidationException(from.name_ + " is not carrying cargo id " + std::to_string(cargoId));
}

// Override 3: change priority.
void IncidentCommander::emergencyOverride(DistributionDepot& depot, int cargoId, int newPriority) {
    if (newPriority < ReliefCargo::MIN_PRIORITY || newPriority > ReliefCargo::MAX_PRIORITY) {
        throw ValidationException("priority must be between 1 and 5");
    }
    for (std::size_t i = 0; i < depot.stock_.size(); ++i) {
        if (depot.stock_[i].id_ == cargoId) {
            depot.stock_[i].priority_ = newPriority;  // private member changed directly
            ++overrideCount_;
            return;
        }
    }
    throw InsufficientStockException(depot.name_, "cargo id " + std::to_string(cargoId), 0, 0);
}

// Override 4: return all cargo to a depot (depot capacity is ignored in an emergency).
double IncidentCommander::emergencyOverride(ReliefVehicle& vehicle, DistributionDepot& depot) {
    TransportVehicle& manifest = vehicle.manifest_;

    // First check that every item can be returned, so nothing is half done.
    for (int i = 0; i < manifest.manifestSize_; ++i) {
        const ReliefCargo* existing = depot.findCargo(manifest.items_[i].id_);
        if (existing == nullptr) {
            continue;
        }
        if (!(*existing == manifest.items_[i])) {
            throw ValidationException("depot uses the same cargo id for a different item");
        }
        if (existing->quantity_ > ReliefCargo::MAX_QUANTITY - manifest.items_[i].quantity_) {
            throw ValidationException("returning this cargo would exceed the quantity limit");
        }
    }

    const double returnedKg = manifest.getTotalWeightKg();
    for (int i = 0; i < manifest.manifestSize_; ++i) {
        const ReliefCargo& onBoard = manifest.items_[i];
        bool merged = false;
        for (std::size_t j = 0; j < depot.stock_.size(); ++j) {
            if (depot.stock_[j] == onBoard) {
                depot.stock_[j].quantity_ += onBoard.quantity_;
                merged = true;
                break;
            }
        }
        if (!merged) {
            depot.stock_.push_back(onBoard);
        }
    }
    manifest.manifestSize_ = 0;
    vehicle.currentPayloadKg_ = 0.0;
    ++overrideCount_;
    return returnedKg;
}

void IncidentCommander::printPrivateReport(const DistributionDepot& depot,
                                           const ReliefVehicle& vehicle) const {
    // [UNIT I: Friend access] every name ending in "_" below is a private member.
    std::cout << "  Commander " << name_ << " - private data report\n"
              << "    depot.name_ = " << depot.name_ << ", depot.stock_.size() = "
              << depot.stock_.size() << '\n'
              << "    vehicle.currentPayloadKg_ = "
              << Utils::formatNumber(vehicle.currentPayloadKg_) << " (limit "
              << Utils::formatNumber(vehicle.maxPayloadKg_) << ")\n"
              << "    vehicle.manifest_.manifestSize_ = " << vehicle.manifest_.manifestSize_
              << ", manifestCapacity_ = " << vehicle.manifest_.manifestCapacity_ << '\n';
}

}  // namespace Logistics
}  // namespace ReliefOps
