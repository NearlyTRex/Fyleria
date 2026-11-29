// SPDX-License-Identifier: BSD-2-Clause

#include "Utility/Converters.h"

#include <gtest/gtest.h>

#include <cstdint>

namespace fyleria::test {
namespace {

TEST(Converters, GameTimeIsDaysThenTwoDigitHoursMinutesAndSeconds) {
    EXPECT_EQ(Gecko::ConvertGameTimeToString(0), "0:00:00:00");
    EXPECT_EQ(Gecko::ConvertGameTimeToString(3661), "0:01:01:01");
}

TEST(Converters, AGameDayIsTwelveHours) {
    constexpr std::uint64_t kTwelveHours = std::uint64_t{12} * 60 * 60;

    EXPECT_EQ(Gecko::ConvertGameTimeToString(kTwelveHours - 1), "0:11:59:59");
    EXPECT_EQ(Gecko::ConvertGameTimeToString(kTwelveHours), "1:00:00:00");
    EXPECT_EQ(Gecko::ConvertGameTimeToString((3 * kTwelveHours) + 5), "3:00:00:05");
}

TEST(Converters, SimpleCaseCapitalisesEachWordAndLowersTheRest) {
    EXPECT_EQ(Gecko::ConvertToSimpleCaseString("aRAGORN son of ARATHORN"),
              "Aragorn Son Of Arathorn");
}

TEST(Converters, SimpleCaseStartsAWordAtItsFirstLetterAfterWhitespace) {
    EXPECT_EQ(Gecko::ConvertToSimpleCaseString("o'NEIL mc-DUFF  2ND"), "O'neil Mc-duff  2Nd");
    EXPECT_EQ(Gecko::ConvertToSimpleCaseString(""), "");
}

TEST(Converters, SimpleCasePassesBytesOutsideAsciiThroughAsNonLetters) {
    EXPECT_EQ(Gecko::ConvertToSimpleCaseString("\xc3\xa9LAN"), "\xc3\xa9Lan");
}

TEST(Converters, UrlEncodingKeepsLettersDigitsAndTheKeptCharacters) {
    EXPECT_EQ(Gecko::ConvertToUrlEncodedString("/home/A b/Data-1.json", "/-."),
              "/home/A%20b/Data-1.json");
}

TEST(Converters, UrlEncodingWritesOtherBytesAsLowerCaseHex) {
    EXPECT_EQ(Gecko::ConvertToUrlEncodedString("a:b\xc3\xa9", ""), "a%3ab%c3%a9");
    EXPECT_EQ(Gecko::ConvertToUrlEncodedString("", "/"), "");
}

} // namespace
} // namespace fyleria::test
