// SPDX-License-Identifier: BSD-2-Clause

#include "Utility/Random.h"

#include "Utility/FantasyName.h"

#include <gtest/gtest.h>

#include <array>
#include <random>

namespace fyleria::test {
namespace {

std::array<std::mt19937::result_type, 4> Draws() {
    auto &generator = Gecko::GetRandomGenerator();
    return {generator(), generator(), generator(), generator()};
}

TEST(Random, TheSameSeedDrawsTheSameValues) {
    Gecko::SeedRandom(7);
    const auto first = Draws();
    Gecko::SeedRandom(7);

    EXPECT_EQ(Draws(), first);
}

TEST(Random, AnotherSeedDrawsOtherValues) {
    Gecko::SeedRandom(7);
    const auto first = Draws();
    Gecko::SeedRandom(8);

    EXPECT_NE(Draws(), first);
}

TEST(Random, TheSameSeedGeneratesTheSameNames) {
    Gecko::SeedRandom(7);
    const auto first = Gecko::GenerateRandomFantasyName(Gecko::GetRandomNamePattern());
    Gecko::SeedRandom(7);

    EXPECT_EQ(Gecko::GenerateRandomFantasyName(Gecko::GetRandomNamePattern()), first);
}

} // namespace
} // namespace fyleria::test
