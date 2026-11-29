/*
 * ERL-HUB : Post-Earthquake Multi-Agency Emergency Relief Logistics Hub
 *
 * Usage:   erlhub           interactive menu
 *          erlhub --demo    run the full demonstration and exit
 */
#include <exception>
#include <iostream>
#include <string>

#include "Demo.h"
#include "Exceptions.h"
#include "IncidentCommander.h"
#include "InputUtils.h"
#include "Menu.h"
#include "ReliefHub.h"
#include "ReliefVehicle.h"
#include "Reports.h"

namespace {

// Runs the menu until the user chooses Exit or the input ends.
void runMenu() {
    namespace App = ReliefOps::App;

    ReliefOps::Logistics::ReliefHub hub;  // its destructor frees all memory
    hub.loadSampleData();
    ReliefOps::Logistics::IncidentCommander commander("R. Singh");
    std::cout << "\nSample data loaded: " << hub.getDepots().size() << " depots, "
              << hub.getFleet().size() << " vehicles, " << hub.getPendingRequests().size()
              << " pending requests.\n";

    bool running = true;
    while (running) {
        try {
            App::showMainMenu();
            const int choice = ReliefOps::Input::readInt("Select option", 0, 11);
            switch (choice) {
                case 1:
                    App::depotMenu(hub);
                    break;
                case 2:
                    App::restockMenu(hub);
                    break;
                case 3:
                    App::vehicleMenu(hub);
                    break;
                case 4:
                    App::createRequestMenu(hub);
                    break;
                case 5:
                    App::processQueueMenu(hub);
                    break;
                case 6:
                    App::overrideMenu(hub, commander);
                    break;
                case 7:
                    App::printAnalytics(std::cout, hub);
                    break;
                case 8:
                    App::storageMenu(hub);
                    break;
                case 9:
                    App::runPolymorphismDemo(hub.getFleet());
                    break;
                case 10:
                    App::runExceptionDemo();
                    break;
                case 11:
                    App::runFullDemo();
                    break;
                default:  // 0
                    running = false;
                    break;
            }
        } catch (const ReliefOps::Input::InputClosedException& e) {
            std::cout << "\nStopping because " << e.what() << ".\n";
            running = false;
        } catch (const ReliefOps::ReliefException& e) {  // [UNIT IV: catch by base reference]
            std::cout << "\n  [" << e.typeName() << "] " << e.what() << '\n';
        } catch (const std::exception& e) {
            std::cout << "\n  Unexpected error: " << e.what() << '\n';
        }
    }
    std::cout << "\nShutting down - freeing all vehicles and depots:\n";
}

}  // namespace

int main(int argc, char* argv[]) {
    try {
        if (argc > 1) {
            const std::string argument = argv[1];
            if (argument == "--demo") {
                return ReliefOps::App::runFullDemo() ? 0 : 1;
            }
            std::cout << "Usage: erlhub [--demo]\n";
            return argument == "--help" ? 0 : 2;
        }
        runMenu();  // the hub is destroyed when this function returns
        std::cout << "Operational vehicles remaining: "
                  << ReliefOps::Logistics::ReliefVehicle::getTotalOperationalVehicles()
                  << "\nGoodbye.\n";
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
