#ifndef ERLHUB_REPORTS_H
#define ERLHUB_REPORTS_H

#include <ostream>
#include <vector>

#include "Depot.h"
#include "Dispatch.h"
#include "FileStorage.h"
#include "ReliefHub.h"
#include "ReliefVehicle.h"
#include "Route.h"

// All table printing. Every table uses the user-defined manipulators.
namespace ReliefOps {
namespace App {

void printDepotList(std::ostream& os, const std::vector<Inventory::DistributionDepot*>& depots);
void printFleet(std::ostream& os, const std::vector<Logistics::ReliefVehicle*>& fleet);
void printCorridors(std::ostream& os, const std::vector<Logistics::Corridor>& corridors);
void printRequests(std::ostream& os, const std::vector<Logistics::DispatchRequest>& requests);
void printMissions(std::ostream& os, const std::vector<Logistics::Mission>& missions);
void printTransitLogs(std::ostream& os, const std::vector<Storage::TransitLogRecord>& records);
void printAuditRecords(std::ostream& os,
                       const std::vector<Storage::ManifestAuditRecord>& records);
void printCargoTotals(std::ostream& os, const Logistics::ReliefHub& hub);
void printAnalytics(std::ostream& os, const Logistics::ReliefHub& hub);

}  // namespace App
}  // namespace ReliefOps

#endif  // ERLHUB_REPORTS_H
