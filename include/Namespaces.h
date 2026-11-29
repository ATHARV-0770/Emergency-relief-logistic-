#ifndef ERLHUB_NAMESPACES_H
#define ERLHUB_NAMESPACES_H

/*
 * [UNIT I: Namespaces]
 * All project code lives inside the top-level namespace ReliefOps.
 *
 *   ReliefOps::Inventory  -> cargo and distribution depots
 *   ReliefOps::Logistics  -> vehicles, routes, dispatch, incident commander
 *
 * Small helper namespaces (Utils, Manip, Storage, Input, App) keep the
 * support code separate.
 *
 * The forward declarations below let one class name another class (for
 * example in a "friend" line) without including its full header.
 */
namespace ReliefOps {

namespace Inventory {  // [UNIT I: Namespace ReliefOps::Inventory]
class ReliefCargo;
class DistributionDepot;
}  // namespace Inventory

namespace Logistics {  // [UNIT I: Namespace ReliefOps::Logistics]
class TransportVehicle;
class ReliefVehicle;
class IncidentCommander;
}  // namespace Logistics

}  // namespace ReliefOps

#endif  // ERLHUB_NAMESPACES_H
