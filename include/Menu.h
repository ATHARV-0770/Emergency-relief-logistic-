#ifndef ERLHUB_MENU_H
#define ERLHUB_MENU_H

#include "IncidentCommander.h"
#include "ReliefHub.h"

// One function for each interactive menu option.
namespace ReliefOps {
namespace App {

void showMainMenu();
void depotMenu(Logistics::ReliefHub& hub);                                      // option 1
void restockMenu(Logistics::ReliefHub& hub);                                    // option 2
void vehicleMenu(Logistics::ReliefHub& hub);                                    // option 3
void createRequestMenu(Logistics::ReliefHub& hub);                              // option 4
void processQueueMenu(Logistics::ReliefHub& hub);                               // option 5
void overrideMenu(Logistics::ReliefHub& hub,
                  Logistics::IncidentCommander& commander);                     // option 6
void storageMenu(Logistics::ReliefHub& hub);                                    // option 8

}  // namespace App
}  // namespace ReliefOps

#endif  // ERLHUB_MENU_H
