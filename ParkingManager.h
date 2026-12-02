#pragma once
#include <map>
#include <memory>
#include <stdexcept>
#include <vector>
#include "ParkingSpace.h"
#include "ParkingReservation.h"

// Ties the two patterns together: finds a suitable space and reserves it.
class ParkingManager {
public:
    void addSpace(std::unique_ptr<ParkingSpace> space) { spaces_.push_back(std::move(space)); }

    std::vector<ParkingSpace*> findAvailableSpaces(const std::string& location, VehicleType t) const {
        std::vector<ParkingSpace*> result;
        for (const auto& s : spaces_)
            if (s->isAvailable() && s->getLocation() == location && s->canAccommodate(t))
                result.push_back(s.get());
        return result;
    }

    // EVs get a charging space first; other vehicles get a regular space first.
    // Disabled spaces are used only when requested. Returns nullptr if none fits.
    ParkingSpace* reserve(const ParkingReservation& r, bool needsDisabledSpace) {
        auto candidates = findAvailableSpaces(r.getParkingLocation(), r.getVehicleType());
        ParkingSpaceType preferred = needsDisabledSpace ? ParkingSpaceType::Disabled
            : r.getVehicleType() == VehicleType::ElectricCar ? ParkingSpaceType::Electric
            : ParkingSpaceType::Regular;

        ParkingSpace* chosen = pick(candidates, preferred);
        // Fallback: an EV may use a regular space if all chargers are taken.
        if (!chosen && !needsDisabledSpace) chosen = pick(candidates, ParkingSpaceType::Regular);
        if (!chosen) return nullptr;

        chosen->occupy();
        reservations_[r.getVehicleRegistrationNumber()] = chosen;
        return chosen;
    }

    double calculateCost(const ParkingReservation& r) const {
        auto it = reservations_.find(r.getVehicleRegistrationNumber());
        if (it == reservations_.end()) throw std::invalid_argument("Unknown reservation");
        return r.getBilledHours() * it->second->getHourlyRate();
    }

    void checkout(const ParkingReservation& r) {
        auto it = reservations_.find(r.getVehicleRegistrationNumber());
        if (it != reservations_.end()) {
            it->second->release();
            reservations_.erase(it);
        }
    }

    const std::vector<std::unique_ptr<ParkingSpace>>& getAllSpaces() const { return spaces_; }

private:
    static ParkingSpace* pick(const std::vector<ParkingSpace*>& list, ParkingSpaceType type) {
        for (auto* s : list) if (s->getType() == type) return s;
        return nullptr;
    }

    std::vector<std::unique_ptr<ParkingSpace>> spaces_;
    std::map<std::string, ParkingSpace*> reservations_;  // plate -> space
};
