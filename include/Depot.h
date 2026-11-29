#ifndef ERLHUB_DEPOT_H
#define ERLHUB_DEPOT_H

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

#include "Cargo.h"
#include "Namespaces.h"

namespace ReliefOps {
namespace Inventory {

/*
 * [UNIT II: Class, Information Hiding]
 * A regional field distribution hub that stores relief supplies.
 */
class DistributionDepot {
public:
    static constexpr int MAX_ID = 99999;
    static constexpr double MAX_CAPACITY_KG = 10000000.0;
    static constexpr std::size_t MAX_TEXT_LENGTH = 31;

    DistributionDepot();  // [UNIT II: Default Constructor]
    DistributionDepot(int depotId, const std::string& name, const std::string& location,
                      double latitude, double longitude,
                      double capacityKg);  // [UNIT II: Parameterized Constructor]

    int getDepotId() const;
    const std::string& getName() const;
    const std::string& getLocation() const;
    double getLatitude() const;
    double getLongitude() const;
    double getCapacityKg() const;
    double getUsedCapacityKg() const;
    const std::vector<ReliefCargo>& getStock() const;  // [UNIT I: Return by (const) Reference]

    void setDepotId(int depotId);
    void setName(const std::string& name);
    void setLocation(const std::string& location);
    void setCoordinates(double latitude, double longitude);
    void setCapacityKg(double capacityKg);

    // Returns nullptr when the item is not stocked.
    const ReliefCargo* findCargo(int cargoId) const;

    /*
     * [UNIT I: Return by Reference]
     * Gives direct access to the stored item, so changes made through the
     * reference change the depot stock itself (no copy is made).
     * The reference is valid until a new item is added to the depot.
     */
    ReliefCargo& getStockRef(int cargoId);
    ReliefCargo& getStockRef(CargoType type);  // [UNIT I: Function Overloading]

    // [UNIT II: Operator Overloading +=] Restock the depot.
    DistributionDepot& operator+=(const ReliefCargo& cargo);

    // [UNIT II: Operator Overloading -=] Deduct cargo when a vehicle departs.
    DistributionDepot& operator-=(const ReliefCargo& cargo);

    void printStock(std::ostream& os) const;

    // [UNIT II: Friend Operator <<] Prints the depot and its stock table.
    friend std::ostream& operator<<(std::ostream& os, const DistributionDepot& depot);

    // [UNIT I: Friend Class]
    friend class ReliefOps::Logistics::IncidentCommander;

private:
    int depotId_;
    std::string name_;
    std::string location_;
    double latitude_;
    double longitude_;
    double capacityKg_;
    std::vector<ReliefCargo> stock_;  // [UNIT IV: STL std::vector]
};

std::ostream& operator<<(std::ostream& os, const DistributionDepot& depot);

}  // namespace Inventory
}  // namespace ReliefOps

#endif  // ERLHUB_DEPOT_H
