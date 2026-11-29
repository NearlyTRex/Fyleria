// SPDX-License-Identifier: BSD-2-Clause

#pragma once

#include <cstdint>
#include <string>
#include <string_view>

namespace Gecko {

// Game time in seconds as days:hours:minutes:seconds, a game day being twelve hours
std::string ConvertGameTimeToString(std::uint64_t seconds);

// Each word's first letter upper case and its other letters lower case; a word starts at the
// first letter after the start or after whitespace, and non-letters pass through unchanged
std::string ConvertToSimpleCaseString(std::string_view text);

// Every byte but ASCII letters, digits and the kept characters as %xx in lower-case hex
std::string ConvertToUrlEncodedString(std::string_view text, std::string_view kept);

} // namespace Gecko
