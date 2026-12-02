#pragma once
#include <ctime>
#include <cstdio>
#include <string>

enum class VehicleType { Car, Motorcycle, ElectricCar, Van };
enum class ParkingSpaceType { Regular, Electric, Disabled };

inline std::string toString(VehicleType t) {
    switch (t) {
        case VehicleType::Car:         return "CAR";
        case VehicleType::Motorcycle:  return "MOTORCYCLE";
        case VehicleType::ElectricCar: return "ELECTRIC_CAR";
        case VehicleType::Van:         return "VAN";
    }
    return "UNKNOWN";
}

inline std::string toString(ParkingSpaceType t) {
    switch (t) {
        case ParkingSpaceType::Regular:  return "REGULAR";
        case ParkingSpaceType::Electric: return "ELECTRIC";
        case ParkingSpaceType::Disabled: return "DISABLED";
    }
    return "UNKNOWN";
}

// Simple date-time value used for entry/exit times.
struct DateTime {
    int year = 0, month = 0, day = 0, hour = 0, minute = 0;

    std::time_t toTimeT() const {
        std::tm tm{};
        tm.tm_year = year - 1900;
        tm.tm_mon  = month - 1;
        tm.tm_mday = day;
        tm.tm_hour = hour;
        tm.tm_min  = minute;
        tm.tm_isdst = -1;
        return std::mktime(&tm);
    }

    DateTime plusMinutes(int minutes) const {
        std::time_t t = toTimeT() + minutes * 60;
        std::tm tm = *std::localtime(&t);
        return {tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday, tm.tm_hour, tm.tm_min};
    }

    bool isAfter(const DateTime& other) const { return toTimeT() > other.toTimeT(); }

    std::string str() const {
        char buf[20];
        std::snprintf(buf, sizeof(buf), "%04d-%02d-%02d %02d:%02d", year, month, day, hour, minute);
        return buf;
    }
};
