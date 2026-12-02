#include <iomanip>
#include <iostream>
#include "ParkingManager.h"
#include "ParkingSpaceFactory.h"

static void printSpaces(const ParkingManager& m) {
    for (const auto& s : m.getAllSpaces()) std::cout << "  " << s->describe() << "\n";
}

static void reserveAndPrint(ParkingManager& m, const ParkingReservation& r, bool disabled) {
    std::cout << "  " << r.toString() << "\n";
    ParkingSpace* space = m.reserve(r, disabled);
    if (space)
        std::cout << "    -> assigned " << space->getId() << ", cost " << std::fixed
                  << std::setprecision(2) << m.calculateCost(r) << " AMD ("
                  << r.getBilledHours() << " h)\n";
    else
        std::cout << "    -> no suitable space available\n";
}

int main() {
    ParkingManager manager;
    const std::string location = "Northern Avenue";

    // ---- Factory Pattern: create parking spaces ----
    manager.addSpace(ParkingSpaceFactory::createParkingSpace(ParkingSpaceType::Regular,  "R-01", location));
    manager.addSpace(ParkingSpaceFactory::createParkingSpace(ParkingSpaceType::Regular,  "R-02", location));
    manager.addSpace(ParkingSpaceFactory::createParkingSpace(ParkingSpaceType::Electric, "E-01", location));
    manager.addSpace(ParkingSpaceFactory::createParkingSpace(ParkingSpaceType::Disabled, "D-01", location));

    std::cout << "=== Parking spaces ===\n";
    printSpaces(manager);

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
    reserveAndPrint(manager, davit, false);
    reserveAndPrint(manager, lilit, true);

    std::cout << "\n=== Spaces after reservations ===\n";
    printSpaces(manager);

    std::cout << "\n=== Checkout ===\n";
    manager.checkout(davit);
    std::cout << "  " << davit.getDriverName() << " left; R-01 is free again.\n";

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
