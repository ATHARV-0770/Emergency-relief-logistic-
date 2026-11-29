#include "Menu.h"

#include <iostream>

#include "Cargo.h"
#include "Depot.h"
#include "InputUtils.h"
#include "Reports.h"
#include "Utils.h"
#include "Vehicles.h"

namespace ReliefOps {
namespace App {

using Inventory::CargoType;
using Inventory::DistributionDepot;
using Inventory::ReliefCargo;
using Logistics::IncidentCommander;
using Logistics::ReliefHub;
using Logistics::ReliefVehicle;

namespace {

const char* const LOG_FILE = "transit_logs.bin";
const char* const AUDIT_FILE = "manifest_audit.bin";

// Shows the depots and asks for one. Returns nullptr if the user cancels.
DistributionDepot* chooseDepot(ReliefHub& hub) {
    printDepotList(std::cout, hub.getDepots());
    while (true) {
        const int id = Input::readInt("Depot id (0 = cancel)", 0, DistributionDepot::MAX_ID);
        if (id == 0) {
            return nullptr;
        }
        DistributionDepot* depot = hub.findDepot(id);
        if (depot != nullptr) {
            return depot;
        }
        std::cout << "  No depot has that id.\n";
    }
}

ReliefVehicle* chooseVehicle(ReliefHub& hub, const std::string& prompt) {
    while (true) {
        const int id = Input::readInt(prompt + " (0 = cancel)", 0, ReliefVehicle::MAX_ID);
        if (id == 0) {
            return nullptr;
        }
        ReliefVehicle* vehicle = hub.findVehicle(id);
        if (vehicle != nullptr) {
            return vehicle;
        }
        std::cout << "  No vehicle has that id.\n";
    }
}

CargoType chooseCargoType() {
    std::cout << "Cargo types:\n";
    for (int i = 0; i < Inventory::CARGO_TYPE_COUNT; ++i) {
        std::cout << "  " << (i + 1) << ". "
                  << Inventory::cargoTypeToString(Inventory::cargoTypeFromIndex(i)) << '\n';
    }
    const int choice = Input::readInt("Cargo type", 1, Inventory::CARGO_TYPE_COUNT);
    return Inventory::cargoTypeFromIndex(choice - 1);
}

void addDepot(ReliefHub& hub) {
    const int id = Input::readInt("New depot id", 1, DistributionDepot::MAX_ID);
    if (hub.findDepot(id) != nullptr) {
        std::cout << "  A depot with that id already exists.\n";
        return;
    }
    const std::string name = Input::readLabel("Depot name", DistributionDepot::MAX_TEXT_LENGTH);
    const std::string location = Input::readLabel("Location", DistributionDepot::MAX_TEXT_LENGTH);
    const double latitude = Input::readDouble("Latitude", -90.0, 90.0);
    const double longitude = Input::readDouble("Longitude", -180.0, 180.0);
    const double capacity =
        Input::readDouble("Capacity in kg", 1.0, DistributionDepot::MAX_CAPACITY_KG);
    const DistributionDepot& depot =
        hub.createDepot(id, name, location, latitude, longitude, capacity);
    std::cout << "Depot '" << depot.getName() << "' added. Use option 2 to stock it.\n";
}

void createVehicle(ReliefHub& hub) {
    std::cout << "Vehicle types:\n"
              << "  1. Heavy all-terrain truck (GroundConvoy)\n"
              << "  2. Medical helicopter      (AerialTransport)\n"
              << "  3. Search-and-rescue quadcopter (AerialTransport)\n"
              << "  4. Amphibious boat         (AmphibiousCraft)\n"
              << "  5. Amphibious mobile medical unit (HYBRID)\n";
    const int type = Input::readInt("Type", 1, 5);
    const int id = Input::readInt("New vehicle id", 1, ReliefVehicle::MAX_ID);
    if (hub.findVehicle(id) != nullptr) {
        std::cout << "  A vehicle with that id already exists.\n";
        return;
    }
    const std::string name = Input::readLabel("Vehicle name", ReliefVehicle::MAX_NAME_LENGTH);
    const double fuel = Input::readDouble("Fuel in litres", 0.0, ReliefVehicle::MAX_FUEL);
    const double payload =
        Input::readDouble("Maximum payload in kg", 1.0, ReliefVehicle::MAX_PAYLOAD_LIMIT_KG);

    ReliefVehicle* vehicle = Logistics::makeVehicle(static_cast<Logistics::VehicleType>(type), id,
                                                    name, fuel, payload);
    hub.addVehicle(vehicle);  // the hub now owns the pointer
    std::cout << "Vehicle created:\n";
    vehicle->describe();  // [UNIT III: virtual call through base pointer]
}

}  // namespace

void showMainMenu() {
    std::cout << "\n=================== ERL-HUB : Emergency Relief Logistics ===================\n"
              << "  1. Add / view distribution depots\n"
              << "  2. Restock a depot (operator+=)\n"
              << "  3. Create / view / refuel vehicles\n"
              << "  4. Create a dispatch request (volume-based or medical triage)\n"
              << "  5. Process dispatch queue\n"
              << "  6. Incident Commander emergency override\n"
              << "  7. Show real-time analytics\n"
              << "  8. Save / load logs (binary files)\n"
              << "  9. Demonstrate polymorphism, diamond problem, virtual destructors\n"
              << " 10. Demonstrate exception handling\n"
              << " 11. RUN FULL AUTOMATIC DEMO (all 4 units)\n"
              << "  0. Exit\n"
              << "=============================================================================\n";
}

void depotMenu(ReliefHub& hub) {
    std::cout << "\n--- Depots ---\n 1. View all depots\n 2. View one depot's stock\n"
              << " 3. Add a depot\n 0. Back\n";
    const int choice = Input::readInt("Choice", 0, 3);
    if (choice == 1) {
        printDepotList(std::cout, hub.getDepots());
    } else if (choice == 2) {
        const DistributionDepot* depot = chooseDepot(hub);
        if (depot != nullptr) {
            std::cout << *depot;  // [UNIT II: operator<<]
        }
    } else if (choice == 3) {
        addDepot(hub);
    }
}

void restockMenu(ReliefHub& hub) {
    std::cout << "\n--- Restock a depot ---\n";
    DistributionDepot* depot = chooseDepot(hub);
    if (depot == nullptr) {
        return;
    }
    std::cout << *depot;
    std::cout << " 1. Add units to an item already stocked\n"
              << " 2. Add a new cargo item\n"
              << " 3. Type a cargo record (uses operator>>)\n 0. Back\n";
    const int choice = Input::readInt("Choice", 0, 3);
    if (choice == 0) {
        return;
    }

    ReliefCargo delivery;
    if (choice == 1) {
        const int cargoId = Input::readInt("Cargo id", 1, ReliefCargo::MAX_ID);
        delivery = depot->getStockRef(cargoId);  // throws if not stocked
        delivery.setQuantity(Input::readInt("Units to add", 1, ReliefCargo::MAX_QUANTITY));
    } else if (choice == 2) {
        delivery.setId(Input::readInt("Cargo id", 1, ReliefCargo::MAX_ID));
        delivery.setName(Input::readLabel("Cargo name", ReliefCargo::MAX_NAME_LENGTH));
        delivery.setType(chooseCargoType());
        delivery.setQuantity(Input::readInt("Quantity", 1, ReliefCargo::MAX_QUANTITY));
        delivery.setUnitWeightKg(
            Input::readDouble("Unit weight in kg", 0.1, ReliefCargo::MAX_UNIT_WEIGHT_KG));
        delivery.setPriority(Input::readInt("Priority (1 = critical)", 1, 5));
    } else {
        std::cout << "Format : id|name|TYPE|quantity|unitWeightKg|priority\n"
                  << "Example: 205|Tent Kit|THERMAL_BLANKET|20|8.5|3\n"
                  << "Record: " << std::flush;
        if (!(std::cin >> delivery)) {  // [UNIT II: operator>> reading from the console]
            if (std::cin.eof()) {
                throw Input::InputClosedException();
            }
            std::cin.clear();  // reset the failbit so that input keeps working
            std::cout << "  That record is not valid. Nothing was changed.\n";
            return;
        }
    }

    hub.restockDepot(depot->getDepotId(), delivery);  // [UNIT II: operator+=]
    std::cout << "Restocked successfully.\n" << *depot;
}

void vehicleMenu(ReliefHub& hub) {
    std::cout << "\n--- Vehicles ---\n 1. Create a vehicle\n 2. View fleet\n"
              << " 3. Describe fleet (virtual describe)\n 4. Refuel a vehicle\n 0. Back\n";
    const int choice = Input::readInt("Choice", 0, 4);
    if (choice == 1) {
        createVehicle(hub);
    } else if (choice == 2) {
        printFleet(std::cout, hub.getFleet());
    } else if (choice == 3) {
        for (std::size_t i = 0; i < hub.getFleet().size(); ++i) {
            hub.getFleet()[i]->describe();
        }
    } else if (choice == 4) {
        printFleet(std::cout, hub.getFleet());
        ReliefVehicle* vehicle = chooseVehicle(hub, "Vehicle id");
        if (vehicle != nullptr) {
            vehicle->refuel(Input::readDouble("Litres to add", 0.1, ReliefVehicle::MAX_FUEL));
            std::cout << vehicle->getName() << " now has "
                      << Utils::formatNumber(vehicle->getFuelLevel()) << " L.\n";
        }
    }
}

void createRequestMenu(ReliefHub& hub) {
    std::cout << "\n--- New dispatch request ---\n";
    DistributionDepot* depot = chooseDepot(hub);
    if (depot == nullptr) {
        return;
    }
    if (hub.getCorridors().empty()) {
        std::cout << "  No corridors are defined.\n";
        return;
    }
    printCorridors(std::cout, hub.getCorridors());
    const int corridor =
        Input::readInt("Destination number", 1, static_cast<int>(hub.getCorridors().size())) - 1;
    const CargoType type = chooseCargoType();
    std::cout << " 1. Volume-based payload\n 2. Priority emergency medical triage\n";
    const int mode = Input::readInt("Mode", 1, 2);

    int requestId = 0;
    if (mode == 1) {
        const double volume = Input::readDouble("Payload wanted in kg", 0.1, 100000.0);
        const int priority = Input::readInt("Priority (1 = critical)", 1, 5);
        requestId = hub.createVolumeRequest(depot->getDepotId(), corridor, type, volume, priority);
    } else {
        const int patients = Input::readInt("Number of patients", 1, 100000);
        const int priority = Input::readInt("Triage priority (1 = critical)", 1, 5);
        requestId =
            hub.createTriageRequest(depot->getDepotId(), corridor, type, patients, priority);
    }
    std::cout << "Request #" << requestId << " added to the priority queue.\n";
    printRequests(std::cout, hub.getPendingRequests());
}

void processQueueMenu(ReliefHub& hub) {
    std::cout << "\n--- Dispatch queue (most urgent first) ---\n";
    printRequests(std::cout, hub.getPendingRequests());
    std::cout << " 1. Process the next request (automatic vehicle choice)\n"
              << " 2. Process ALL requests\n"
              << " 3. Process the next request with a vehicle you choose\n"
              << " 4. View mission status\n 0. Back\n";
    const int choice = Input::readInt("Choice", 0, 4);
    if (choice == 1) {
        if (hub.getPendingRequests().empty()) {
            std::cout << "The dispatch queue is empty.\n";
            return;
        }
        Logistics::DispatchRequest handled;
        if (!hub.processNextRequest(handled, std::cout)) {
            if (Input::readYesNo("Keep this request in the queue?")) {
                hub.returnToQueue(handled);
            } else {
                hub.cancelRequest(handled.requestId);
            }
        }
    } else if (choice == 2) {
        hub.processAllRequests(std::cout);
    } else if (choice == 3) {
        if (hub.getPendingRequests().empty()) {
            std::cout << "The dispatch queue is empty.\n";
            return;
        }
        printFleet(std::cout, hub.getFleet());
        const ReliefVehicle* vehicle = chooseVehicle(hub, "Vehicle id");
        if (vehicle != nullptr) {
            hub.processNextWithVehicle(vehicle->getVehicleId(), std::cout);
        }
    } else if (choice == 4) {
        printMissions(std::cout, hub.getMissions());
    }
}

void overrideMenu(ReliefHub& hub, IncidentCommander& commander) {
    std::cout << "\n--- Incident Commander " << commander.getName()
              << " : critical triage override ---\n"
              << " 1. Force-load cargo onto a vehicle (ignores weight limit)\n"
              << " 2. Force-reassign cargo between two vehicles\n"
              << " 3. Change the priority of depot cargo\n"
              << " 4. Return a vehicle's cargo to a depot\n 0. Back\n";
    const int choice = Input::readInt("Choice", 0, 4);

    if (choice == 1) {
        DistributionDepot* depot = chooseDepot(hub);
        if (depot == nullptr) {
            return;
        }
        depot->printStock(std::cout);
        const int cargoId = Input::readInt("Cargo id", 1, ReliefCargo::MAX_ID);
        const int quantity = Input::readInt("Quantity", 1, ReliefCargo::MAX_QUANTITY);
        printFleet(std::cout, hub.getFleet());
        ReliefVehicle* vehicle = chooseVehicle(hub, "Vehicle id");
        if (vehicle == nullptr) {
            return;
        }
        const ReliefCargo moved =
            commander.emergencyOverride(*depot, *vehicle, cargoId, quantity);
        hub.recordOverride(*vehicle, depot->getDepotId(), moved.getTotalWeightKg(),
                           "force-load by " + commander.getName());
        commander.printPrivateReport(*depot, *vehicle);
        vehicle->getManifest().printTable(std::cout);
    } else if (choice == 2) {
        printFleet(std::cout, hub.getFleet());
        ReliefVehicle* from = chooseVehicle(hub, "Move FROM vehicle id");
        if (from == nullptr) {
            return;
        }
        if (from->getManifest().getManifestSize() == 0) {
            std::cout << "  That vehicle has no cargo. Use choice 1 to load it first.\n";
            return;
        }
        from->getManifest().printTable(std::cout);
        const int cargoId = Input::readInt("Cargo id", 1, ReliefCargo::MAX_ID);
        ReliefVehicle* to = chooseVehicle(hub, "Move TO vehicle id");
        if (to == nullptr) {
            return;
        }
        const double movedKg = commander.emergencyOverride(*from, *to, cargoId);
        hub.recordOverride(*to, 0, movedKg, "cargo reassigned from " + from->getName());
        to->getManifest().printTable(std::cout);
    } else if (choice == 3) {
        DistributionDepot* depot = chooseDepot(hub);
        if (depot == nullptr) {
            return;
        }
        depot->printStock(std::cout);
        const int cargoId = Input::readInt("Cargo id", 1, ReliefCargo::MAX_ID);
        const int priority = Input::readInt("New priority (1 = critical)", 1, 5);
        commander.emergencyOverride(*depot, cargoId, priority);
        depot->printStock(std::cout);
    } else if (choice == 4) {
        printFleet(std::cout, hub.getFleet());
        ReliefVehicle* vehicle = chooseVehicle(hub, "Vehicle id");
        if (vehicle == nullptr) {
            return;
        }
        DistributionDepot* depot = chooseDepot(hub);
        if (depot == nullptr) {
            return;
        }
        const double returnedKg = commander.emergencyOverride(*vehicle, *depot);
        hub.recordOverride(*vehicle, depot->getDepotId(), returnedKg, "cargo returned to depot");
        std::cout << "Returned " << Utils::formatNumber(returnedKg) << " kg to "
                  << depot->getName() << ".\n";
    }
}

void storageMenu(ReliefHub& hub) {
    std::cout << "\n--- Binary storage (" << LOG_FILE << ", " << AUDIT_FILE << ") ---\n"
              << " 1. Save logs (atomic update)\n 2. Load logs\n"
              << " 3. View transit logs\n 4. View manifest audit records\n 0. Back\n";
    const int choice = Input::readInt("Choice", 0, 4);
    if (choice == 1) {
        hub.saveRecords(LOG_FILE, AUDIT_FILE);
        std::cout << "Saved " << hub.getTransitLogs().size() << " transit log(s) and "
                  << hub.getAuditRecords().size() << " audit record(s).\n";
    } else if (choice == 2) {
        if (Input::readYesNo("Loading replaces the logs in memory. Continue?")) {
            hub.loadRecords(LOG_FILE, AUDIT_FILE);
            std::cout << "Loaded " << hub.getTransitLogs().size() << " transit log(s) and "
                      << hub.getAuditRecords().size() << " audit record(s).\n";
        }
    } else if (choice == 3) {
        printTransitLogs(std::cout, hub.getTransitLogs());
    } else if (choice == 4) {
        printAuditRecords(std::cout, hub.getAuditRecords());
    }
}

}  // namespace App
}  // namespace ReliefOps
