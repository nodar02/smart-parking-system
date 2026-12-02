#pragma once
#include <memory>
#include <stdexcept>
#include "ParkingSpace.h"

// Factory Pattern: hides which concrete class is created for each space type.
class ParkingSpaceFactory {
public:
    static std::unique_ptr<ParkingSpace> createParkingSpace(ParkingSpaceType type,
                                                            const std::string& id,
                                                            const std::string& location) {
        switch (type) {
            case ParkingSpaceType::Regular:
                return std::make_unique<RegularParkingSpace>(id, location);
            case ParkingSpaceType::Electric:
                return std::make_unique<ElectricVehicleParkingSpace>(id, location, kDefaultChargerKw);
            case ParkingSpaceType::Disabled:
                return std::make_unique<DisabledParkingSpace>(id, location);
        }
        throw std::invalid_argument("Unknown parking space type");
    }

private:
    static constexpr int kDefaultChargerKw = 22;
};
