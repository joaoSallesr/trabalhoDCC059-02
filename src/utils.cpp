#include "utils.h"

#include <chrono>
#include <ctime>

uint32_t generate_seed(void) {
    auto now = std::chrono::system_clock::now().time_since_epoch();
    auto nanoseconds = std::chrono::duration_cast<std::chrono::nanoseconds>(now).count();

    return static_cast<uint32_t>(nanoseconds);
}

std::string current_datetime(void) {
    std::time_t now = std::time(nullptr);
    char buffer[32];

    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", std::localtime(&now));
    return std::string(buffer);
}