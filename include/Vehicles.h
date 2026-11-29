#ifndef ERLHUB_VEHICLES_H
#define ERLHUB_VEHICLES_H

#include <string>

#include "Components.h"
#include "ReliefVehicle.h"

/*
 * [UNIT III: Inheritance Tree]
 *
 *                      ReliefVehicle (abstract)
 *                     /          |            \
 *                    /     (virtual)       (virtual)
 *       AerialTransport     GroundConvoy    AmphibiousCraft
 *                                    \        /
 *                          AmphibiousMobileMedicalUnit  (hybrid)
 *
 * [UNIT III: THE DIAMOND PROBLEM]
 * The hybrid unit inherits from GroundConvoy AND AmphibiousCraft, and both of
 * them inherit from ReliefVehicle. With normal inheritance the hybrid would
 * contain TWO ReliefVehicle parts: two fuel levels, two names, two manifests.
 * A call such as hybrid.getName() would not compile because the compiler
 * could not know which copy we mean (ambiguity).
 *
 * [UNIT III: THE FIX - VIRTUAL BASE CLASS]
 * Writing "virtual public ReliefVehicle" tells the compiler to keep only ONE
 * shared ReliefVehicle part, however many paths lead to it. The most derived
 * class (the hybrid) is then responsible for calling the ReliefVehicle
 * constructor itself.
 */
namespace ReliefOps {
namespace Logistics {

// Helicopters and quadcopters: ignore ground damage, but burn a lot of fuel.
class AerialTransport : public ReliefVehicle {  // [UNIT III: Single Inheritance]
public:
    enum class Kind { HELICOPTER, QUADCOPTER };

    static constexpr double HELICOPTER_FUEL_PER_KM = 3.0;
    static constexpr double QUADCOPTER_FUEL_PER_KM = 0.8;

    AerialTransport(int vehicleId, const std::string& name, double fuelLevel, double maxPayloadKg,
                    Kind kind);
    ~AerialTransport() override;

    std::string getTypeName() const override;  // [UNIT III: Function Overriding]
    double getFuelPerKm() const override;
    bool canTraverse(const Route& route) const override;
    double evaluateRoute(const Route& route) const override;
    void describe() const override;
    void activateLifeSupport() override;

    const EmergencyLifeSupportUnit& getLifeSupport() const;

private:
    Kind kind_;
    EmergencyLifeSupportUnit lifeSupport_;  // [UNIT III: Containership]
};

// Heavy all-terrain trucks: cheap to run, but affected by road damage.
class GroundConvoy : virtual public ReliefVehicle {  // [UNIT III: Virtual Inheritance]
public:
    static constexpr double FUEL_PER_KM = 0.45;
    static constexpr int MAX_PASSABLE_DAMAGE = 90;

    GroundConvoy(int vehicleId, const std::string& name, double fuelLevel, double maxPayloadKg,
                 int axleCount = 3);
    ~GroundConvoy() override;

    std::string getTypeName() const override;
    double getFuelPerKm() const override;
    bool canTraverse(const Route& route) const override;
    double evaluateRoute(const Route& route) const override;
    void describe() const override;

    int getAxleCount() const;

private:
    int axleCount_;
};

// Boats: work only on water or flooded corridors.
class AmphibiousCraft : virtual public ReliefVehicle {  // [UNIT III: Virtual Inheritance]
public:
    static constexpr double FUEL_PER_KM = 0.6;

    AmphibiousCraft(int vehicleId, const std::string& name, double fuelLevel, double maxPayloadKg,
                    double draftMetres = 0.5);
    ~AmphibiousCraft() override;

    std::string getTypeName() const override;
    double getFuelPerKm() const override;
    bool canTraverse(const Route& route) const override;
    double evaluateRoute(const Route& route) const override;
    void describe() const override;

    double getDraftMetres() const;

private:
    double draftMetres_;  // depth of water the hull needs
};

// [UNIT III: Hybrid / Multiple Inheritance] Drives on roads AND floats on flood water.
class AmphibiousMobileMedicalUnit : public GroundConvoy, public AmphibiousCraft {
public:
    static constexpr double HYBRID_FUEL_PER_KM = 0.75;

    AmphibiousMobileMedicalUnit(int vehicleId, const std::string& name, double fuelLevel,
                                double maxPayloadKg);
    ~AmphibiousMobileMedicalUnit() override;

    // Both parents define these, so the hybrid MUST give its own final version.
    std::string getTypeName() const override;
    double getFuelPerKm() const override;
    bool canTraverse(const Route& route) const override;
    double evaluateRoute(const Route& route) const override;
    void describe() const override;
    void activateLifeSupport() override;

    const EmergencyLifeSupportUnit& getLifeSupport() const;

private:
    EmergencyLifeSupportUnit lifeSupport_;  // [UNIT III: Containership]
};

// The kinds of vehicle the user can create from the menu.
enum class VehicleType {
    HEAVY_TRUCK = 1,
    MEDICAL_HELICOPTER = 2,
    SAR_QUADCOPTER = 3,
    AMPHIBIOUS_BOAT = 4,
    HYBRID_MEDICAL_UNIT = 5
};

// Creates a vehicle with "new". The caller owns it and must "delete" it.
ReliefVehicle* makeVehicle(VehicleType type, int vehicleId, const std::string& name,
                           double fuelLevel, double maxPayloadKg);

}  // namespace Logistics
}  // namespace ReliefOps

#endif  // ERLHUB_VEHICLES_H
