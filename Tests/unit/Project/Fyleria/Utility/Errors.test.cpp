// SPDX-License-Identifier: BSD-2-Clause

#include "Utility/Errors.h"

#include <gtest/gtest.h>

#include <source_location>
#include <stdexcept>
#include <string>

namespace fyleria::test {
namespace {

TEST(Errors, AnErrorIsAStandardRuntimeErrorWithItsMessage) {
    const Gecko::GeneralError error("No such party 'Ally'");
    const std::runtime_error &standard = error;

    EXPECT_STREQ(standard.what(), "No such party 'Ally'");
}

TEST(Errors, AnErrorRecordsWhereItWasRaised) {
    const auto here = std::source_location::current();
    const Gecko::GeneralError error("raised");

    EXPECT_STREQ(error.Where().file_name(), here.file_name());
    EXPECT_EQ(error.Where().line(), here.line() + 1);
}

[[noreturn]] void Raise() {
    throw Gecko::GeneralError("raised");
}

TEST(Errors, AnErrorCanBeCaughtAsAStandardException) {
    EXPECT_THROW(Raise(), std::exception);
}

} // namespace
} // namespace fyleria::test
