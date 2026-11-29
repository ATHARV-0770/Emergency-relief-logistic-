#ifndef ERLHUB_TRANSPORT_VEHICLE_H
#define ERLHUB_TRANSPORT_VEHICLE_H

#include <cstddef>
#include <iostream>
#include <string>

#include "Cargo.h"
#include "Namespaces.h"

namespace ReliefOps {
namespace Logistics {

/*
 * [UNIT II: Dynamic Memory + Rule of Three]
 *
 * TransportVehicle is the manifest holder of a vehicle: the list of cargo on
 * board, stored in an array created with new[].
 *
 * Because the class owns raw memory it needs all three of:
 *    1. a destructor              (delete[])
 *    2. a copy constructor        (deep copy)
 *    3. a copy assignment operator (deep copy, self-assignment safe)
 */
class TransportVehicle {
public:
    static constexpr std::size_t MAX_ID_LENGTH = 15;
    static constexpr int MAX_SLOTS = 1000;

    TransportVehicle();                                          // [UNIT II: Default Constructor]
    explicit TransportVehicle(const std::string& manifestId);    // [UNIT II: Parameterized Constructor]
    TransportVehicle(const std::string& manifestId, int capacity);  // [UNIT II: Dynamic Constructor]
    TransportVehicle(const TransportVehicle& other);             // [UNIT II: Copy Constructor]
    TransportVehicle& operator=(const TransportVehicle& other);  // [UNIT II: Copy Assignment]
    ~TransportVehicle();                                         // [UNIT II: Destructor]

    const std::string& getManifestId() const;
    void setManifestId(const std::string& manifestId);
    int getManifestSize() const;
    int getManifestCapacity() const;
    const Inventory::ReliefCargo& getItem(int index) const;
    double getTotalWeightKg() const;

    // Address of the heap array. Used in the demo to prove copies are "deep".
    const void* getStorageAddress() const;

    // Adds cargo. A duplicate item (operator==) is merged instead of repeated.
    void addCargo(const Inventory::ReliefCargo& cargo);
    bool removeCargo(int cargoId);
    void clear();

    // Duplicate detection using ReliefCargo::operator==.
    bool containsCargo(const Inventory::ReliefCargo& cargo) const;

    void printTable(std::ostream& os) const;

    // [UNIT II: Operator Overloading ==] True when both carry exactly the same cargo.
    bool operator==(const TransportVehicle& other) const;

    // [UNIT II: Friend Operators] Text serialization of the whole manifest.
    friend std::ostream& operator<<(std::ostream& os, const TransportVehicle& manifest);
    friend std::istream& operator>>(std::istream& is, TransportVehicle& manifest);

    // [UNIT I: Friend Class]
    friend class IncidentCommander;

private:
    // Creates a new array of "capacity" slots and copies "count" items into it.
    static Inventory::ReliefCargo* cloneArray(const Inventory::ReliefCargo* source, int count,
                                              int capacity);

    std::string manifestId_;
    Inventory::ReliefCargo* items_;  // [UNIT II: Dynamic Array]
    int manifestSize_;
    int manifestCapacity_;
};

std::ostream& operator<<(std::ostream& os, const TransportVehicle& manifest);
std::istream& operator>>(std::istream& is, TransportVehicle& manifest);

}  // namespace Logistics
}  // namespace ReliefOps

#endif  // ERLHUB_TRANSPORT_VEHICLE_H
