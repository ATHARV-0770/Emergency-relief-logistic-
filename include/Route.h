#ifndef ERLHUB_ROUTE_H
#define ERLHUB_ROUTE_H

#include <string>

#include "Utils.h"

namespace ReliefOps {
namespace Logistics {

// A destination and the current condition of the corridor leading to it.
struct Corridor {
    std::string name;
    double latitude;
    double longitude;
    int damagePercent;  // 0 = perfect road, 100 = destroyed
    bool flooded;       // water covers the corridor
    bool blocked;       // landslide or collapsed bridge: nothing on the ground can pass
};

// A trip from one depot to one corridor destination.
struct Route {
    std::string name;
    double distanceKm = 0.0;
    int damagePercent = 0;
    bool flooded = false;
    bool blocked = false;
    double destinationLatitude = 0.0;
    double destinationLongitude = 0.0;
};

// [UNIT I: Inline Function] Builds a route and calculates its distance.
inline Route makeRoute(double originLatitude, double originLongitude, const Corridor& corridor) {
    Route route;
    route.name = corridor.name;
    route.distanceKm = Utils::calcDistanceKm(originLatitude, originLongitude, corridor.latitude,
                                             corridor.longitude);
    route.damagePercent = corridor.damagePercent;
    route.flooded = corridor.flooded;
    route.blocked = corridor.blocked;
    route.destinationLatitude = corridor.latitude;
    route.destinationLongitude = corridor.longitude;
    return route;
}

// A short description such as "damage 95%, blocked".
inline std::string describeCondition(const Route& route) {
    std::string text = "damage " + std::to_string(route.damagePercent) + "%";
    if (route.flooded) {
        text += ", flooded";
    } else {
        text += ", dry";
    }
    if (route.blocked) {
        text += ", BLOCKED";
    }
    return text;
}

}  // namespace Logistics
}  // namespace ReliefOps

#endif  // ERLHUB_ROUTE_H
