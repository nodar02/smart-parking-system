#pragma once
#include <stdexcept>
#include <string>
#include <sstream>
#include <iomanip>
#include "Types.h"

// Common interface implemented by every parking space.
class ParkingSpace {
public:
    virtual ~ParkingSpace() = default;

    virtual std::string getId() const = 0;
    virtual std::string getLocation() const = 0;
    virtual ParkingSpaceType getType() const = 0;
    virtual double getHourlyRate() const = 0;

    virtual bool isAvailable() const = 0;
    virtual void occupy() = 0;
    virtual void release() = 0;

    // Whether a vehicle of this type is allowed to park here.
    virtual bool canAccommodate(VehicleType vehicleType) const = 0;

    virtual std::string describe() const = 0;
};

// Shared state and behaviour for all concrete parking spaces.
class AbstractParkingSpace : public ParkingSpace {
public:
    AbstractParkingSpace(std::string id, std::string location)
        : id_(std::move(id)), location_(std::move(location)) {}

    std::string getId() const override { return id_; }
    std::string getLocation() const override { return location_; }
    bool isAvailable() const override { return available_; }

    void occupy() override {
        if (!available_) throw std::logic_error("Space " + id_ + " is already occupied");
        available_ = false;
    }

    void release() override { available_ = true; }

    std::string describe() const override {
        std::ostringstream os;
        os << id_ << " [" << toString(getType()) << "] at " << location_ << ", "
           << std::fixed << std::setprecision(2) << getHourlyRate() << " AMD/h, "
           << (available_ ? "available" : "occupied");
        return os.str();
    }

private:
    std::string id_;
    std::string location_;
    bool available_ = true;
};

class RegularParkingSpace : public AbstractParkingSpace {
public:
    using AbstractParkingSpace::AbstractParkingSpace;
    ParkingSpaceType getType() const override { return ParkingSpaceType::Regular; }
    double getHourlyRate() const override { return 500; }
    // Any vehicle may use a regular space.
    bool canAccommodate(VehicleType) const override { return true; }
};

class ElectricVehicleParkingSpace : public AbstractParkingSpace {
public:
    ElectricVehicleParkingSpace(std::string id, std::string location, int chargerPowerKw)
        : AbstractParkingSpace(std::move(id), std::move(location)), chargerPowerKw_(chargerPowerKw) {}

    int getChargerPowerKw() const { return chargerPowerKw_; }
    ParkingSpaceType getType() const override { return ParkingSpaceType::Electric; }
    double getHourlyRate() const override { return 800; }
    // Reserved for electric vehicles only.
    bool canAccommodate(VehicleType t) const override { return t == VehicleType::ElectricCar; }

    std::string describe() const override {
        return AbstractParkingSpace::describe() + ", charger " + std::to_string(chargerPowerKw_) + " kW";
    }

private:
    int chargerPowerKw_;
};

class DisabledParkingSpace : public AbstractParkingSpace {
public:
    using AbstractParkingSpace::AbstractParkingSpace;
    ParkingSpaceType getType() const override { return ParkingSpaceType::Disabled; }
    double getHourlyRate() const override { return 0; }  // free for permit holders
    // Wide space for cars and vans; motorcycles use regular spaces.
    bool canAccommodate(VehicleType t) const override { return t != VehicleType::Motorcycle; }
};
