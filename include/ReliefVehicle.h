#ifndef ERLHUB_RELIEF_VEHICLE_H
#define ERLHUB_RELIEF_VEHICLE_H

#include <cstddef>
#include <string>

#include "Cargo.h"
#include "Components.h"
#include "Namespaces.h"
#include "Route.h"
#include "TransportVehicle.h"

namespace ReliefOps {
namespace Logistics {

/*
 * [UNIT III: Abstract Base Class]
 * Common data and behaviour of every transport agent. It cannot be created
 * by itself because it has pure virtual functions.
 *
 * GroundConvoy and AmphibiousCraft inherit it VIRTUALLY (see Vehicles.h), so
 * it is also the "virtual base class" of the hybrid medical unit.
 */
class ReliefVehicle {
public:
    static constexpr int MAX_ID = 99999;
    static constexpr double MAX_FUEL = 10000.0;
    static constexpr double MAX_PAYLOAD_LIMIT_KG = 100000.0;
    static constexpr std::size_t MAX_NAME_LENGTH = 31;

    ReliefVehicle(int vehicleId, const std::string& name, double fuelLevel, double maxPayloadKg);

    // [UNIT III: Virtual Destructor] Needed so "delete basePointer" destroys the whole object.
    virtual ~ReliefVehicle();

    // Vehicles are unique real objects, so copying them is not allowed.
    ReliefVehicle(const ReliefVehicle&) = delete;
    ReliefVehicle& operator=(const ReliefVehicle&) = delete;

    int getVehicleId() const;
    const std::string& getName() const;
    double getFuelLevel() const;
    double getMaxPayloadKg() const;
    double getCurrentPayloadKg() const;
    const TransportVehicle& getManifest() const;
    GPSBeacon& getGPS();  // [UNIT I: Return by Reference]
    const GPSBeacon& getGPS() const;

    void setName(const std::string& name);
    void setFuelLevel(double fuelLevel);
    void setMaxPayloadKg(double maxPayloadKg);
    void refuel(double litres);

    // These throw a custom exception when the request is impossible.
    void checkPayload(double extraKg) const;     // CargoOverweightException
    void checkFuel(double requiredFuel) const;   // FuelDepletionException
    void consumeFuel(double litres);             // FuelDepletionException
    void loadCargo(const Inventory::ReliefCargo& cargo);  // CargoOverweightException
    void unloadAll();

    // ---- [UNIT III: Pure Virtual Functions] every concrete vehicle must define these ----
    virtual std::string getTypeName() const = 0;
    virtual double getFuelPerKm() const = 0;
    virtual bool canTraverse(const Route& route) const = 0;
    virtual double evaluateRoute(const Route& route) const = 0;  // fuel needed in litres
    virtual void describe() const = 0;

    // [UNIT III: Virtual Function with a default body]
    virtual void activateLifeSupport();

    // [UNIT II: Static Member Functions] Real-time logistics analytics.
    static double getTotalDispatchedTonnage();
    static int getTotalOperationalVehicles();
    static void addDispatchedKg(double kg);
    static void setTotalDispatchedTonnage(double tonnes);

    // [UNIT I: Friend Class]
    friend class IncidentCommander;

protected:
    void printCommonDetails() const;  // used by the describe() functions

private:
    int vehicleId_;
    std::string name_;
    double fuelLevel_;
    double maxPayloadKg_;
    double currentPayloadKg_;
    TransportVehicle manifest_;  // [UNIT III: Containership] a vehicle HAS A manifest
    GPSBeacon gps_;              // [UNIT III: Containership] a vehicle HAS A GPS beacon

    // [UNIT II: Static Data Members] one shared copy for all vehicles
    static double totalDispatchedTonnage_;
    static int totalOperationalVehicles_;
};

}  // namespace Logistics
}  // namespace ReliefOps

#endif  // ERLHUB_RELIEF_VEHICLE_H
