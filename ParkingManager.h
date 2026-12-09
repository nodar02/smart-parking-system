#pragma once
#include <iomanip>
#include <iostream>
#include <map>
#include <memory>
#include <stdexcept>
#include <vector>
#include "ParkingSpace.h"
#include "ParkingReservation.h"

// Singleton Pattern: one ParkingManager for the whole application.
// Manages all parking spaces, registers reservations, checks availability
// and displays parking information.
class ParkingManager {
public:
    // Meyers Singleton: created on first use, initialisation is thread-safe since C++11.
    static ParkingManager& getInstance() {
        static ParkingManager instance;
        return instance;
    }

    ParkingManager(const ParkingManager&) = delete;
    ParkingManager& operator=(const ParkingManager&) = delete;
    ParkingManager(ParkingManager&&) = delete;
    ParkingManager& operator=(ParkingManager&&) = delete;

    // ---- Manage parking spaces ----
    void addSpace(std::unique_ptr<ParkingSpace> space) {
        if (!space) throw std::invalid_argument("Parking space must not be null");
        if (findSpace(space->getId())) throw std::invalid_argument("Duplicate space id " + space->getId());
        spaces_.push_back(std::move(space));
    }

    ParkingSpace* findSpace(const std::string& id) const {
        for (const auto& s : spaces_) if (s->getId() == id) return s.get();
        return nullptr;
    }

    const std::vector<std::unique_ptr<ParkingSpace>>& getAllSpaces() const { return spaces_; }

    // ---- Check availability ----
    bool checkAvailability(const std::string& spaceId) const {
        const ParkingSpace* s = findSpace(spaceId);
        return s && s->isAvailable();
    }

    std::vector<ParkingSpace*> findAvailableSpaces(const std::string& location, VehicleType t) const {
        std::vector<ParkingSpace*> result;
        for (const auto& s : spaces_)
            if (s->isAvailable() && s->getLocation() == location && s->canAccommodate(t))
                result.push_back(s.get());
        return result;
    }

    // ---- Register reservations ----
    // EVs get a charging space first; other vehicles get a regular space first.
    // Disabled spaces are used only when requested. Returns nullptr if none fits.
    ParkingSpace* registerReservation(const ParkingReservation& r, bool needsDisabledSpace = false) {
        if (reservations_.count(r.getVehicleRegistrationNumber()))
            throw std::invalid_argument("Vehicle " + r.getVehicleRegistrationNumber() + " already has a reservation");

        auto candidates = findAvailableSpaces(r.getParkingLocation(), r.getVehicleType());
        ParkingSpaceType preferred = needsDisabledSpace ? ParkingSpaceType::Disabled
            : r.getVehicleType() == VehicleType::ElectricCar ? ParkingSpaceType::Electric
            : ParkingSpaceType::Regular;

        ParkingSpace* chosen = pick(candidates, preferred);
        // Fallback: an EV may use a regular space if all chargers are taken.
        if (!chosen && !needsDisabledSpace) chosen = pick(candidates, ParkingSpaceType::Regular);
        if (!chosen) return nullptr;

        chosen->occupy();
        reservations_.emplace(r.getVehicleRegistrationNumber(), Entry{r, chosen});
        return chosen;
    }

    double calculateCost(const ParkingReservation& r) const {
        auto it = reservations_.find(r.getVehicleRegistrationNumber());
        if (it == reservations_.end()) throw std::invalid_argument("Unknown reservation");
        return r.getBilledHours() * it->second.space->getHourlyRate();
    }

    void checkout(const ParkingReservation& r) {
        auto it = reservations_.find(r.getVehicleRegistrationNumber());
        if (it != reservations_.end()) {
            it->second.space->release();
            reservations_.erase(it);
        }
    }

    // ---- Display parking information ----
    void displayParkingInfo(std::ostream& os = std::cout) const {
        std::size_t available = 0;
        os << "  Spaces:\n";
        for (const auto& s : spaces_) {
            if (s->isAvailable()) ++available;
            os << "    " << s->describe() << "\n";
        }
        os << "  Available: " << available << " / " << spaces_.size()
           << ", active reservations: " << reservations_.size() << "\n";
        for (const auto& kv : reservations_)
            os << "    " << kv.second.space->getId() << " <- " << kv.second.reservation.toString() << "\n";
    }

private:
    ParkingManager() = default;

    struct Entry {
        ParkingReservation reservation;
        ParkingSpace* space;
    };

    static ParkingSpace* pick(const std::vector<ParkingSpace*>& list, ParkingSpaceType type) {
        for (auto* s : list) if (s->getType() == type) return s;
        return nullptr;
    }

    std::vector<std::unique_ptr<ParkingSpace>> spaces_;
    std::map<std::string, Entry> reservations_;  // plate -> reservation + space
};
