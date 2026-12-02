# Smart Parking Management System (Assignment 8), C++

![Build](https://github.com/nodar02/smart-parking-system/actions/workflows/build.yml/badge.svg)

C++17, standard library only.

## Build & run
    g++ -std=c++17 -Wall -Wextra -o parking main.cpp
    ./parking

## Patterns
- **Builder**: `ParkingReservationBuilder` (in ParkingReservation.h) sets driver name,
  registration number, location, entry time, expected exit time and vehicle type with
  chained calls; `build()` validates them. `ParkingReservation`'s constructor is private
  (builder is a friend), so the builder is the only way to create one.
- **Factory**: `ParkingSpaceFactory::createParkingSpace(type, id, location)` returns a
  `std::unique_ptr<ParkingSpace>` backed by `RegularParkingSpace`,
  `ElectricVehicleParkingSpace` or `DisabledParkingSpace`. `ParkingSpace` is the common
  interface (pure virtual class).

## Files
- Types.h: enums + small DateTime
- ParkingSpace.h: interface, AbstractParkingSpace, 3 concrete spaces
- ParkingSpaceFactory.h: factory
- ParkingReservation.h: reservation + builder
- ParkingManager.h: finds and reserves spaces
- main.cpp: demo
