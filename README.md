# ERL-HUB: Post-Earthquake Multi-Agency Emergency Relief Logistics Hub

A menu-driven C++17 console application for the course *Object-Oriented Programming in C++*.

## 1. Overview

After a major earthquake, disaster response forces, relief convoys and medical teams set up
regional field hubs. ERL-HUB lets a coordinator:

- manage **distribution depots** and their supplies (ration kits, trauma triage medicine, clean
  water tanks, thermal blankets);
- manage a **mixed fleet** (heavy trucks, medical helicopters, rescue quadcopters, amphibious
  boats and a hybrid amphibious medical unit);
- create **dispatch requests** that wait in a **priority queue** (most urgent first);
- send them over damaged, flooded or blocked corridors, with weight and fuel checks;
- use an **Incident Commander override** in critical cases;
- view **analytics**, and **save / load** transit logs and manifest audit records in binary files.

Only the C++17 standard library is used. There is no OS-specific code, and no smart pointers,
lambdas or threads.

## 2. Folder tree

```
erl-hub/
├── include/
│   ├── Namespaces.h             namespace layout and forward declarations
│   ├── Utils.h                  inline utility functions
│   ├── Exceptions.h             custom exception hierarchy
│   ├── Manipulators.h           user-defined I/O manipulators
│   ├── Cargo.h                  CargoType, ReliefCargo
│   ├── Depot.h                  DistributionDepot
│   ├── TransportVehicle.h       dynamic manifest (Rule of Three)
│   ├── Components.h             GPSBeacon, EmergencyLifeSupportUnit
│   ├── Route.h                  Corridor, Route
│   ├── ReliefVehicle.h          abstract base class, static analytics
│   ├── Vehicles.h               Aerial, Ground, Amphibious, Hybrid classes
│   ├── IncidentCommander.h      friend class
│   ├── PriorityDispatchQueue.h  template class (header only)
│   ├── Dispatch.h               requests, missions, functors, allocateSupplies
│   ├── FileStorage.h            binary record formats
│   ├── ReliefHub.h              control room that owns depots and fleet
│   ├── Reports.h                table printing
│   ├── InputUtils.h             validated keyboard input
│   ├── Menu.h                   menu options 1-8
│   └── Demo.h                   menu options 9-11
├── src/
│   ├── main.cpp                 main menu and --demo flag
│   ├── Exceptions.cpp      Manipulators.cpp   Cargo.cpp          Depot.cpp
│   ├── TransportVehicle.cpp Components.cpp    ReliefVehicle.cpp  Vehicles.cpp
│   ├── IncidentCommander.cpp Dispatch.cpp     FileStorage.cpp    ReliefHub.cpp
│   ├── SampleData.cpp      Reports.cpp        InputUtils.cpp     Menu.cpp
│   └── Demo.cpp
├── Makefile
├── build.bat
├── README.md
└── VIVA_NOTES.md
```

## 3. Build and run

**Requirement:** a compiler with C++17 and `<filesystem>`: GCC 9 or newer, or a recent Clang /
Apple Clang (macOS 10.15 or newer).

Run all commands inside the `erl-hub` folder.

### Windows (MinGW-w64)

```bat
build.bat
erlhub.exe
erlhub.exe --demo
```

In PowerShell type `.\build.bat`, `.\erlhub.exe`. With `make` installed:

```bat
mingw32-make
mingw32-make run
mingw32-make demo
mingw32-make clean
```

Both Windows builds add `-static`, so the program does not depend on which MinGW DLLs are in
`PATH`. (Without it, running from Git Bash can fail silently with exit code 127.) If your MinGW
has no static libraries, delete `-static` from `build.bat` / `Makefile`.

Old "MinGW.org" GCC 6 installations are **not** supported.

### Linux

```bash
make
./erlhub
./erlhub --demo
make clean
```

### macOS

Install the command line tools once (`xcode-select --install`), then use the same commands as
Linux. (`g++` on macOS is Apple Clang.)

### Manual compile (any system)

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/*.cpp -o erlhub
```

(`src/*.cpp` needs a Unix-style shell. In Windows `cmd`, use `build.bat`.)

### Optional memory check (Linux / macOS)

```bash
g++ -std=c++17 -g -fsanitize=address,undefined -Iinclude src/*.cpp -o erlhub_asan
./erlhub_asan --demo
```

## 4. Menu guide

| No. | Option | What it does | Try this |
|----:|--------|--------------|----------|
| 1 | Add / view depots | List depots, view stock, add a depot | View depot `101` |
| 2 | Restock a depot | `operator+=`; add units, a new item, or type a record read by `operator>>` | `205\|Tent Kit\|THERMAL_BLANKET\|20\|8.5\|3` |
| 3 | Vehicles | Create (5 types), view, describe, refuel | Refuel vehicle `21` |
| 4 | Create dispatch request | Volume-based or medical triage (overloaded `allocateSupplies`) | 40 patients, priority 1 |
| 5 | Process queue | Next / all / next with a chosen vehicle; mission status | "Process ALL" |
| 6 | Commander override | Force-load, reassign, change priority, return cargo | Put 20 units of `202` on drone `12` |
| 7 | Analytics | Static counters, cargo totals, fleet | |
| 8 | Save / load | Binary files `transit_logs.bin`, `manifest_audit.bin` | Save, exit, restart, load |
| 9 | Polymorphism demo | Virtual calls, containership, diamond, virtual destructors | |
| 10 | Exception demo | Triggers every custom exception | |
| 11 | Full automatic demo | All four units with self-checks, using separate sample data | |
| 0 | Exit | Frees all memory (destructor messages appear) | |

In sub-menus, `0` means back or cancel. Wrong input is rejected and asked again. If the input
stream ends, the program exits cleanly.

**Preloaded data:** depots `101`-`103`; cargo `201`-`204`; vehicles `11`, `12`, `21`, `22`, `31`,
`41`; 5 corridors; 6 dispatch requests. Request #6 is deliberately impossible until truck `21` is
refuelled.

## 5. Syllabus requirement map

Every use is also marked in the code with a comment such as `// [UNIT II: Copy Constructor]`.
Search the project for `[UNIT` to jump between them.

### Unit I: Core Foundations & Call Semantics

| Requirement | File | Class / function |
|-------------|------|------------------|
| Namespace `ReliefOps::Logistics` | `include/Namespaces.h`, all vehicle/dispatch headers | vehicles, routes, dispatch, commander |
| Namespace `ReliefOps::Inventory` | `include/Cargo.h`, `include/Depot.h` | `ReliefCargo`, `DistributionDepot` |
| Overload (a): volume-based | `include/Dispatch.h`, `src/Dispatch.cpp` | `allocateSupplies(depot, type, double volumeKg)` |
| Overload (b): medical triage | `include/Dispatch.h`, `src/Dispatch.cpp` | `allocateSupplies(depot, type, int patients, int priority)` |
| Overloads used | `src/ReliefHub.cpp` | `createVolumeRequest()`, `createTriageRequest()` |
| Call by reference (stock) | `src/Cargo.cpp` | `Inventory::applyStockChange(ReliefCargo&, int)` |
| Call by reference (mission) | `src/Dispatch.cpp` | `updateMissionStatus(Mission&, ...)` |
| Return by reference | `src/Depot.cpp` | `DistributionDepot::getStockRef()`, `operator+=`, `operator-=` |
| Return by reference (mission) | `src/ReliefHub.cpp` | `ReliefHub::getMission(int)` |
| Reference returns shown in use | `src/Demo.cpp` | `demoUnit1()` step I.3 |
| Inline utility functions | `include/Utils.h`, `include/Route.h` | `calcDistanceKm`, `calcFuelNeeded`, `calcPayloadPercent`, `makeRoute` |
| Friend class declarations | `Cargo.h`, `Depot.h`, `TransportVehicle.h`, `ReliefVehicle.h` | `friend class IncidentCommander` |
| `emergencyOverride()` | `src/IncidentCommander.cpp` | four overloads; override 1 bypasses the weight limit |

### Unit II: Encapsulation, Dynamic Memory & Operator Overloading

| Requirement | File | Class / function |
|-------------|------|------------------|
| `ReliefCargo` with private data, validating setters | `Cargo.h/.cpp` | `setId`, `setName`, `setQuantity`, `setUnitWeightKg`, `setPriority` |
| `DistributionDepot` (vector stock, capacity) | `Depot.h/.cpp` | `DistributionDepot` |
| `TransportVehicle` with `new[]` / `delete[]` | `TransportVehicle.h/.cpp` | `items_`, `manifestSize_`, `manifestCapacity_`, `addCargo()` |
| Static data members | `ReliefVehicle.h/.cpp` | `totalDispatchedTonnage_`, `totalOperationalVehicles_` |
| Static functions | `ReliefVehicle.cpp` | `getTotalDispatchedTonnage()`, `getTotalOperationalVehicles()` |
| Analytics screen | `src/Reports.cpp` | `printAnalytics()` |
| Default / parameterized constructors | `Cargo.cpp`, `Depot.cpp`, `TransportVehicle.cpp` | constructors |
| Dynamic constructor | `TransportVehicle.cpp` | `TransportVehicle(id, capacity)` |
| Deep-copy constructor | `TransportVehicle.cpp` | `TransportVehicle(const TransportVehicle&)`, `cloneArray()` |
| Copy assignment (self-safe) | `TransportVehicle.cpp` | `operator=` |
| Destructor with message | `TransportVehicle.cpp` | `~TransportVehicle()` |
| `operator+=` restock | `Depot.cpp` | `DistributionDepot::operator+=` |
| `operator-=` deduct, throws | `Depot.cpp`, `ReliefHub.cpp` | `operator-=`, used in `dispatchWithVehicle()` |
| `operator==` cargo | `Cargo.cpp` | `ReliefCargo::operator==` |
| `operator==` manifest, duplicate check | `TransportVehicle.cpp` | `operator==`, `containsCargo()`, `addCargo()` |
| `operator<<` / `>>` cargo | `Cargo.cpp` | friend operators (console, string stream) |
| `operator<<` manifest / depot | `TransportVehicle.cpp`, `Depot.cpp` | friend operators |
| Text serialization round trip | `TransportVehicle.cpp`, `Demo.cpp` | `operator<<`, `operator>>`, step II.3c |
| Console input with `>>` | `src/Menu.cpp` | `restockMenu()` choice 3 |

### Unit III: Inheritance, Containership & Polymorphism

| Requirement | File | Class / function |
|-------------|------|------------------|
| Abstract base class | `ReliefVehicle.h` | `ReliefVehicle` (pure virtual `evaluateRoute`, `describe`, ...) |
| Virtual destructor | `ReliefVehicle.h/.cpp` | `virtual ~ReliefVehicle()` |
| Aerial transport | `Vehicles.h/.cpp` | `AerialTransport` (helicopter / quadcopter) |
| Ground convoy | `Vehicles.h/.cpp` | `GroundConvoy` |
| Amphibious craft | `Vehicles.h/.cpp` | `AmphibiousCraft` |
| Hybrid vehicle | `Vehicles.h/.cpp` | `AmphibiousMobileMedicalUnit` |
| Virtual inheritance + explanation | `Vehicles.h` | comment block; `virtual public ReliefVehicle` |
| Proof of one base sub-object | `Demo.cpp` | `demoDiamondAndDestructors()` |
| Containership | `Components.h`, `ReliefVehicle.h`, `Vehicles.h` | `gps_`, `lifeSupport_`, `manifest_` |
| `std::vector<ReliefVehicle*>` fleet | `ReliefHub.h` | `fleet_` |
| Runtime polymorphism | `Dispatch.cpp`, `Demo.cpp` | `checkMissionFeasibility()`, `demoPolymorphism()` |
| Deletion through base pointer | `ReliefHub.cpp`, `Demo.cpp` | `~ReliefHub()`, step III.5 |

### Unit IV: Streams, Persistence, Exceptions & STL

| Requirement | File | Class / function |
|-------------|------|------------------|
| Exception base class | `Exceptions.h/.cpp` | `ReliefException : std::exception`, `what()` |
| Derived exceptions with details | `Exceptions.h/.cpp` | `CargoOverweightException`, `FuelDepletionException`, `DamagedCorridorException` (plus `InsufficientStock`, `Validation`, `FileStorage`) |
| Thrown in the real dispatch flow | `Dispatch.cpp`, `ReliefVehicle.cpp` | `checkMissionFeasibility()`, `checkPayload()`, `checkFuel()` |
| Caught by base reference | `ReliefHub.cpp`, `main.cpp` | `processNextRequest()`, `runMenu()` |
| Exception safety (rollback) | `ReliefHub.cpp` | `dispatchWithVehicle()` |
| Binary `std::fstream` save / load | `FileStorage.cpp` | `saveRecords()`, `loadRecords()` |
| Fixed-size plain structs | `FileStorage.h` | `TransitLogRecord`, `ManifestAuditRecord` |
| Header: magic number + count, validated | `FileStorage.h/.cpp` | `FileHeader`, `loadRecords()` |
| Atomic update (`.tmp` + rename) | `FileStorage.cpp` | `saveRecords()`, `replaceFile()` |
| Template class | `PriorityDispatchQueue.h` | `PriorityDispatchQueue<T, Compare>` |
| Functors | `Dispatch.h` | `UrgentMedicalFirst`, `EconomicalVehicleFirst` |
| `std::sort` with functor | `PriorityDispatchQueue.h`, `ReliefHub.cpp`, `Demo.cpp` | `push()`, `processNextRequest()` |
| `std::vector` | `ReliefHub.h` | fleet, depots, missions, logs |
| `std::unordered_map` | `ReliefHub.h/.cpp` | `depotIndex_`, `getCargoTotals()` |
| Manipulators | `Manipulators.h/.cpp` | `tableHeader`, `tableDivider`, `column(w)`, `sectionTitle(text)` |
| Tabular printing | `Reports.cpp`, `Cargo.cpp`, `Depot.cpp` | all `print...` functions |

## 6. Design decisions and assumptions

1. **Priority:** 1 = critical (most urgent), 5 = routine. Equal priority is first come, first served.
2. **Volume-based payload** is given as a mass in kg; units = payload / unit weight (rounded down).
3. **Triage units:** ration 1 per patient, medicine 2, blanket 2, water tank 1 per 50 people.
   Priority 1 adds a 20% reserve.
4. `allocateSupplies` only *prepares* a load. Stock is deducted at departure by `operator-=`, so
   competing requests can run out of stock.
5. **Automatic vehicle choice:** vehicles are tried from the lowest to the highest fuel use per km.
   Each rejection is printed with its exception.
6. **Dispatch is instantaneous.** One-way fuel is used, the GPS moves to the destination, and the
   cargo is unloaded on delivery.
7. **Distances** are straight-line (haversine) from the depot to the destination.
8. **Route rules:** trucks need a dry, unblocked corridor with damage below 90%; boats need a
   flooded, unblocked corridor; the hybrid can use either; aircraft ignore ground conditions.
9. **Commander override** bypasses the weight limit but cannot create supplies. An overloaded
   vehicle fails the normal weight check until its cargo is moved or returned (option 6).
10. **Static analytics** live in `ReliefVehicle`. Tonnage is in metric tonnes and is rebuilt from
    the transit logs after a load.
11. **Persistence covers transit logs and audit records only**, as the requirements ask. Depot
    stock, fleet, queue and mission status restart from the sample data.
12. Each binary file is replaced atomically **on its own**; the two files are not one transaction.
    Standard C++ has no "force to disk" call, so a power cut at the wrong moment is not covered.
13. Binary files are meant to be read by the same build on the same kind of computer (record
    layout can differ between platforms; the header check rejects a different record size).
14. If an old MinGW library cannot rename over an existing file, `replaceFile()` falls back to a
    backup-and-rename sequence (`.bak`).
15. Destructor messages are printed on purpose, so that object destruction is visible.

## 7. Testing

Verified on **Windows 11 with MinGW-w64 GCC 15.2**:

- builds with `-std=c++17 -Wall -Wextra -pedantic` with no warnings;
- `--demo` passes all 60 self-checks and returns exit code 0 (1 if any check fails);
- undefined-behaviour check with `-fsanitize=undefined` (trap mode) and the checked standard
  library: no failures;
- memory check with a temporary allocation tracker: no leaks, double frees, mismatched
  `delete`, overflows or writes after free;
- scripted menu runs with invalid input and early end of input: no crash or endless loop;
- save in one run, load in the next: identical log table.

AddressSanitizer is not included in this MinGW toolchain, and Linux and macOS builds have not
been run.

## 8. Sample output (from `erlhub --demo`, shortened)

```
--- I.2 Function overloading: allocateSupplies() ---
  (a) volume 600 kg            -> 201|Family Ration Kit|RATION_KIT|50|12|3
  [ OK ] volume overload: 600 kg / 12 kg = 50 kits
  (b) 10 patients, priority 1  -> 202|Trauma Triage Medicine|TRIAGE_MEDICINE|24|2.5|1
  [ OK ] triage overload: 10 x 2 units + 20% critical reserve = 24

--- III.4 Diamond problem solved with a virtual base class ---
  [ OK ] ReliefVehicle constructor ran only ONCE for the hybrid
  ReliefVehicle address via GroundConvoy    : 0x186214bfd20
  ReliefVehicle address via AmphibiousCraft : 0x186214bfd20
  [ OK ] only ONE shared ReliefVehicle sub-object exists

  delete ReliefVehicle* -> Diamond-AM
    [dtor] ~AmphibiousMobileMedicalUnit : Diamond-AM
    [dtor] ~AmphibiousCraft     : Diamond-AM
    [dtor] ~GroundConvoy        : Diamond-AM
    [dtor] ~ReliefVehicle       : Diamond-AM (base part, destroyed once)
    [dtor] ~TransportVehicle    : manifest MF-92 (delete[] of 4 slots)

Request #2 [P1, medical triage] 96 x Trauma Triage Medicine (240.0 kg) -> Old Town (collapsed bridge), 29.6 km
  skip Shakti-T1 -> [DamagedCorridorException] Corridor 'Old Town (collapsed bridge)' unusable: Heavy All-Terrain Truck cannot pass (damage 95%, dry, BLOCKED)
  ...
  skip Netra-Q1 -> [CargoOverweightException] Overweight: Netra-Q1 would carry 240.0 kg but the limit is 25.0 kg
  DISPATCHED with Garuda-H1 (Medical Helicopter), fuel left 711.1 L

+------------------------------------------------------------------------------------------+
Mission  Pri   Destination                       Km        Status        Vehicle
+------------------------------------------------------------------------------------------+
1        P3    Rampur Village (highway)          19.6      DISPATCHED    21
2        P1    Old Town (collapsed bridge)       29.6      DISPATCHED    11
3        P2    Riverside Camp (flooded)          20.1      DISPATCHED    41
4        P4    Hill School (cracked road)        20.7      DISPATCHED    21
5        P1    Riverside Camp (flooded)          20.1      DISPATCHED    31
6        P5    Coastal Village (far south)       161.1     ON HOLD       -
+------------------------------------------------------------------------------------------+

  Simulating a failed save (the .tmp path is blocked by a folder)...
  File error: cannot create 'demo_transit_logs.bin.tmp'; the old file was kept
  [ OK ] atomic update: the old file survived the failed save

Self-checks passed: 60, failed: 0
```
