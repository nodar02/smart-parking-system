#pragma once
#include <memory>
#include <stdexcept>

// Legacy sensor from the old parking system. Its interface cannot be changed.
class OldParkingSensor {
public:
    explicit OldParkingSensor(bool occupied = false) : occupied_(occupied) {}

    bool checkOccupied() { return occupied_; }

    // Demo helper only: simulates a vehicle arriving or leaving.
    void simulateVehicle(bool present) { occupied_ = present; }

private:
    bool occupied_;
};

// Interface the application expects from every sensor.
class ParkingSensor {
public:
    virtual ~ParkingSensor() = default;
    virtual bool isOccupied() = 0;
};

// Adapter Pattern (object adapter): exposes an OldParkingSensor through the
// ParkingSensor interface by forwarding isOccupied() to checkOccupied().
class OldParkingSensorAdapter : public ParkingSensor {
public:
    explicit OldParkingSensorAdapter(std::shared_ptr<OldParkingSensor> oldSensor)
        : oldSensor_(std::move(oldSensor)) {
        if (!oldSensor_) throw std::invalid_argument("OldParkingSensor must not be null");
    }

    bool isOccupied() override { return oldSensor_->checkOccupied(); }

private:
    std::shared_ptr<OldParkingSensor> oldSensor_;
};
