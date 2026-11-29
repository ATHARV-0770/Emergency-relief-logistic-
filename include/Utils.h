#ifndef ERLHUB_UTILS_H
#define ERLHUB_UTILS_H

#include <cmath>
#include <cstddef>
#include <cstring>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

/*
 * Small helper functions used everywhere.
 * They are "inline" because they are tiny and defined in a header.
 */
namespace ReliefOps {
namespace Utils {

const double PI = 3.14159265358979323846;
const double EARTH_RADIUS_KM = 6371.0;

// [UNIT I: Inline Function]
inline double degreesToRadians(double degrees) {
    return degrees * PI / 180.0;
}

// [UNIT I: Inline Function] Distance between two GPS points (haversine formula).
inline double calcDistanceKm(double lat1, double lon1, double lat2, double lon2) {
    const double dLat = degreesToRadians(lat2 - lat1);
    const double dLon = degreesToRadians(lon2 - lon1);
    double a = std::sin(dLat / 2.0) * std::sin(dLat / 2.0) +
               std::cos(degreesToRadians(lat1)) * std::cos(degreesToRadians(lat2)) *
                   std::sin(dLon / 2.0) * std::sin(dLon / 2.0);
    if (a > 1.0) {
        a = 1.0;  // protects asin() from tiny rounding errors
    }
    return 2.0 * EARTH_RADIUS_KM * std::asin(std::sqrt(a));
}

// [UNIT I: Inline Function] Fuel needed for a trip. A difficult road uses more fuel.
inline double calcFuelNeeded(double distanceKm, double fuelPerKm, double difficultyFactor = 1.0) {
    return distanceKm * fuelPerKm * difficultyFactor;
}

// [UNIT I: Inline Function] How full a vehicle is, in percent.
inline double calcPayloadPercent(double payloadKg, double maxPayloadKg) {
    if (maxPayloadKg <= 0.0) {
        return 0.0;
    }
    return payloadKg * 100.0 / maxPayloadKg;
}

// [UNIT I: Inline Function]
inline double kgToTonnes(double kg) {
    return kg / 1000.0;
}

// Converts a number to text with a fixed number of decimal places.
inline std::string formatNumber(double value, int decimals = 1) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(decimals) << value;
    return out.str();
}

// Shortens long text so that it fits inside a table column.
inline std::string fitText(const std::string& text, std::size_t width) {
    if (width < 2 || text.size() < width) {
        return text;
    }
    return text.substr(0, width - 2) + "~";
}

// Safely copies a std::string into a fixed-size char array (always ends with '\0').
inline void copyText(char* destination, std::size_t size, const std::string& source) {
    if (size == 0) {
        return;
    }
    const std::size_t count = source.size() < size - 1 ? source.size() : size - 1;
    std::memcpy(destination, source.c_str(), count);
    destination[count] = '\0';
}

// A valid label is not blank, not too long, and has no '|' or control characters.
inline bool isValidLabel(const std::string& text, std::size_t maxLength) {
    if (text.empty() || text.size() > maxLength) {
        return false;
    }
    bool hasVisibleCharacter = false;
    for (std::size_t i = 0; i < text.size(); ++i) {
        const unsigned char c = static_cast<unsigned char>(text[i]);
        if (c == '|' || c < 32 || c == 127) {
            return false;
        }
        if (c != ' ') {
            hasVisibleCharacter = true;
        }
    }
    return hasVisibleCharacter;
}

// Reads a whole string as an int. "12abc" is rejected. Result is passed by reference.
inline bool parseInt(const std::string& text, int& result) {
    std::istringstream in(text);
    int value = 0;
    if (!(in >> value)) {
        return false;
    }
    char extra = '\0';
    if (in >> extra) {
        return false;
    }
    result = value;
    return true;
}

// Reads a whole string as a double. Result is passed by reference.
inline bool parseDouble(const std::string& text, double& result) {
    std::istringstream in(text);
    double value = 0.0;
    if (!(in >> value)) {
        return false;
    }
    char extra = '\0';
    if (in >> extra) {
        return false;
    }
    if (!std::isfinite(value)) {
        return false;
    }
    result = value;
    return true;
}

// Splits "a|b|c" into {"a", "b", "c"}.
inline std::vector<std::string> splitFields(const std::string& line, char separator) {
    std::vector<std::string> fields;
    std::string current;
    for (std::size_t i = 0; i < line.size(); ++i) {
        if (line[i] == separator) {
            fields.push_back(current);
            current.clear();
        } else {
            current += line[i];
        }
    }
    fields.push_back(current);
    return fields;
}

}  // namespace Utils
}  // namespace ReliefOps

#endif  // ERLHUB_UTILS_H
