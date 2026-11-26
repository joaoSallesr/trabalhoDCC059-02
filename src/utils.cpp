#include "header.h"

#include <random>

void generate_seed(void) {
    std::random_device rd;

    uint32_t seed = rd();
    printf("Seed: %u", seed);
}