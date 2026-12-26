// SPDX-License-Identifier: BSD-2-Clause

#include "Utility/FantasyName.h"

#include "Utility/Converters.h"
#include "Utility/Random.h"

#include <array>
#include <namegen.h>
#include <random>
#include <string>
#include <string_view>

namespace Gecko {
namespace {

constexpr std::array<std::string_view, 18> kNamePatterns = {
    MIDDLE_EARTH,
    JAPANESE_NAMES_CONSTRAINED,
    JAPANESE_NAMES_DIVERSE,
    CHINESE_NAMES,
    GREEK_NAMES,
    HAWAIIAN_NAMES_1,
    HAWAIIAN_NAMES_2,
    OLD_LATIN_PLACE_NAMES,
    DRAGONS_PERN,
    DRAGON_RIDERS,
    POKEMON,
    FANTASY_S_A,
    FANTASY_H_L,
    FANTASY_N_L,
    FANTASY_K_N,
    FANTASY_J_G_Z,
    FANTASY_K_J_Y,
    FANTASY_S_E,
};

} // namespace

std::string GenerateRandomFantasyName(const std::string &pattern) {
    NameGen::Generator generator(pattern);
    return ConvertToSimpleCaseString(generator.toString());
}

std::string GetRandomNamePattern() {
    std::uniform_int_distribution<int> pick(0, static_cast<int>(kNamePatterns.size()) - 1);
    return std::string(kNamePatterns.at(static_cast<std::size_t>(pick(GetRandomGenerator()))));
}

} // namespace Gecko
