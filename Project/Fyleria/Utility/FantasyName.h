// SPDX-License-Identifier: BSD-2-Clause

#pragma once

#include <string>
#include <string_view>

namespace Gecko {

// A name generated from a FantasyName pattern, in simple case
std::string GenerateRandomFantasyName(const std::string &pattern);

// One of the patterns character names are generated from, drawn at random
std::string GetRandomNamePattern();

// Leads a pattern whose generated name starts with a capital
inline constexpr std::string_view kCapitalizationToken = "!";

} // namespace Gecko
