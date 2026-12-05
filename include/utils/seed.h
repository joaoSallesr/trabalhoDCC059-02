#pragma once

#include <cstdint>
#include <string>

// Seed randomizada gerada com Data/Hora
uint32_t generateSeed(void);

// Data/Hora no formato: "YYYY-MM-DD HH:MM:SS".
std::string currentDatetime(void);