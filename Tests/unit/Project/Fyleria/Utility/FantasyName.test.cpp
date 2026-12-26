// SPDX-License-Identifier: BSD-2-Clause

#include "Utility/FantasyName.h"

#include "Utility/Random.h"

#include <gtest/gtest.h>

#include <string>

namespace fyleria::test {
namespace {

TEST(FantasyName, ALiteralPatternGeneratesItselfInSimpleCase) {
    EXPECT_EQ(Gecko::GenerateRandomFantasyName("(dark ELF)"), "Dark Elf");
}

TEST(FantasyName, TheCapitalizationTokenLeadsAPatternForAName) {
    EXPECT_EQ(Gecko::GenerateRandomFantasyName(std::string(Gecko::kCapitalizationToken) + "(lin)"),
              "Lin");
}

TEST(FantasyName, ARandomPatternGeneratesAName) {
    Gecko::SeedRandom(3);
    const std::string pattern = Gecko::GetRandomNamePattern();

    EXPECT_FALSE(pattern.empty());
    EXPECT_FALSE(Gecko::GenerateRandomFantasyName(pattern).empty());
}

TEST(FantasyName, TheSameSeedPicksTheSamePattern) {
    Gecko::SeedRandom(3);
    const std::string first = Gecko::GetRandomNamePattern();
    Gecko::SeedRandom(3);

    EXPECT_EQ(Gecko::GetRandomNamePattern(), first);
}

} // namespace
} // namespace fyleria::test
