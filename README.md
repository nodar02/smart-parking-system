# Smart Parking Management System (Assignment 8), C++

![Build](https://github.com/nodar02/smart-parking-system/actions/workflows/build.yml/badge.svg)

C++17, standard library only.

## Build & run
    g++ -std=c++17 -Wall -Wextra -o parking main.cpp
    ./parking

### Visual Studio (2022 or 2026)
Open `SmartParkingSystem.sln`, choose `Debug | x64` and press **Ctrl+F5**.
The project is set to C++17 and compiles `app.rc`, so `parking.exe` gets the app icon.

### Windows build with the app icon (MinGW-w64)
    windres app.rc -O coff -o app.res
    g++ -std=c++17 -Wall -Wextra -o parking.exe main.cpp app.res
    parking.exe

![Icon](assets/icon.png)

## Patterns
- **Builder**: `ParkingReservationBuilder` (in ParkingReservation.h) sets driver name,
  registration number, location, entry time, expected exit time and vehicle type with
  chained calls; `build()` validates them. `ParkingReservation`'s constructor is private
  (builder is a friend), so the builder is the only way to create one.
- **Factory**: `ParkingSpaceFactory::createParkingSpace(type, id, location)` returns a
  `std::unique_ptr<ParkingSpace>` backed by `RegularParkingSpace`,
  `ElectricVehicleParkingSpace` or `DisabledParkingSpace`. `ParkingSpace` is the common
  interface (pure virtual class).
- **Adapter**: `OldParkingSensorAdapter` (in ParkingSensor.h) implements the application's
  `ParkingSensor::isOccupied()` by forwarding to the legacy `OldParkingSensor::checkOccupied()`.
  Every space receives its sensor through this adapter, so a space is available only when it
  is not reserved and its sensor detects no vehicle.
- **Singleton**: `ParkingManager::getInstance()` returns the single manager (Meyers Singleton:
  private constructor, copy/move deleted). It manages all spaces, registers reservations
  (`registerReservation`), checks availability (`checkAvailability`) and displays parking
  information (`displayParkingInfo`).

## Files
- Types.h: enums + small DateTime
- ParkingSpace.h: interface, AbstractParkingSpace, 3 concrete spaces
- ParkingSpaceFactory.h: factory
- ParkingSensor.h: old sensor, ParkingSensor interface, adapter
- ParkingReservation.h: reservation + builder
- ParkingManager.h: singleton manager (spaces, reservations, availability, info)
- main.cpp: demo
- SmartParkingSystem.sln / .vcxproj / .vcxproj.filters: Visual Studio 2022 solution
- assets/icon.svg, icon.png, icon.ico: app icon; app.rc: Windows resource that embeds it
