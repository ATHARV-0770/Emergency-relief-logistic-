// The automatic demonstration of every syllabus topic (menu options 9, 10, 11).
#include "Demo.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <filesystem>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <system_error>

#include "Cargo.h"
#include "Depot.h"
#include "Dispatch.h"
#include "Exceptions.h"
#include "FileStorage.h"
#include "IncidentCommander.h"
#include "Manipulators.h"
#include "PriorityDispatchQueue.h"
#include "ReliefHub.h"
#include "Reports.h"
#include "TransportVehicle.h"
#include "Utils.h"
#include "Vehicles.h"

namespace ReliefOps {
namespace App {

using Inventory::CargoType;
using Inventory::DistributionDepot;
using Inventory::ReliefCargo;
using Logistics::AerialTransport;
using Logistics::AmphibiousCraft;
using Logistics::AmphibiousMobileMedicalUnit;
using Logistics::DispatchRequest;
using Logistics::GroundConvoy;
using Logistics::IncidentCommander;
using Logistics::ReliefHub;
using Logistics::ReliefVehicle;
using Logistics::Route;
using Logistics::TransportVehicle;
using Manip::column;
using Manip::sectionTitle;
using Manip::tableDivider;
using Utils::formatNumber;

namespace {

int checksPassed = 0;
int checksFailed = 0;

// A tiny self-test: prints OK or FAIL so that mistakes are easy to see.
void check(bool condition, const std::string& label) {
    if (condition) {
        ++checksPassed;
        std::cout << "  [ OK ] " << label << '\n';
    } else {
        ++checksFailed;
        std::cout << "  [FAIL] " << label << '\n';
    }
}

void step(const std::string& title) {
    std::cout << "\n--- " << title << " ---\n";
}

// A made-up route for the demonstrations.
Route testRoute(const std::string& name, double km, int damage, bool flooded, bool blocked) {
    Route route;
    route.name = name;
    route.distanceKm = km;
    route.damagePercent = damage;
    route.flooded = flooded;
    route.blocked = blocked;
    route.destinationLatitude = 23.4;
    route.destinationLongitude = 70.0;
    return route;
}

// True when two lists of binary records are identical byte for byte.
template <typename Record>
bool sameRecords(const std::vector<Record>& a, const std::vector<Record>& b) {
    if (a.size() != b.size()) {
        return false;
    }
    for (std::size_t i = 0; i < a.size(); ++i) {
        if (std::memcmp(&a[i], &b[i], sizeof(Record)) != 0) {
            return false;
        }
    }
    return true;
}

std::string requestOrder(const std::vector<DispatchRequest>& requests) {
    std::string text;
    for (std::size_t i = 0; i < requests.size(); ++i) {
        if (i > 0) {
            text += " ";
        }
        text += "#" + std::to_string(requests[i].requestId) + "(P" +
                std::to_string(requests[i].priority) + ")";
    }
    return text;
}

// ================================== UNIT I ==================================

void demoUnit1(ReliefHub& hub) {
    std::cout << sectionTitle("UNIT I : Core Foundations & Call Semantics");

    step("I.1 Namespaces");
    // [UNIT I: Namespaces] fully qualified names
    ReliefOps::Inventory::DistributionDepot& alpha = hub.getDepot(101);
    std::cout << "  ReliefOps::Inventory::DistributionDepot -> " << alpha.getName() << '\n'
              << "  ReliefOps::Logistics::ReliefVehicle     -> "
              << hub.getFleet().front()->getName() << '\n';

    step("I.2 Function overloading: allocateSupplies()");
    const ReliefCargo byVolume =
        Logistics::allocateSupplies(alpha, CargoType::RATION_KIT, 600.0);
    std::cout << "  (a) volume 600 kg            -> " << byVolume << '\n';
    check(byVolume.getQuantity() == 50, "volume overload: 600 kg / 12 kg = 50 kits");
    const ReliefCargo byTriage =
        Logistics::allocateSupplies(alpha, CargoType::TRIAGE_MEDICINE, 10, 1);
    std::cout << "  (b) 10 patients, priority 1  -> " << byTriage << '\n';
    check(byTriage.getQuantity() == 24, "triage overload: 10 x 2 units + 20% critical reserve = 24");

    step("I.3 Call by reference and return by reference");
    ReliefCargo& rations = alpha.getStockRef(201);  // [UNIT I: Return by Reference]
    const int before = rations.getQuantity();
    Inventory::applyStockChange(rations, -25);  // [UNIT I: Call by Reference]
    std::cout << "  Stock of kits: " << before << " -> "
              << alpha.getStockRef(201).getQuantity() << " (changed through a reference)\n";
    check(alpha.getStockRef(201).getQuantity() == before - 25,
          "call by reference changed the depot's own object");
    Inventory::applyStockChange(rations, 25);  // put them back

    Logistics::Mission& mission = hub.getMission(1);  // [UNIT I: Return by Reference]
    Logistics::updateMissionStatus(mission, "BRIEFED", 21);
    check(hub.getMission(1).status == "BRIEFED" && &hub.getMission(1) == &mission,
          "getMission() returns the stored mission itself, not a copy");
    Logistics::updateMissionStatus(mission, "PENDING", 0);

    step("I.4 Inline utility functions");
    const double km = Utils::calcDistanceKm(23.25, 69.67, 23.38, 69.80);
    std::cout << "  calcDistanceKm    = " << formatNumber(km, 2) << " km\n"
              << "  calcFuelNeeded    = " << formatNumber(Utils::calcFuelNeeded(km, 0.45, 1.2), 2)
              << " L (truck, 20% damaged road)\n"
              << "  calcPayloadPercent= "
              << formatNumber(Utils::calcPayloadPercent(1200.0, 8000.0)) << " %\n";
    check(km > 15.0 && km < 25.0, "distance is in the expected range");
    check(std::fabs(Utils::calcPayloadPercent(1200.0, 8000.0) - 15.0) < 1e-9,
          "1200 kg of 8000 kg is 15 percent");

    step("I.5 Friend class: IncidentCommander critical triage override");
    IncidentCommander commander("R. Singh");
    ReliefVehicle& drone = *hub.findVehicle(12);
    const int medicineBefore = alpha.getStockRef(202).getQuantity();
    bool rejected = false;
    try {
        drone.loadCargo(Logistics::allocateSupplies(alpha, CargoType::TRIAGE_MEDICINE, 50.0));
    } catch (const CargoOverweightException& e) {
        rejected = true;
        std::cout << "  Normal loading refused: " << e.what() << '\n';
    }
    check(rejected, "public interface enforces the weight limit");

    commander.emergencyOverride(alpha, drone, 202, 20);  // [UNIT I: Friend Class]
    commander.printPrivateReport(alpha, drone);
    check(drone.getCurrentPayloadKg() > drone.getMaxPayloadKg(),
          "commander bypassed the weight limit (50 kg on a 25 kg drone)");
    commander.emergencyOverride(alpha, 204, 1);
    check(alpha.getStockRef(204).getPriority() == 1, "commander changed a private priority");
    commander.emergencyOverride(alpha, 204, 4);
    ReliefVehicle& helicopter = *hub.findVehicle(11);
    commander.emergencyOverride(drone, helicopter, 202);
    check(helicopter.getManifest().getManifestSize() == 1 &&
              drone.getManifest().getManifestSize() == 0,
          "commander reassigned cargo from the drone to the helicopter");
    commander.emergencyOverride(helicopter, alpha);
    check(alpha.getStockRef(202).getQuantity() == medicineBefore,
          "commander returned the cargo; depot stock is restored");
}

// ================================== UNIT II ==================================

void demoUnit2(ReliefHub& hub) {
    std::cout << sectionTitle("UNIT II : Encapsulation, Dynamic Memory & Operator Overloading");

    step("II.1 Encapsulation: setters validate private data");
    ReliefCargo sample(301, "Sample Tent", CargoType::THERMAL_BLANKET, 10, 8.0, 3);
    int refused = 0;
    try {
        sample.setQuantity(-5);
    } catch (const ValidationException& e) {
        ++refused;
        std::cout << "  " << e.what() << '\n';
    }
    try {
        sample.setPriority(9);
    } catch (const ValidationException& e) {
        ++refused;
        std::cout << "  " << e.what() << '\n';
    }
    check(refused == 2 && sample.getQuantity() == 10 && sample.getPriority() == 3,
          "bad values rejected and the object stayed unchanged");

    step("II.2 Constructors, deep copy, copy assignment, destructors (Rule of Three)");
    const ReliefCargo blankCargo;        // [UNIT II: Default Constructor]
    const DistributionDepot blankDepot;  // [UNIT II: Default Constructor]
    check(blankCargo.getQuantity() == 0 && blankDepot.getStock().empty(),
          "default constructors give safe starting values");
    {
        TransportVehicle empty;                          // default constructor
        TransportVehicle named("MF-NAMED");              // parameterized constructor
        TransportVehicle original("MF-ORIG", 1);         // dynamic constructor
        original.addCargo(sample);
        original.addCargo(ReliefCargo(202, "Trauma Triage Medicine",
                                      CargoType::TRIAGE_MEDICINE, 40, 2.5, 1));
        check(empty.getStorageAddress() == nullptr && named.getStorageAddress() == nullptr,
              "default and parameterized constructors allocate nothing yet");
        check(original.getManifestCapacity() == 2 && original.getManifestSize() == 2,
              "dynamic array grew from 1 to 2 slots with new[] / delete[]");

        TransportVehicle copy(original);  // [UNIT II: Copy Constructor]
        std::cout << "  original array at " << original.getStorageAddress() << ", copy array at "
                  << copy.getStorageAddress() << '\n';
        check(copy.getStorageAddress() != original.getStorageAddress() && copy == original,
              "deep copy: same contents in a different memory block");
        copy.removeCargo(202);
        check(original.getManifestSize() == 2 && copy.getManifestSize() == 1,
              "changing the copy does not change the original");

        TransportVehicle assigned("MF-TEMP", 5);
        assigned = original;  // [UNIT II: Copy Assignment]
        check(assigned == original && assigned.getStorageAddress() != original.getStorageAddress(),
              "copy assignment also makes a deep copy");
        const TransportVehicle& sameObject = assigned;
        assigned = sameObject;  // self-assignment
        check(assigned.getManifestSize() == 2, "self-assignment is safe");
        std::cout << "  Leaving the block - the destructors run now:\n";
    }

    step("II.3a operator+= (restock) and operator-= (departure)");
    DistributionDepot& bravo = hub.getDepot(102);
    const int start = bravo.getStockRef(201).getQuantity();
    ReliefCargo delivery = bravo.getStockRef(201);
    delivery.setQuantity(50);
    bravo += delivery;  // [UNIT II: operator+=]
    check(bravo.getStockRef(201).getQuantity() == start + 50, "+= merged 50 kits into the stock");
    bravo -= delivery;  // [UNIT II: operator-=]
    check(bravo.getStockRef(201).getQuantity() == start, "-= deducted 50 kits");
    delivery.setQuantity(100000);
    bool threw = false;
    try {
        bravo -= delivery;
    } catch (const InsufficientStockException& e) {
        threw = true;
        std::cout << "  " << e.what() << '\n';
    }
    check(threw && bravo.getStockRef(201).getQuantity() == start,
          "-= throws when stock is too low and changes nothing");

    step("II.3b operator== (identity and duplicate detection)");
    TransportVehicle first("MF-A", 2);
    TransportVehicle second("MF-B", 2);
    first.addCargo(sample);
    second.addCargo(sample);
    check(first == second, "two manifests with identical cargo are equal");
    check(second.containsCargo(sample), "duplicate cargo detected with operator==");
    second.addCargo(sample);  // duplicate -> merged
    check(second.getManifestSize() == 1 && second.getItem(0).getQuantity() == 20,
          "duplicate cargo merged into one line");
    check(!(first == second), "manifests differ after the quantity changed");

    step("II.3c operator<< and operator>> : serialization round trip");
    std::stringstream cargoStream;
    cargoStream << sample;  // [UNIT II: operator<<]
    std::cout << "  Serialized cargo: " << cargoStream.str() << '\n';
    ReliefCargo restored;
    cargoStream >> restored;  // [UNIT II: operator>>]
    check(restored == sample && restored.getName() == sample.getName() &&
              restored.getQuantity() == sample.getQuantity() &&
              restored.getPriority() == sample.getPriority(),
          "cargo restored exactly from text");

    first.addCargo(bravo.getStockRef(202));
    std::stringstream manifestStream;
    manifestStream << first;
    std::cout << manifestStream.str();
    TransportVehicle loaded;
    manifestStream >> loaded;
    check(!manifestStream.fail() && loaded == first && loaded.getManifestId() == "MF-A",
          "whole manifest restored from a std::stringstream");
    std::stringstream badStream("999|Broken|NOT_A_TYPE|x|y|z\n");
    ReliefCargo untouched = sample;
    badStream >> untouched;
    check(badStream.fail() && untouched == sample,
          "operator>> sets failbit on bad text and leaves the object unchanged");
    loaded.printTable(std::cout);

    step("II.4 Static members and static functions");
    const int vehicles = ReliefVehicle::getTotalOperationalVehicles();
    ReliefVehicle* extra = new GroundConvoy(90, "Temp-Truck", 50.0, 1000.0);
    std::cout << "  Operational vehicles: " << vehicles << " -> "
              << ReliefVehicle::getTotalOperationalVehicles() << " after new\n";
    check(ReliefVehicle::getTotalOperationalVehicles() == vehicles + 1,
          "static counter increased by the constructor");
    delete extra;
    check(ReliefVehicle::getTotalOperationalVehicles() == vehicles,
          "static counter decreased by the destructor");
    std::cout << "  Total dispatched tonnage so far: "
              << formatNumber(ReliefVehicle::getTotalDispatchedTonnage(), 3) << " t\n";
}

// ================================== UNIT III =================================

void demoPolymorphism(const std::vector<ReliefVehicle*>& fleet) {
    step("III.1 Runtime polymorphism: describe() through ReliefVehicle*");
    for (std::size_t i = 0; i < fleet.size(); ++i) {
        fleet[i]->describe();  // [UNIT III: Runtime Polymorphism]
    }

    step("III.2 Dynamic route evaluation: evaluateRoute() through ReliefVehicle*");
    const Route routes[3] = {testRoute("Damaged road", 30.0, 50, false, false),
                             testRoute("Flooded track", 30.0, 40, true, false),
                             testRoute("Blocked bridge", 30.0, 95, false, true)};
    std::cout << "Fuel needed in litres for a 30 km trip:\n" << tableDivider;
    std::cout << column(18) << "Vehicle" << column(25) << "Type" << column(16) << routes[0].name
              << column(16) << routes[1].name << routes[2].name << '\n'
              << tableDivider;
    for (std::size_t i = 0; i < fleet.size(); ++i) {
        const ReliefVehicle* vehicle = fleet[i];
        std::cout << column(18) << Utils::fitText(vehicle->getName(), 18) << column(25)
                  << vehicle->getTypeName();
        for (int r = 0; r < 3; ++r) {
            std::string cell = "cannot pass";
            if (vehicle->canTraverse(routes[r])) {                  // virtual
                cell = formatNumber(vehicle->evaluateRoute(routes[r]));  // virtual
            }
            std::cout << column(16) << cell;
        }
        std::cout << '\n';
    }
    std::cout << tableDivider;
}

void demoContainership() {
    step("III.3 Containership: GPSBeacon and EmergencyLifeSupportUnit are member objects");
    // The components work on their own ...
    Logistics::GPSBeacon beacon(23.25, 69.67, 80);
    beacon.update(23.40, 69.90, 65);
    Logistics::EmergencyLifeSupportUnit unit(90, 2);
    const bool activated = unit.activate();
    unit.useMedKit();
    std::cout << "  " << beacon.toString() << '\n' << "  " << unit.toString() << '\n';
    check(activated && unit.getMedKits() == 1, "life support activated and used one kit");

    // ... and vehicles own one of each ("has-a").
    AmphibiousMobileMedicalUnit medical(91, "Demo-Medic", 40.0, 500.0);
    medical.getGPS().update(23.30, 70.00, 88);  // [UNIT III: using a contained object]
    std::cout << "  Inside " << medical.getName() << ": " << medical.getGPS().toString() << " | "
              << medical.getLifeSupport().toString() << '\n';
    medical.activateLifeSupport();
    check(medical.getGPS().getSignalStrength() == 88, "the vehicle's own beacon was updated");
}

void demoDiamondAndDestructors() {
    step("III.4 Diamond problem solved with a virtual base class");
    const int before = ReliefVehicle::getTotalOperationalVehicles();
    AmphibiousMobileMedicalUnit* hybrid =
        new AmphibiousMobileMedicalUnit(92, "Diamond-AM", 100.0, 3000.0);
    check(ReliefVehicle::getTotalOperationalVehicles() == before + 1,
          "ReliefVehicle constructor ran only ONCE for the hybrid");

    GroundConvoy* asGround = hybrid;    // path 1
    AmphibiousCraft* asWater = hybrid;  // path 2
    ReliefVehicle* viaGround = asGround;
    ReliefVehicle* viaWater = asWater;
    std::cout << "  ReliefVehicle address via GroundConvoy    : "
              << static_cast<const void*>(viaGround) << '\n'
              << "  ReliefVehicle address via AmphibiousCraft : "
              << static_cast<const void*>(viaWater) << '\n';
    check(viaGround == viaWater, "only ONE shared ReliefVehicle sub-object exists");
    asGround->setFuelLevel(123.0);
    check(std::fabs(asWater->getFuelLevel() - 123.0) < 1e-9,
          "fuel changed through GroundConvoy is seen through AmphibiousCraft");

    step("III.5 Virtual destructors: deleting a fleet through ReliefVehicle*");
    std::vector<ReliefVehicle*> temporaryFleet;  // [UNIT III: base pointers]
    temporaryFleet.push_back(hybrid);
    temporaryFleet.push_back(new AerialTransport(93, "Demo-Heli", 100.0, 900.0,
                                                 AerialTransport::Kind::HELICOPTER));
    temporaryFleet.push_back(new GroundConvoy(94, "Demo-Truck", 100.0, 5000.0));
    temporaryFleet.push_back(new AmphibiousCraft(95, "Demo-Boat", 100.0, 1000.0));
    for (std::size_t i = 0; i < temporaryFleet.size(); ++i) {
        std::cout << "  delete ReliefVehicle* -> " << temporaryFleet[i]->getName() << '\n';
        delete temporaryFleet[i];  // [UNIT III: Virtual Destructor]
        temporaryFleet[i] = nullptr;
    }
    temporaryFleet.clear();
    check(ReliefVehicle::getTotalOperationalVehicles() == before,
          "every derived and base destructor ran; no vehicle left behind");
}

// ================================== UNIT IV ==================================

void demoStlAndTemplates(ReliefHub& hub) {
    step("IV.3 STL, functors and the PriorityDispatchQueue<T> template");
    std::vector<DispatchRequest> requests = hub.getPendingRequests();  // [UNIT IV: std::vector]
    std::reverse(requests.begin(), requests.end());
    std::cout << "  Before sort: " << requestOrder(requests) << '\n';
    std::sort(requests.begin(), requests.end(),
              Logistics::UrgentMedicalFirst());  // [UNIT IV: std::sort + Functor]
    std::cout << "  After sort : " << requestOrder(requests) << '\n';
    check(requests.size() == 6 && requests[0].requestId == 2 && requests[1].requestId == 5,
          "critical requests first; equal priority keeps arrival order");

    // The same template works with a completely different type.
    Logistics::PriorityDispatchQueue<int, std::less<int>> numbers;  // [UNIT IV: Template]
    numbers.push(5);
    numbers.push(1);
    numbers.push(3);
    std::cout << "  PriorityDispatchQueue<int>: size " << numbers.size() << ", peek "
              << numbers.peek() << '\n';
    const int one = numbers.pop();
    const int three = numbers.pop();
    const int five = numbers.pop();
    check(one == 1 && three == 3 && five == 5 && numbers.empty(),
          "template queue pops in priority order");
    bool threw = false;
    try {
        numbers.pop();
    } catch (const ReliefException& e) {
        threw = true;
        std::cout << "  " << e.what() << '\n';
    }
    check(threw, "popping an empty queue throws instead of crashing");

    std::cout << "  std::unordered_map of cargo totals:\n";
    printCargoTotals(std::cout, hub);
}

void demoDispatchFlow(ReliefHub& hub) {
    step("IV.4 Processing the dispatch queue (priority + exceptions + operator-=)");
    printRequests(std::cout, hub.getPendingRequests());
    const int stockBefore = hub.getDepot(103).getStockRef(202).getQuantity();
    hub.processAllRequests(std::cout);
    printMissions(std::cout, hub.getMissions());
    check(hub.getMission(6).status == "ON HOLD" && hub.getPendingRequests().size() == 1,
          "the impossible long-distance request is kept on hold");
    check(hub.getMission(2).status == "DISPATCHED" && hub.getMission(2).vehicleId == 11,
          "blocked corridor: only the helicopter could serve request #2");
    check(hub.getDepot(103).getStockRef(202).getQuantity() == stockBefore - 96,
          "depot stock was deducted by operator-=");
    check(ReliefVehicle::getTotalDispatchedTonnage() > 0.0, "tonnage analytics updated");

    std::cout << "\n  Refuel truck 21 and try the held request again:\n";
    hub.findVehicle(21)->refuel(200.0);
    hub.processAllRequests(std::cout);
    check(hub.getMission(6).status == "DISPATCHED" && hub.getPendingRequests().empty(),
          "after refuelling, request #6 was dispatched");
}

void demoBinaryStorage(ReliefHub& hub) {
    namespace fs = std::filesystem;
    step("IV.5 Binary persistence with std::fstream and atomic file update");
    const std::string logFile = "demo_transit_logs.bin";
    const std::string auditFile = "demo_manifest_audit.bin";
    const std::string brokenFile = "demo_truncated.bin";
    const std::string blocker = logFile + ".tmp";
    std::error_code ignored;
    fs::remove(blocker, ignored);

    try {
        hub.saveRecords(logFile, auditFile);
        const std::vector<Storage::TransitLogRecord> savedLogs = hub.getTransitLogs();
        const std::vector<Storage::ManifestAuditRecord> savedAudits = hub.getAuditRecords();
        const double savedTonnage = ReliefVehicle::getTotalDispatchedTonnage();
        std::cout << "  Saved " << savedLogs.size() << " logs and " << savedAudits.size()
                  << " audit records.\n";
        check(!fs::exists(logFile + ".tmp") && !fs::exists(auditFile + ".tmp"),
              "no temporary file left behind");

        hub.clearRecords();  // change the data in memory
        ReliefVehicle::setTotalDispatchedTonnage(0.0);
        check(hub.getTransitLogs().empty() && hub.getAuditRecords().empty(),
              "records cleared from memory");

        hub.loadRecords(logFile, auditFile);
        check(sameRecords(savedLogs, hub.getTransitLogs()), "transit logs restored exactly");
        check(sameRecords(savedAudits, hub.getAuditRecords()), "audit records restored exactly");
        check(std::fabs(ReliefVehicle::getTotalDispatchedTonnage() - savedTonnage) < 1e-9,
              "tonnage analytics rebuilt from the file");
        printTransitLogs(std::cout, hub.getTransitLogs());
        printAuditRecords(std::cout, hub.getAuditRecords());

        // Second save: the target files already exist and must be replaced.
        hub.saveRecords(logFile, auditFile);
        hub.loadRecords(logFile, auditFile);
        check(sameRecords(savedLogs, hub.getTransitLogs()),
              "saving over an existing file works (rename replaces it)");

        std::cout << "  Simulating a failed save (the .tmp path is blocked by a folder)...\n";
        fs::create_directory(blocker);
        hub.clearRecords();
        bool failedSafely = false;
        try {
            hub.saveRecords(logFile, auditFile);
        } catch (const FileStorageException& e) {
            failedSafely = true;
            std::cout << "  " << e.what() << '\n';
        }
        fs::remove(blocker, ignored);
        hub.loadRecords(logFile, auditFile);
        check(failedSafely && sameRecords(savedLogs, hub.getTransitLogs()),
              "atomic update: the old file survived the failed save");

        // A half-written file must be detected and must not damage memory.
        fs::copy_file(logFile, brokenFile, fs::copy_options::overwrite_existing);
        fs::resize_file(brokenFile, fs::file_size(brokenFile) - 10);
        std::vector<Storage::TransitLogRecord> target = savedLogs;
        bool detected = false;
        try {
            Storage::loadTransitLogs(brokenFile, target);
        } catch (const FileStorageException& e) {
            detected = true;
            std::cout << "  " << e.what() << '\n';
        }
        check(detected && sameRecords(target, savedLogs),
              "truncated file rejected; existing data untouched");

        detected = false;
        try {
            Storage::loadTransitLogs(auditFile, target);
        } catch (const FileStorageException& e) {
            detected = true;
            std::cout << "  " << e.what() << '\n';
        }
        check(detected, "file with the wrong magic number rejected");
    } catch (const std::exception& e) {
        std::cout << "  Storage demo problem: " << e.what() << '\n';
        check(false, "binary storage demonstration (is this folder writable?)");
    }

    fs::remove(blocker, ignored);
    fs::remove(logFile, ignored);
    fs::remove(auditFile, ignored);
    fs::remove(brokenFile, ignored);
}

}  // namespace

// Menu option 9.
void runPolymorphismDemo(const std::vector<ReliefVehicle*>& fleet) {
    demoPolymorphism(fleet);
    demoContainership();
    demoDiamondAndDestructors();
}

// Menu option 10.
void runExceptionDemo() {
    step("IV.1 Custom exceptions: each one is triggered on purpose");
    DistributionDepot depot(900, "Training Depot", "Drill Yard", 23.0, 70.0, 5000.0);
    depot += ReliefCargo(201, "Family Ration Kit", CargoType::RATION_KIT, 100, 12.0, 3);
    AerialTransport drone(96, "Drill-Drone", 60.0, 25.0, AerialTransport::Kind::QUADCOPTER);
    GroundConvoy truck(97, "Drill-Truck", 2.0, 8000.0);
    const Route goodRoad = testRoute("Drill highway", 100.0, 10, false, false);
    const Route blockedRoad = testRoute("Drill collapsed bridge", 10.0, 95, false, true);
    const ReliefCargo load = Logistics::allocateSupplies(depot, CargoType::RATION_KIT, 600.0);

    std::cout << "\n1) Overweight load\n";
    bool caught = false;
    try {  // [UNIT IV: try / throw / catch]
        Logistics::checkMissionFeasibility(drone, load, goodRoad);
    } catch (const CargoOverweightException& e) {  // catch the derived class for details
        caught = true;
        std::cout << "   Caught " << e.typeName() << ": " << e.what() << "\n   weight = "
                  << formatNumber(e.getWeightKg()) << ", limit = "
                  << formatNumber(e.getLimitKg()) << '\n';
    }
    check(caught, "CargoOverweightException");

    std::cout << "\n2) Not enough fuel for the distance\n";
    caught = false;
    try {
        Logistics::checkMissionFeasibility(truck, load, goodRoad);
    } catch (const FuelDepletionException& e) {
        caught = true;
        std::cout << "   Caught " << e.typeName() << ": " << e.what() << '\n';
    }
    check(caught, "FuelDepletionException");

    std::cout << "\n3) Damaged / blocked corridor\n";
    caught = false;
    try {
        Logistics::checkMissionFeasibility(truck, load, blockedRoad);
    } catch (const DamagedCorridorException& e) {
        caught = true;
        std::cout << "   Caught " << e.typeName() << ": " << e.what() << "\n   corridor = "
                  << e.getRouteName() << ", damage = " << e.getDamagePercent() << "%\n";
    }
    check(caught, "DamagedCorridorException");

    std::cout << "\n4) One catch block by BASE REFERENCE handles every ReliefException\n";
    int handled = 0;
    for (int attempt = 0; attempt < 5; ++attempt) {
        try {
            if (attempt == 0) {
                Logistics::checkMissionFeasibility(drone, load, goodRoad);
            } else if (attempt == 1) {
                truck.consumeFuel(500.0);
            } else if (attempt == 2) {
                ReliefCargo tooMany = load;
                tooMany.setQuantity(5000);
                depot -= tooMany;  // InsufficientStockException
            } else if (attempt == 3) {
                truck.setFuelLevel(-1.0);  // ValidationException
            } else {
                std::vector<Storage::TransitLogRecord> records;
                Storage::loadTransitLogs("no_such_folder/missing.bin", records);
            }
        } catch (const ReliefException& e) {  // [UNIT IV: catch by base-class reference]
            ++handled;
            std::cout << "   [" << e.typeName() << "] " << e.what() << '\n';
        }
    }
    check(handled == 5, "five different exceptions handled by one base-class catch");

    std::cout << "\n5) Our exceptions are also std::exception objects\n";
    caught = false;
    try {
        truck.checkPayload(9000.0);
    } catch (const std::exception& e) {
        caught = true;
        std::cout << "   Caught as std::exception: " << e.what() << '\n';
    }
    check(caught, "custom exception caught as std::exception");
    std::cout << "\n(Drill vehicles are destroyed automatically as this function ends.)\n";
}

// Menu option 11 and --demo.
bool runFullDemo() {
    checksPassed = 0;
    checksFailed = 0;
    const int vehiclesBefore = ReliefVehicle::getTotalOperationalVehicles();
    const double tonnageBefore = ReliefVehicle::getTotalDispatchedTonnage();
    ReliefVehicle::setTotalDispatchedTonnage(0.0);

    std::cout << sectionTitle("ERL-HUB : FULL AUTOMATIC DEMONSTRATION");
    try {
        {
            ReliefHub hub;  // the demo uses its own data and does not touch yours
            hub.loadSampleData();
            printDepotList(std::cout, hub.getDepots());
            printFleet(std::cout, hub.getFleet());
            printCorridors(std::cout, hub.getCorridors());

            demoUnit1(hub);
            demoUnit2(hub);

            std::cout << sectionTitle("UNIT III : Inheritance, Containership & Polymorphism");
            runPolymorphismDemo(hub.getFleet());

            std::cout << sectionTitle(
                "UNIT IV : Streams, Persistence, Exception Safety & STL");
            runExceptionDemo();
            step("IV.2 User-defined manipulators: tableHeader, tableDivider, column()");
            std::cout << hub.getDepot(101);
            demoStlAndTemplates(hub);
            demoDispatchFlow(hub);
            demoBinaryStorage(hub);

            std::cout << sectionTitle("Real-time analytics (static members)");
            printAnalytics(std::cout, hub);

            std::cout << sectionTitle("Cleanup : fleet deallocation through ReliefVehicle*");
        }  // hub is destroyed here
        check(ReliefVehicle::getTotalOperationalVehicles() == vehiclesBefore,
              "all demo vehicles were destroyed");
    } catch (const std::exception& e) {
        std::cout << "Unexpected error: " << e.what() << '\n';
        check(false, "demo ran to the end");
    }
    ReliefVehicle::setTotalDispatchedTonnage(tonnageBefore);

    std::cout << sectionTitle("DEMO FINISHED") << "Self-checks passed: " << checksPassed
              << ", failed: " << checksFailed << '\n';
    return checksFailed == 0;
}

}  // namespace App
}  // namespace ReliefOps
