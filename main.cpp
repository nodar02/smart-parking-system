#include <iomanip>
#include <iostream>
#include <memory>
#include <vector>
#include "ParkingManager.h"
#include "ParkingSensor.h"
#include "ParkingSpaceFactory.h"

static void reserveAndPrint(ParkingManager& m, const ParkingReservation& r, bool disabled) {
    std::cout << "  " << r.toString() << "\n";
    ParkingSpace* space = m.registerReservation(r, disabled);
    if (space)
        std::cout << "    -> assigned " << space->getId() << ", cost " << std::fixed
                  << std::setprecision(2) << m.calculateCost(r) << " AMD ("
                  << r.getBilledHours() << " h)\n";
    else
        std::cout << "    -> no suitable space available\n";
}

static const char* yesNo(bool b) { return b ? "yes" : "no"; }

int main() {
    // ---- Singleton Pattern: one manager for the whole application ----
    ParkingManager& manager = ParkingManager::getInstance();
    std::cout << "=== Singleton ===\n"
              << "  Same instance on every call: "
              << yesNo(&manager == &ParkingManager::getInstance()) << "\n";

    const std::string location = "Northern Avenue";

    // ---- Factory Pattern: create parking spaces ----
    // ---- Adapter Pattern: each space gets an old sensor wrapped in an adapter ----
    struct SpaceDef { ParkingSpaceType type; const char* id; };
    const std::vector<SpaceDef> defs = {
        {ParkingSpaceType::Regular,  "R-01"},
        {ParkingSpaceType::Regular,  "R-02"},
        {ParkingSpaceType::Regular,  "R-03"},
        {ParkingSpaceType::Electric, "E-01"},
        {ParkingSpaceType::Disabled, "D-01"},
    };
    std::vector<std::shared_ptr<OldParkingSensor>> oldSensors;
    for (const auto& d : defs) {
        auto space  = ParkingSpaceFactory::createParkingSpace(d.type, d.id, location);
        auto sensor = std::make_shared<OldParkingSensor>();
        space->attachSensor(std::make_shared<OldParkingSensorAdapter>(sensor));
        oldSensors.push_back(sensor);
        manager.addSpace(std::move(space));
    }

    // A car without a reservation is already standing on R-01; the old sensor detects it.
    oldSensors[0]->simulateVehicle(true);

    std::cout << "\n=== Adapter ===\n";
    OldParkingSensorAdapter adapter(oldSensors[0]);
    std::cout << "  OldParkingSensor::checkOccupied() on R-01 = " << yesNo(oldSensors[0]->checkOccupied()) << "\n"
              << "  ParkingSensor::isOccupied() via adapter    = " << yesNo(adapter.isOccupied()) << "\n";

    std::cout << "\n=== Parking information ===\n";
    manager.displayParkingInfo();

    // ---- Builder Pattern: create reservations ----
    DateTime now{2026, 12, 3, 9, 0};

    ParkingReservation anna = ParkingReservationBuilder()
        .driverName("Anna Petrosyan")
        .vehicleRegistrationNumber("35 AB 123")
        .parkingLocation(location)
        .entryTime(now)
        .expectedExitTime(now.plusMinutes(180))
        .vehicleType(VehicleType::ElectricCar)
        .build();

    ParkingReservation davit = ParkingReservationBuilder()
        .driverName("Davit Sargsyan")
        .vehicleRegistrationNumber("01 XY 777")
        .parkingLocation(location)
        .entryTime(now.plusMinutes(30))
        .expectedExitTime(now.plusMinutes(120))   // 1.5 h -> billed 2 h
        .vehicleType(VehicleType::Car)
        .build();

    ParkingReservation lilit = ParkingReservationBuilder()
        .driverName("Lilit Hakobyan")
        .vehicleRegistrationNumber("22 KL 456")
        .parkingLocation(location)
        .entryTime(now)
        .expectedExitTime(now.plusMinutes(240))
        .vehicleType(VehicleType::Van)
        .build();

    std::cout << "\n=== Reservations ===\n";
    reserveAndPrint(manager, anna, false);
    reserveAndPrint(manager, davit, false);   // R-01 is taken by the sensor -> R-02
    reserveAndPrint(manager, lilit, true);

    std::cout << "\n=== Availability ===\n";
    for (const char* id : {"R-01", "R-02", "R-03", "E-01"})
        std::cout << "  " << id << " available: " << yesNo(manager.checkAvailability(id)) << "\n";

    oldSensors[0]->simulateVehicle(false);
    std::cout << "  Car left R-01 (sensor) -> R-01 available: " << yesNo(manager.checkAvailability("R-01")) << "\n";

    std::cout << "\n=== Checkout ===\n";
    manager.checkout(davit);
    std::cout << "  " << davit.getDriverName() << " left; R-02 available: "
              << yesNo(manager.checkAvailability("R-02")) << "\n";

    std::cout << "\n=== Parking information ===\n";
    manager.displayParkingInfo();

    // ---- Builder validation ----
    std::cout << "\n=== Validation ===\n";
    try {
        ParkingReservationBuilder()
            .driverName("Test Driver")
            .vehicleRegistrationNumber("00 AA 000")
            .parkingLocation(location)
            .entryTime(now)
            .expectedExitTime(now.plusMinutes(-60))
            .build();
    } catch (const std::invalid_argument& e) {
        std::cout << "  Rejected: " << e.what() << "\n";
    }
    return 0;
}
