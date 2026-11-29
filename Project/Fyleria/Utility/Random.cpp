// SPDX-License-Identifier: BSD-2-Clause

#include "Utility/Random.h"

#include <cstdint>
#include <namegen.h>
#include <random>

namespace Gecko {

std::mt19937 &GetRandomGenerator() {
    thread_local std::mt19937 generator{std::random_device{}()};
    return generator;
}

void SeedRandom(std::uint32_t seed) {
    GetRandomGenerator().seed(seed);
    NameGen::seed(seed);
}

} // namespace Gecko
