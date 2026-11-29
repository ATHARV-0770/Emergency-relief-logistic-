#include "InputUtils.h"

#include <iostream>

#include "Utils.h"

namespace ReliefOps {
namespace Input {

std::string readLine(const std::string& prompt) {
    std::cout << prompt << std::flush;
    std::string line;
    if (!std::getline(std::cin, line)) {  // end of input or stream failure
        throw InputClosedException();
    }
    // Remove spaces (and a Windows '\r') from both ends.
    const std::string spaces = " \t\r\n";
    const std::size_t first = line.find_first_not_of(spaces);
    if (first == std::string::npos) {
        return "";
    }
    const std::size_t last = line.find_last_not_of(spaces);
    return line.substr(first, last - first + 1);
}

int readInt(const std::string& prompt, int minimum, int maximum) {
    while (true) {
        const std::string text = readLine(prompt + " [" + std::to_string(minimum) + "-" +
                                          std::to_string(maximum) + "]: ");
        int value = 0;
        if (Utils::parseInt(text, value) && value >= minimum && value <= maximum) {
            return value;
        }
        std::cout << "  Invalid input. Please enter a whole number from " << minimum << " to "
                  << maximum << ".\n";
    }
}

double readDouble(const std::string& prompt, double minimum, double maximum) {
    while (true) {
        const std::string text = readLine(prompt + " [" + Utils::formatNumber(minimum) + " to " +
                                          Utils::formatNumber(maximum) + "]: ");
        double value = 0.0;
        if (Utils::parseDouble(text, value) && value >= minimum && value <= maximum) {
            return value;
        }
        std::cout << "  Invalid input. Please enter a number in the shown range.\n";
    }
}

std::string readLabel(const std::string& prompt, std::size_t maxLength) {
    while (true) {
        const std::string text = readLine(prompt + ": ");
        if (Utils::isValidLabel(text, maxLength)) {
            return text;
        }
        std::cout << "  Please enter 1 to " << maxLength << " characters without '|'.\n";
    }
}

bool readYesNo(const std::string& prompt) {
    while (true) {
        const std::string text = readLine(prompt + " (y/n): ");
        if (text == "y" || text == "Y") {
            return true;
        }
        if (text == "n" || text == "N") {
            return false;
        }
        std::cout << "  Please type y or n.\n";
    }
}

}  // namespace Input
}  // namespace ReliefOps
