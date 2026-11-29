#include "Cargo.h"

#include <cmath>
#include <iomanip>
#include <sstream>
#include <vector>

#include "Exceptions.h"
#include "Manipulators.h"
#include "Utils.h"

namespace ReliefOps {
namespace Inventory {

const char* cargoTypeToString(CargoType type) {
    switch (type) {
        case CargoType::RATION_KIT:
            return "RATION_KIT";
        case CargoType::TRIAGE_MEDICINE:
            return "TRIAGE_MEDICINE";
        case CargoType::WATER_TANK:
            return "WATER_TANK";
        case CargoType::THERMAL_BLANKET:
            return "THERMAL_BLANKET";
    }
    return "UNKNOWN";
}

bool cargoTypeFromString(const std::string& text, CargoType& result) {
    for (int i = 0; i < CARGO_TYPE_COUNT; ++i) {
        const CargoType candidate = static_cast<CargoType>(i);
        if (text == cargoTypeToString(candidate)) {
            result = candidate;
            return true;
        }
    }
    return false;
}

CargoType cargoTypeFromIndex(int index) {
    if (index < 0 || index >= CARGO_TYPE_COUNT) {
        throw ValidationException("unknown cargo type number " + std::to_string(index));
    }
    return static_cast<CargoType>(index);
}

// [UNIT II: Default Constructor]
ReliefCargo::ReliefCargo()
    : id_(0),
      name_("Unassigned"),
      type_(CargoType::RATION_KIT),
      quantity_(0),
      unitWeightKg_(1.0),
      priority_(MAX_PRIORITY) {}

// [UNIT II: Parameterized Constructor] Uses the setters so values are validated.
ReliefCargo::ReliefCargo(int id, const std::string& name, CargoType type, int quantity,
                         double unitWeightKg, int priority)
    : id_(0),
      name_(),
      type_(type),
      quantity_(0),
      unitWeightKg_(1.0),
      priority_(MAX_PRIORITY) {
    setId(id);
    setName(name);
    setQuantity(quantity);
    setUnitWeightKg(unitWeightKg);
    setPriority(priority);
}

int ReliefCargo::getId() const {
    return id_;
}

const std::string& ReliefCargo::getName() const {
    return name_;
}

CargoType ReliefCargo::getType() const {
    return type_;
}

int ReliefCargo::getQuantity() const {
    return quantity_;
}

double ReliefCargo::getUnitWeightKg() const {
    return unitWeightKg_;
}

int ReliefCargo::getPriority() const {
    return priority_;
}

double ReliefCargo::getTotalWeightKg() const {
    return quantity_ * unitWeightKg_;
}

void ReliefCargo::setId(int id) {
    if (id <= 0 || id > MAX_ID) {
        throw ValidationException("cargo id must be between 1 and " + std::to_string(MAX_ID));
    }
    id_ = id;
}

void ReliefCargo::setName(const std::string& name) {
    if (!Utils::isValidLabel(name, MAX_NAME_LENGTH)) {
        throw ValidationException("cargo name must be 1-31 characters without '|'");
    }
    name_ = name;
}

void ReliefCargo::setType(CargoType type) {
    type_ = type;
}

void ReliefCargo::setQuantity(int quantity) {
    if (quantity < 0 || quantity > MAX_QUANTITY) {
        throw ValidationException("quantity must be between 0 and " + std::to_string(MAX_QUANTITY));
    }
    quantity_ = quantity;
}

void ReliefCargo::setUnitWeightKg(double unitWeightKg) {
    // Written as !(a && b) so that "not a number" is also rejected.
    if (!(unitWeightKg > 0.0 && unitWeightKg <= MAX_UNIT_WEIGHT_KG)) {
        throw ValidationException("unit weight must be more than 0 and at most 10000 kg");
    }
    unitWeightKg_ = unitWeightKg;
}

void ReliefCargo::setPriority(int priority) {
    if (priority < MIN_PRIORITY || priority > MAX_PRIORITY) {
        throw ValidationException("priority must be between 1 (critical) and 5 (routine)");
    }
    priority_ = priority;
}

void ReliefCargo::printRow(std::ostream& os) const {
    // [UNIT IV: Using the user-defined manipulator column()]
    os << Manip::column(7) << id_
       << Manip::column(26) << Utils::fitText(name_, 26)
       << Manip::column(18) << cargoTypeToString(type_)
       << Manip::column(9) << quantity_
       << Manip::column(11) << Utils::formatNumber(unitWeightKg_)
       << Manip::column(12) << Utils::formatNumber(getTotalWeightKg())
       << 'P' << priority_ << '\n';
}

// [UNIT II: Operator Overloading ==]
bool ReliefCargo::operator==(const ReliefCargo& other) const {
    return id_ == other.id_ && type_ == other.type_ &&
           std::fabs(unitWeightKg_ - other.unitWeightKg_) < 1e-6;
}

// [UNIT II: Operator Overloading <<] Writes the text (serialized) form.
std::ostream& operator<<(std::ostream& os, const ReliefCargo& cargo) {
    // Build the text in a temporary stream so that "os" settings are not changed.
    std::ostringstream text;
    text << cargo.id_ << '|' << cargo.name_ << '|' << cargoTypeToString(cargo.type_) << '|'
         << cargo.quantity_ << '|' << std::setprecision(10) << cargo.unitWeightKg_ << '|'
         << cargo.priority_;
    os << text.str();
    return os;
}

// [UNIT II: Operator Overloading >>] Reads the text form back.
// On bad input the stream's failbit is set and "cargo" is left unchanged.
std::istream& operator>>(std::istream& is, ReliefCargo& cargo) {
    std::string line;
    if (!std::getline(is >> std::ws, line)) {
        return is;
    }

    const std::vector<std::string> fields = Utils::splitFields(line, '|');
    int id = 0;
    int quantity = 0;
    int priority = 0;
    double unitWeight = 0.0;
    CargoType type = CargoType::RATION_KIT;

    if (fields.size() != 6 || !Utils::parseInt(fields[0], id) ||
        !cargoTypeFromString(fields[2], type) || !Utils::parseInt(fields[3], quantity) ||
        !Utils::parseDouble(fields[4], unitWeight) || !Utils::parseInt(fields[5], priority)) {
        is.setstate(std::ios::failbit);
        return is;
    }

    try {
        const ReliefCargo parsed(id, fields[1], type, quantity, unitWeight, priority);
        cargo = parsed;
    } catch (const ValidationException&) {
        is.setstate(std::ios::failbit);
    }
    return is;
}

void applyStockChange(ReliefCargo& item, int deltaQuantity) {  // [UNIT I: Call by Reference]
    // long long avoids integer overflow before the range check.
    const long long updated = static_cast<long long>(item.getQuantity()) + deltaQuantity;
    if (updated < 0 || updated > ReliefCargo::MAX_QUANTITY) {
        throw ValidationException("stock change would make the quantity invalid");
    }
    item.setQuantity(static_cast<int>(updated));
}

}  // namespace Inventory
}  // namespace ReliefOps
