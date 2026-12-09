#pragma once
#include <memory>
#include <stdexcept>
#include <string>
#include <sstream>
#include <iomanip>
#include "Types.h"
#include "ParkingSensor.h"

// Common interface implemented by every parking space.
class ParkingSpace {
public:
    virtual ~ParkingSpace() = default;

    virtual std::string getId() const = 0;
    virtual std::string getLocation() const = 0;
    virtual ParkingSpaceType getType() const = 0;
    virtual double getHourlyRate() const = 0;

    // Available = not reserved and the sensor (if any) detects no vehicle.
    virtual bool isAvailable() const = 0;
    virtual void occupy() = 0;
    virtual void release() = 0;

    // The space only knows the ParkingSensor interface (see Adapter in ParkingSensor.h).
    virtual void attachSensor(std::shared_ptr<ParkingSensor> sensor) = 0;
    virtual bool isSensorOccupied() const = 0;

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
    bool isAvailable() const override { return !reserved_ && !isSensorOccupied(); }

    void occupy() override {
        if (!isAvailable()) throw std::logic_error("Space " + id_ + " is already occupied");
        reserved_ = true;
    }

    void release() override { reserved_ = false; }

    void attachSensor(std::shared_ptr<ParkingSensor> sensor) override { sensor_ = std::move(sensor); }
    bool isSensorOccupied() const override { return sensor_ && sensor_->isOccupied(); }

    std::string describe() const override {
        std::ostringstream os;
        os << id_ << " [" << toString(getType()) << "] at " << location_ << ", "
           << std::fixed << std::setprecision(2) << getHourlyRate() << " AMD/h, "
           << (reserved_ ? "reserved" : isSensorOccupied() ? "occupied (sensor)" : "available");
        return os.str();
    }

private:
    std::string id_;
    std::string location_;
    bool reserved_ = false;
    std::shared_ptr<ParkingSensor> sensor_;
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
