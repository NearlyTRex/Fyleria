// SPDX-License-Identifier: BSD-2-Clause

#pragma once

#include "Application/Application.h"

#include <gtest/gtest.h>

namespace fyleria::test {

// The application initialised as the engine's own tests run it: logging, config, saves and
// the item and skill trees from Data, and no window, with its random draws seeded so every run
// generates the same characters and reaches the same code.
// deferred: building each manager under test from its constructor, with the managers taking their
//   collaborators instead of reaching them through Gecko::GetManagers()
class AppLoaded : public ::testing::Test {
protected:
    void SetUp() override;
    void TearDown() override;

private:
    Gecko::Application application_;
};

} // namespace fyleria::test
