// SPDX-License-Identifier: BSD-2-Clause

#include "Utility/Random.h"

#include "Utility/FantasyName.h"

#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <random>
#include <set>
#include <string>
#include <vector>

namespace fyleria::test {
namespace {

// Enough draws that each outcome of a small range turns up
constexpr int kDraws = 200;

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

TEST(Random, AChanceOfOneAlwaysSucceedsAndBelowZeroNever) {
    Gecko::SeedRandom(7);
    for (int draw = 0; draw < kDraws; ++draw) {
        EXPECT_TRUE(Gecko::DoesChanceSucceed(1.0F));
        EXPECT_FALSE(Gecko::DoesChanceSucceed(-0.5F));
    }
}

TEST(Random, AnEvenChanceSucceedsSometimesAndFailsSometimes) {
    Gecko::SeedRandom(7);
    std::set<bool> outcomes;
    for (int draw = 0; draw < kDraws; ++draw) {
        outcomes.insert(Gecko::DoesChanceSucceed(0.5F));
    }

    EXPECT_EQ(outcomes, (std::set<bool>{false, true}));
}

TEST(Random, AnIntegerDrawReachesBothBoundsAndNothingPast) {
    Gecko::SeedRandom(7);
    std::set<int> values;
    for (int draw = 0; draw < kDraws; ++draw) {
        values.insert(Gecko::GetRandomIntValue(2, 4));
    }

    EXPECT_EQ(values, (std::set<int>{2, 3, 4}));
}

TEST(Random, AnIntegerDrawGivesTheLowerBoundWhenTheBoundsMeetOrCross) {
    EXPECT_EQ(Gecko::GetRandomIntValue(3, 3), 3);
    EXPECT_EQ(Gecko::GetRandomIntValue(5, 1), 5);
}

TEST(Random, AVectorDrawReachesEveryValue) {
    Gecko::SeedRandom(7);
    const std::vector<std::string> values{"a", "b", "c"};
    std::set<std::string> drawn;
    for (int draw = 0; draw < kDraws; ++draw) {
        drawn.insert(Gecko::GetRandomVectorValue(values));
    }

    EXPECT_EQ(drawn, (std::set<std::string>{"a", "b", "c"}));
}

TEST(Random, AVectorDrawFromNothingIsAValueInitialisedOne) {
    EXPECT_EQ(Gecko::GetRandomVectorValue(std::vector<int>{}), 0);
    EXPECT_EQ(Gecko::GetRandomVectorValue(std::vector<std::string>{}), "");
}

// Stands in for a generated enum, whose first name is None
template <std::size_t Count>
struct Names {
    static std::vector<const char *> _names() { // NOLINT(readability-identifier-naming)
        const std::vector<const char *> all{"None", "First", "Second"};
        return {all.begin(), all.begin() + Count};
    }
};

TEST(Random, AnEnumDrawReachesEveryNameButNone) {
    Gecko::SeedRandom(7);
    std::set<std::string> drawn;
    for (int draw = 0; draw < kDraws; ++draw) {
        drawn.insert(Gecko::GetRandomEnumValue<Names<3>>());
    }

    EXPECT_EQ(drawn, (std::set<std::string>{"First", "Second"}));
}

TEST(Random, AnEnumDrawIsNoneWhenTheEnumHasNoOtherName) {
    EXPECT_EQ(Gecko::GetRandomEnumValue<Names<1>>(), "None");
    EXPECT_EQ(Gecko::GetRandomEnumValue<Names<0>>(), "None");
}

TEST(Random, AShuffleKeepsTheValuesAndTheSameSeedGivesTheSameOrder) {
    const std::vector<int> values{1, 2, 3, 4, 5, 6, 7, 8};
    Gecko::SeedRandom(7);
    auto first = values;
    Gecko::ShuffleVector(first);
    Gecko::SeedRandom(7);
    auto second = values;
    Gecko::ShuffleVector(second);

    EXPECT_EQ(first, second);
    EXPECT_TRUE(std::ranges::is_permutation(first, values));
}

} // namespace
} // namespace fyleria::test
