// SPDX-License-Identifier: BSD-2-Clause

#include "Utility/Converters.h"

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <format>
#include <iterator>
#include <string>
#include <string_view>

namespace Gecko {
namespace {

constexpr std::uint64_t kSecondsPerMinute = 60;
constexpr std::uint64_t kMinutesPerHour = 60;
constexpr std::uint64_t kHoursPerGameDay = 12;

} // namespace

std::string ConvertGameTimeToString(std::uint64_t seconds) {
    constexpr std::uint64_t kSecondsPerHour = kSecondsPerMinute * kMinutesPerHour;
    constexpr std::uint64_t kSecondsPerGameDay = kSecondsPerHour * kHoursPerGameDay;
    return std::format("{}:{:02}:{:02}:{:02}", seconds / kSecondsPerGameDay,
                       seconds % kSecondsPerGameDay / kSecondsPerHour,
                       seconds % kSecondsPerHour / kSecondsPerMinute, seconds % kSecondsPerMinute);
}

std::string ConvertToSimpleCaseString(std::string_view text) {
    std::string result;
    result.reserve(text.size());
    bool startsWord = true;
    for (const char byte : text) {
        // The <cctype> functions take an unsigned char's value; a negative char is undefined
        const auto value = static_cast<unsigned char>(byte);
        startsWord = startsWord || std::isspace(value) != 0;
        if (std::isalpha(value) == 0) {
            result += byte;
            continue;
        }
        result += static_cast<char>(startsWord ? std::toupper(value) : std::tolower(value));
        startsWord = false;
    }
    return result;
}

std::string ConvertToUrlEncodedString(std::string_view text, std::string_view kept) {
    std::string result;
    result.reserve(text.size());
    for (const char byte : text) {
        if (std::isalnum(static_cast<unsigned char>(byte)) != 0 ||
            std::ranges::contains(kept, byte)) {
            result += byte;
        } else {
            std::format_to(std::back_inserter(result), "%{:02x}", static_cast<unsigned char>(byte));
        }
    }
    return result;
}

} // namespace Gecko
