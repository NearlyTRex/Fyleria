// SPDX-License-Identifier: BSD-2-Clause

#include "Utility/Time.h"

#include <gtest/gtest.h>

#include <ctime>

namespace fyleria::test {
namespace {

// 2023-11-14 22:13:20 UTC: November of 2023 in every time zone
constexpr std::time_t kMidNovember2023 = 1700000000;

TEST(Time, FormatsALocalTimeWithStrftimeFields) {
    EXPECT_EQ(Gecko::GetFormattedTimestamp(kMidNovember2023, "%Y-%m"), "2023-11");
}

TEST(Time, PassesTextOutsideTheFieldsThrough) {
    EXPECT_EQ(Gecko::GetFormattedTimestamp(kMidNovember2023, "Log_%Y.txt"), "Log_2023.txt");
    EXPECT_EQ(Gecko::GetFormattedTimestamp(kMidNovember2023, ""), "");
}

} // namespace
} // namespace fyleria::test
