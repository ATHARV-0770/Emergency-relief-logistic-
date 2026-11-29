#include "TransportVehicle.h"

#include <vector>

#include "Exceptions.h"
#include "Manipulators.h"
#include "Utils.h"

namespace ReliefOps {
namespace Logistics {

using Inventory::ReliefCargo;

// [UNIT II: Default Constructor] No heap memory yet.
TransportVehicle::TransportVehicle()
    : manifestId_("UNNAMED"), items_(nullptr), manifestSize_(0), manifestCapacity_(0) {}

// [UNIT II: Parameterized Constructor]
TransportVehicle::TransportVehicle(const std::string& manifestId)
    : manifestId_(), items_(nullptr), manifestSize_(0), manifestCapacity_(0) {
    setManifestId(manifestId);
}

// [UNIT II: Dynamic Constructor] Allocates the manifest array at run time with new[].
TransportVehicle::TransportVehicle(const std::string& manifestId, int capacity)
    : manifestId_(), items_(nullptr), manifestSize_(0), manifestCapacity_(0) {
    setManifestId(manifestId);
    if (capacity <= 0 || capacity > MAX_SLOTS) {
        throw ValidationException("manifest capacity must be between 1 and 1000");
    }
    items_ = new ReliefCargo[capacity];  // [UNIT II: new[]]
    manifestCapacity_ = capacity;
}

// [UNIT II: Copy Constructor - DEEP COPY] The copy gets its own separate array.
TransportVehicle::TransportVehicle(const TransportVehicle& other)
    : manifestId_(other.manifestId_),
      items_(cloneArray(other.items_, other.manifestSize_, other.manifestCapacity_)),
      manifestSize_(other.manifestSize_),
      manifestCapacity_(other.manifestCapacity_) {}

// [UNIT II: Copy Assignment Operator - self-assignment safe]
TransportVehicle& TransportVehicle::operator=(const TransportVehicle& other) {
    if (this != &other) {  // [UNIT II: Self-assignment check]
        // Make the new copy first. If it fails, this object is still unchanged.
        ReliefCargo* fresh =
            cloneArray(other.items_, other.manifestSize_, other.manifestCapacity_);
        delete[] items_;  // release the old array
        items_ = fresh;
        manifestId_ = other.manifestId_;
        manifestSize_ = other.manifestSize_;
        manifestCapacity_ = other.manifestCapacity_;
    }
    return *this;  // [UNIT I: Return by Reference]
}

// [UNIT II: Destructor] Frees the dynamic array.
TransportVehicle::~TransportVehicle() {
    std::cout << "    [dtor] ~TransportVehicle    : manifest " << manifestId_ << " (delete[] of "
              << manifestCapacity_ << " slots)\n";
    delete[] items_;  // [UNIT II: delete[]]  (safe even when items_ is nullptr)
    items_ = nullptr;
}

ReliefCargo* TransportVehicle::cloneArray(const ReliefCargo* source, int count, int capacity) {
    if (capacity <= 0) {
        return nullptr;
    }
    ReliefCargo* copy = new ReliefCargo[capacity];
    try {
        for (int i = 0; i < count; ++i) {
            copy[i] = source[i];
        }
    } catch (...) {
        delete[] copy;  // no leak even if copying fails
        throw;
    }
    return copy;
}

const std::string& TransportVehicle::getManifestId() const {
    return manifestId_;
}

void TransportVehicle::setManifestId(const std::string& manifestId) {
    if (!Utils::isValidLabel(manifestId, MAX_ID_LENGTH)) {
        throw ValidationException("manifest id must be 1-15 characters without '|'");
    }
    manifestId_ = manifestId;
}

int TransportVehicle::getManifestSize() const {
    return manifestSize_;
}

int TransportVehicle::getManifestCapacity() const {
    return manifestCapacity_;
}

const ReliefCargo& TransportVehicle::getItem(int index) const {
    if (index < 0 || index >= manifestSize_) {
        throw ValidationException("manifest index out of range");
    }
    return items_[index];
}

double TransportVehicle::getTotalWeightKg() const {
    double total = 0.0;
    for (int i = 0; i < manifestSize_; ++i) {
        total += items_[i].getTotalWeightKg();
    }
    return total;
}

const void* TransportVehicle::getStorageAddress() const {
    return static_cast<const void*>(items_);
}

void TransportVehicle::addCargo(const ReliefCargo& cargo) {
    // Duplicate cargo is merged into the existing line.
    for (int i = 0; i < manifestSize_; ++i) {
        if (items_[i] == cargo) {  // [UNIT II: using operator==]
            Inventory::applyStockChange(items_[i], cargo.getQuantity());
            return;
        }
    }

    // Grow the array when it is full.
    if (manifestSize_ == manifestCapacity_) {
        if (manifestCapacity_ >= MAX_SLOTS) {
            throw ValidationException("manifest is full");
        }
        int newCapacity = manifestCapacity_ == 0 ? 2 : manifestCapacity_ * 2;
        if (newCapacity > MAX_SLOTS) {
            newCapacity = MAX_SLOTS;
        }
        ReliefCargo* bigger = cloneArray(items_, manifestSize_, newCapacity);
        delete[] items_;
        items_ = bigger;
        manifestCapacity_ = newCapacity;
    }
    items_[manifestSize_] = cargo;
    ++manifestSize_;
}

bool TransportVehicle::removeCargo(int cargoId) {
    for (int i = 0; i < manifestSize_; ++i) {
        if (items_[i].getId() == cargoId) {
            // Shift the later items one place to the left.
            for (int j = i; j < manifestSize_ - 1; ++j) {
                items_[j] = items_[j + 1];
            }
            --manifestSize_;
            return true;
        }
    }
    return false;
}

void TransportVehicle::clear() {
    manifestSize_ = 0;  // the array is kept and reused
}

bool TransportVehicle::containsCargo(const ReliefCargo& cargo) const {
    for (int i = 0; i < manifestSize_; ++i) {
        if (items_[i] == cargo) {
            return true;
        }
    }
    return false;
}

void TransportVehicle::printTable(std::ostream& os) const {
    os << "Manifest " << manifestId_ << " (" << manifestSize_ << " item(s), "
       << Utils::formatNumber(getTotalWeightKg()) << " kg)\n";
    os << Manip::tableHeader;  // [UNIT IV: Manipulator]
    if (manifestSize_ == 0) {
        os << "  (empty)\n";
    }
    for (int i = 0; i < manifestSize_; ++i) {
        items_[i].printRow(os);
    }
    os << Manip::tableDivider;
}

// [UNIT II: Operator Overloading ==] Order of items does not matter.
bool TransportVehicle::operator==(const TransportVehicle& other) const {
    if (manifestSize_ != other.manifestSize_) {
        return false;
    }
    for (int i = 0; i < manifestSize_; ++i) {
        bool found = false;
        for (int j = 0; j < other.manifestSize_; ++j) {
            if (items_[i] == other.items_[j] &&
                items_[i].getQuantity() == other.items_[j].getQuantity()) {
                found = true;
                break;
            }
        }
        if (!found) {
            return false;
        }
    }
    return true;
}

// [UNIT II: Operator Overloading << - Serialization]
//   MANIFEST|<id>|<count>
//   <one cargo line for each item>
std::ostream& operator<<(std::ostream& os, const TransportVehicle& manifest) {
    os << "MANIFEST|" << manifest.manifestId_ << '|' << std::to_string(manifest.manifestSize_)
       << '\n';
    for (int i = 0; i < manifest.manifestSize_; ++i) {
        os << manifest.items_[i] << '\n';  // reuses ReliefCargo operator<<
    }
    return os;
}

// [UNIT II: Operator Overloading >> - Deserialization]
// On bad input the failbit is set and "manifest" is left unchanged.
std::istream& operator>>(std::istream& is, TransportVehicle& manifest) {
    std::string header;
    if (!std::getline(is >> std::ws, header)) {
        return is;
    }
    const std::vector<std::string> fields = Utils::splitFields(header, '|');
    int count = 0;
    if (fields.size() != 3 || fields[0] != "MANIFEST" ||
        !Utils::isValidLabel(fields[1], TransportVehicle::MAX_ID_LENGTH) ||
        !Utils::parseInt(fields[2], count) || count < 0 || count > TransportVehicle::MAX_SLOTS) {
        is.setstate(std::ios::failbit);
        return is;
    }

    // Build a temporary manifest first, then copy it only if everything was valid.
    TransportVehicle temporary(fields[1], count > 0 ? count : 1);
    for (int i = 0; i < count; ++i) {
        ReliefCargo item;
        if (!(is >> item)) {
            is.setstate(std::ios::failbit);
            return is;
        }
        try {
            temporary.addCargo(item);
        } catch (const ValidationException&) {
            is.setstate(std::ios::failbit);
            return is;
        }
    }
    manifest = temporary;  // [UNIT II: Copy Assignment in use]
    return is;
}

}  // namespace Logistics
}  // namespace ReliefOps
