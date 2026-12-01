#include "utils.h"

#include <chrono>
#include <ctime>

uint32_t generate_seed(void) {
    // Nanoseconds since the epoch: two executions never get the same seed in practice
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

std::string base_name(const std::string& path) {
    size_t pos = path.find_last_of("/\\");
    return pos == std::string::npos ? path : path.substr(pos + 1);
}