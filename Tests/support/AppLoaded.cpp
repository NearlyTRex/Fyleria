// SPDX-License-Identifier: BSD-2-Clause

#include "support/AppLoaded.h"

#include "Utility/Random.h"

#include <cstdint>

namespace fyleria::test {
namespace {

constexpr std::uint32_t kTestSeed = 1;

} // namespace

void AppLoaded::SetUp() {
    Gecko::SeedRandom(kTestSeed);
    application_.InitializeForTesting();
}

void AppLoaded::TearDown() {
    application_.Finalize();
}

} // namespace fyleria::test
