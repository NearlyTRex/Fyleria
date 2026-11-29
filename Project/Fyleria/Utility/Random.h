// SPDX-License-Identifier: BSD-2-Clause

#pragma once

#include <cstdint>
#include <random>

namespace Gecko {

// The generator this thread's random draws come from, seeded from std::random_device on first use
// deferred: passing a generator to what draws from it, with the managers taking their collaborators
std::mt19937 &GetRandomGenerator();

// Seeds this thread's generator and the fantasy name generator, which every thread shares, so the
// same seed draws the same values and names
void SeedRandom(std::uint32_t seed);

} // namespace Gecko
