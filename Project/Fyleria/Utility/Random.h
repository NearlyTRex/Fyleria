// SPDX-License-Identifier: BSD-2-Clause

#pragma once

#include <algorithm>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <random>
#include <string>
#include <vector>

namespace Gecko {

// The generator this thread's random draws come from, seeded from std::random_device on first use
// legacy: passing a generator to what draws from it, with the managers taking their collaborators
std::mt19937 &GetRandomGenerator();

// Seeds this thread's generator and the fantasy name generator, which every thread shares, so the
// same seed draws the same values and names
void SeedRandom(std::uint32_t seed);

// Whether a draw from [0, 1) falls at or below chance
template <std::floating_point T>
[[nodiscard]] bool DoesChanceSucceed(T chance) {
    constexpr std::size_t kBits = 10;
    return std::generate_canonical<T, kBits>(GetRandomGenerator()) <= chance;
}

// A value from lower to upper, both included; lower when the bounds are equal or cross
template <std::integral T>
[[nodiscard]] T GetRandomIntValue(T lower, T upper) {
    if (lower >= upper) {
        return lower;
    }
    std::uniform_int_distribution<T> distribution(lower, upper);
    return distribution(GetRandomGenerator());
}

// One of the values, or a value-initialised T when there are none
template <typename T>
[[nodiscard]] T GetRandomVectorValue(const std::vector<T> &values) {
    if (values.empty()) {
        return T{};
    }
    return values[GetRandomIntValue<std::size_t>(0, values.size() - 1)];
}

// One of an enum's names other than its first, which is None; None when it has no other
template <typename T>
[[nodiscard]] std::string GetRandomEnumValue() {
    const auto names = T::_names();
    if (names.size() < 2) {
        return "None";
    }
    return names[GetRandomIntValue<std::size_t>(1, names.size() - 1)];
}

template <typename T>
void ShuffleVector(std::vector<T> &values) {
    std::ranges::shuffle(values, GetRandomGenerator());
}

} // namespace Gecko
