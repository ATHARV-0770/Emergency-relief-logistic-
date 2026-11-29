#ifndef ERLHUB_CARGO_H
#define ERLHUB_CARGO_H

#include <cstddef>
#include <iostream>
#include <string>

#include "Namespaces.h"

namespace ReliefOps {
namespace Inventory {

// The four kinds of critical supplies.
enum class CargoType { RATION_KIT, TRIAGE_MEDICINE, WATER_TANK, THERMAL_BLANKET };

const int CARGO_TYPE_COUNT = 4;

const char* cargoTypeToString(CargoType type);

// [UNIT I: Call by Reference] The answer is written into "result".
bool cargoTypeFromString(const std::string& text, CargoType& result);

// Converts 0..3 into a CargoType. Throws ValidationException otherwise.
CargoType cargoTypeFromIndex(int index);

/*
 * [UNIT II: Class, Abstract Data Type and Information Hiding]
 * One line of supplies, for example "40 Thermal Blankets of 1.5 kg each".
 * All data is private and can only be changed through validating setters.
 */
class ReliefCargo {
public:
    static constexpr int MAX_ID = 99999;
    static constexpr int MAX_QUANTITY = 1000000;
    static constexpr int MIN_PRIORITY = 1;  // 1 = most urgent (critical)
    static constexpr int MAX_PRIORITY = 5;  // 5 = routine
    static constexpr double MAX_UNIT_WEIGHT_KG = 10000.0;
    static constexpr std::size_t MAX_NAME_LENGTH = 31;

    ReliefCargo();  // [UNIT II: Default Constructor]
    ReliefCargo(int id, const std::string& name, CargoType type, int quantity,
                double unitWeightKg, int priority);  // [UNIT II: Parameterized Constructor]

    // [UNIT II: Getters]
    int getId() const;
    const std::string& getName() const;  // [UNIT I: Return by (const) Reference]
    CargoType getType() const;
    int getQuantity() const;
    double getUnitWeightKg() const;
    int getPriority() const;
    double getTotalWeightKg() const;

    // [UNIT II: Setters with Validation] Each throws ValidationException on bad input.
    void setId(int id);
    void setName(const std::string& name);
    void setType(CargoType type);
    void setQuantity(int quantity);
    void setUnitWeightKg(double unitWeightKg);
    void setPriority(int priority);

    // Prints one table row.
    void printRow(std::ostream& os) const;

    // [UNIT II: Operator Overloading ==] Same id, type and unit weight = same item.
    bool operator==(const ReliefCargo& other) const;

    // [UNIT II: Friend Operator << and >>] Text form: id|name|TYPE|qty|unitKg|priority
    friend std::ostream& operator<<(std::ostream& os, const ReliefCargo& cargo);
    friend std::istream& operator>>(std::istream& is, ReliefCargo& cargo);

    // [UNIT I: Friend Class] IncidentCommander may use the private members.
    friend class ReliefOps::Logistics::IncidentCommander;

private:
    int id_;
    std::string name_;
    CargoType type_;
    int quantity_;
    double unitWeightKg_;
    int priority_;
};

std::ostream& operator<<(std::ostream& os, const ReliefCargo& cargo);
std::istream& operator>>(std::istream& is, ReliefCargo& cargo);

// [UNIT I: Call by Reference] Adds (or removes) units from the caller's own object.
void applyStockChange(ReliefCargo& item, int deltaQuantity);

}  // namespace Inventory
}  // namespace ReliefOps

#endif  // ERLHUB_CARGO_H
