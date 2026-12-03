#include "utils/seed.h"

#include <chrono>
#include <ctime>

uint32_t generateSeed(void) {
    auto seed = std::chrono::system_clock::now().time_since_epoch().count();

    return static_cast<uint32_t>(seed);
}

std::string currentDatetime(void) {
    std::time_t now = std::time(nullptr);
    char buffer[32];

    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", std::localtime(&now));
    return std::string(buffer);
}