#pragma once
#include <stdexcept>
#include <string>
#include "Types.h"

class ParkingReservationBuilder;

// Immutable reservation. Can only be created through ParkingReservationBuilder.
class ParkingReservation {
public:
    const std::string& getDriverName() const { return driverName_; }
    const std::string& getVehicleRegistrationNumber() const { return vehicleRegistrationNumber_; }
    const std::string& getParkingLocation() const { return parkingLocation_; }
    const DateTime& getEntryTime() const { return entryTime_; }
    const DateTime& getExpectedExitTime() const { return expectedExitTime_; }
    VehicleType getVehicleType() const { return vehicleType_; }

    // Duration rounded up to whole hours.
    long getBilledHours() const {
        long minutes = static_cast<long>(expectedExitTime_.toTimeT() - entryTime_.toTimeT()) / 60;
        return (minutes + 59) / 60;
    }

    std::string toString() const {
        return "Reservation{driver='" + driverName_ + "', plate='" + vehicleRegistrationNumber_ +
               "', vehicle=" + ::toString(vehicleType_) + ", location='" + parkingLocation_ +
               "', entry=" + entryTime_.str() + ", exit=" + expectedExitTime_.str() + "}";
    }

private:
    friend class ParkingReservationBuilder;  // only the builder may construct
    ParkingReservation() = default;

    std::string driverName_;
    std::string vehicleRegistrationNumber_;
    std::string parkingLocation_;
    DateTime entryTime_;
    DateTime expectedExitTime_;
    VehicleType vehicleType_ = VehicleType::Car;
};

// Builder Pattern: configures a ParkingReservation step by step, then validates it in build().
class ParkingReservationBuilder {
public:
    ParkingReservationBuilder& driverName(const std::string& v)                { r_.driverName_ = v; return *this; }
    ParkingReservationBuilder& vehicleRegistrationNumber(const std::string& v) { r_.vehicleRegistrationNumber_ = v; return *this; }
    ParkingReservationBuilder& parkingLocation(const std::string& v)           { r_.parkingLocation_ = v; return *this; }
    ParkingReservationBuilder& entryTime(const DateTime& v)       { r_.entryTime_ = v; hasEntry_ = true; return *this; }
    ParkingReservationBuilder& expectedExitTime(const DateTime& v) { r_.expectedExitTime_ = v; hasExit_ = true; return *this; }
    ParkingReservationBuilder& vehicleType(VehicleType v)          { r_.vehicleType_ = v; return *this; }

    ParkingReservation build() const {
        requireText(r_.driverName_, "Driver name");
        requireText(r_.vehicleRegistrationNumber_, "Vehicle registration number");
        requireText(r_.parkingLocation_, "Parking location");
        if (!hasEntry_) throw std::invalid_argument("Entry time is required");
        if (!hasExit_)  throw std::invalid_argument("Expected exit time is required");
        if (!r_.expectedExitTime_.isAfter(r_.entryTime_))
            throw std::invalid_argument("Expected exit time must be after entry time");
        return r_;
    }

private:
    static void requireText(const std::string& value, const std::string& field) {
        if (value.find_first_not_of(" \t") == std::string::npos)
            throw std::invalid_argument(field + " is required");
    }

    ParkingReservation r_;
    bool hasEntry_ = false;
    bool hasExit_ = false;
};
