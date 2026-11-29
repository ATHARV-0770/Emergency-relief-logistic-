#ifndef ERLHUB_COMPONENTS_H
#define ERLHUB_COMPONENTS_H

#include <string>

/*
 * [UNIT III: Containership / Composition ("has-a")]
 *
 * These two classes are independent. They do NOT derive from any vehicle.
 * Vehicle classes simply keep them as member objects:
 *      a vehicle HAS A GPSBeacon
 *      a medical vehicle HAS AN EmergencyLifeSupportUnit
 */
namespace ReliefOps {
namespace Logistics {

class GPSBeacon {
public:
    GPSBeacon();
    GPSBeacon(double latitude, double longitude, int signalStrength);

    // Reports a new position. Throws ValidationException on impossible values.
    void update(double latitude, double longitude, int signalStrength);

    double getLatitude() const;
    double getLongitude() const;
    int getSignalStrength() const;  // 0..100 percent
    std::string toString() const;

private:
    double latitude_;
    double longitude_;
    int signalStrength_;
};

class EmergencyLifeSupportUnit {
public:
    static constexpr int MIN_OXYGEN_TO_OPERATE = 20;

    EmergencyLifeSupportUnit();
    EmergencyLifeSupportUnit(int oxygenLevel, int medKits);

    bool check() const;  // true when there is enough oxygen and at least one kit
    bool activate();     // returns false if the check fails
    bool useMedKit();    // uses one kit and some oxygen
    void deactivate();

    int getOxygenLevel() const;  // 0..100 percent
    int getMedKits() const;
    bool isActive() const;
    std::string toString() const;

private:
    int oxygenLevel_;
    int medKits_;
    bool active_;
};

}  // namespace Logistics
}  // namespace ReliefOps

#endif  // ERLHUB_COMPONENTS_H
