#pragma once

#include <cstdint>
#include <string>

// Seed randomizada gerada com Data/Hora
uint32_t generate_seed(void);

// Data/Hora no formato: "YYYY-MM-DD HH:MM:SS".
std::string current_datetime(void);

std::string base_name(const std::string& path);