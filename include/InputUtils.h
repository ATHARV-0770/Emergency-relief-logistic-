#ifndef ERLHUB_INPUT_UTILS_H
#define ERLHUB_INPUT_UTILS_H

#include <cstddef>
#include <exception>
#include <string>

/*
 * Safe keyboard input.
 * Every function reads a whole line, checks it, and asks again if it is wrong.
 * If the input stream ends or fails, InputClosedException is thrown so that
 * the program can exit cleanly instead of looping forever.
 */
namespace ReliefOps {
namespace Input {

class InputClosedException : public std::exception {
public:
    const char* what() const noexcept override {
        return "the input stream was closed";
    }
};

std::string readLine(const std::string& prompt);
int readInt(const std::string& prompt, int minimum, int maximum);
double readDouble(const std::string& prompt, double minimum, double maximum);
std::string readLabel(const std::string& prompt, std::size_t maxLength);
bool readYesNo(const std::string& prompt);

}  // namespace Input
}  // namespace ReliefOps

#endif  // ERLHUB_INPUT_UTILS_H
