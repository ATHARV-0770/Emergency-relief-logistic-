#ifndef ERLHUB_DEMO_H
#define ERLHUB_DEMO_H

#include <vector>

#include "ReliefVehicle.h"

namespace ReliefOps {
namespace App {

// Menu option 9: polymorphism, containership, diamond problem, virtual destructors.
void runPolymorphismDemo(const std::vector<Logistics::ReliefVehicle*>& fleet);

// Menu option 10: triggers every custom exception on purpose.
void runExceptionDemo();

// Menu option 11 and "--demo": everything, using its own sample data.
// Returns true when every self-check passed.
bool runFullDemo();

}  // namespace App
}  // namespace ReliefOps

#endif  // ERLHUB_DEMO_H
