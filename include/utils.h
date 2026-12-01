#pragma once

#include <cstdint>
#include <string>

// Builds the randomization seed from the current date/time.
// It must be called only once per execution (see main.cpp).
uint32_t generate_seed(void);

// Current local date/time as "YYYY-MM-DD HH:MM:SS".
std::string current_datetime(void);

// Final part of a path ("dir/inst.txt" -> "inst.txt").
std::string base_name(const std::string& path);