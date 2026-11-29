// SPDX-License-Identifier: BSD-2-Clause

#include "support/Samples.h"

#include <string>
#include <string_view>

namespace fyleria::test {
namespace {

constexpr std::string_view kEmptyCharacterJson = R"(
{
    "BasicData": {
        "CharacterID": "EmptyCharacter"
    },
    "MediaData": null,
    "ProgressData": null,
    "SkillData": null
}
)";

constexpr std::string_view kInvalidCharacterJson = R"(
{
    "BasicData": {
        "CharacterID": "TestCharacter"
    },
    "MediaData": null,
    "ProgressData": null
    "SkillData": nul
}
)";

constexpr std::string_view kRandomCharacter1Json = R"(
{
    "BasicData": {
        "Age": 91,
        "BaseRace": "Faerie",
        "CharacterID": "RandomCharacter1",
        "Eyes": "Eyes2",
        "FirstName": "Shianwuo",
        "Gender": "Female",
        "Hair": "Hair2",
        "Handedness": "RightHanded",
        "LastName": "Shiacian",
        "PowerSet": "Vampire",
        "TransformedRace": "Vampire",
        "WeaponSet": "WeaponSet2"
    },
    "MediaData": null,
    "ProgressData": {
        "BluntAttack": 165,
        "BluntDefense": 57,
        "EnergyAttack": 133,
        "EnergyDefense": 154,
        "EnergyPointsCurrent": 133,
        "EnergyPointsMax": 133,
        "EnergyRegen": 63,
        "HealthPointsCurrent": 10,
        "HealthPointsMax": 10,
        "HealthRegen": 63,
        "MagicAttack": 112,
        "MagicDefense": 74,
        "MagicPointsCurrent": 176,
        "MagicPointsMax": 176,
        "MagicRegen": 114,
        "PierceAttack": 84,
        "PierceDefense": 194,
        "SlashAttack": 169,
        "SlashDefense": 188,
        "Speed": 143
    },
    "SkillData": {
        "Alchemist": 198,
        "Ambidextrous": 8,
        "Avatar": 5,
        "Barbarian": 173,
        "Blademaster": 193,
        "Blood": 71,
        "Bowbane": 197,
        "Bowsmith": 157,
        "Chemist": 23,
        "Dark": 99,
        "Earth": 182,
        "Energist": 108,
        "Fire": 130,
        "Flesh": 138,
        "Focused": 100,
        "Force": 196,
        "Goldbane": 199,
        "Goldsmith": 192,
        "Hammerbane": 180,
        "Hammersmith": 201,
        "Healer": 137,
        "Holy": 176,
        "Ice": 139,
        "Light": 32,
        "Mage": 29,
        "Mind": 94,
        "Platebane": 103,
        "Platesmith": 124,
        "Rogue": 118,
        "Scalebane": 107,
        "Scalesmith": 97,
        "Shieldbane": 176,
        "Shieldsmith": 182,
        "Shock": 186,
        "Spellbane": 163,
        "Spellsmith": 67,
        "Stalwart": 154,
        "StudRemover": 95,
        "Swordbane": 138,
        "Swordsmith": 181,
        "Tanner": 190,
        "Threadbare": 182,
        "Weaver": 189,
        "Wind": 159
    }
}
)";

constexpr std::string_view kRandomCharacter2Json = R"(
{
    "BasicData": {
        "Age": 87,
        "BaseRace": "Caetian",
        "CharacterID": "RandomCharacter2",
        "Eyes": "Eyes2",
        "FirstName": "Li'ona",
        "Gender": "Female",
        "Hair": "Hair2",
        "Handedness": "LeftHanded",
        "LastName": "Aoake",
        "PowerSet": "Sidhe",
        "TransformedRace": "Zombie",
        "WeaponSet": "WeaponSet2"
    },
    "MediaData": null,
    "ProgressData": {
        "BluntAttack": 150,
        "BluntDefense": 162,
        "EnergyAttack": 193,
        "EnergyDefense": 67,
        "EnergyPointsCurrent": 91,
        "EnergyPointsMax": 91,
        "EnergyRegen": 158,
        "HealthPointsCurrent": 82,
        "HealthPointsMax": 82,
        "HealthRegen": 175,
        "MagicAttack": 92,
        "MagicDefense": 177,
        "MagicPointsCurrent": 173,
        "MagicPointsMax": 173,
        "MagicRegen": 114,
        "PierceAttack": 112,
        "PierceDefense": 164,
        "SlashAttack": 90,
        "SlashDefense": 114,
        "Speed": 128
    },
    "SkillData": {
        "Alchemist": 75,
        "Ambidextrous": 196,
        "Avatar": 59,
        "Barbarian": 169,
        "Blademaster": 124,
        "Blood": 114,
        "Bowbane": 62,
        "Bowsmith": 43,
        "Chemist": 77,
        "Dark": 172,
        "Earth": 24,
        "Energist": 192,
        "Fire": 195,
        "Flesh": 108,
        "Focused": 157,
        "Force": 196,
        "Goldbane": 82,
        "Goldsmith": 151,
        "Hammerbane": 196,
        "Hammersmith": 160,
        "Healer": 124,
        "Holy": 7,
        "Ice": 56,
        "Light": 41,
        "Mage": 172,
        "Mind": 86,
        "Platebane": 187,
        "Platesmith": 162,
        "Rogue": 186,
        "Scalebane": 99,
        "Scalesmith": 136,
        "Shieldbane": 86,
        "Shieldsmith": 79,
        "Shock": 150,
        "Spellbane": 86,
        "Spellsmith": 140,
        "Stalwart": 165,
        "StudRemover": 183,
        "Swordbane": 87,
        "Swordsmith": 143,
        "Tanner": 108,
        "Threadbare": 185,
        "Weaver": 96,
        "Wind": 192
    }
}
)";

} // namespace

Gecko::Character EmptyCharacter() {
    return {std::string(kEmptyCharacterJson)};
}

Gecko::Character InvalidCharacter() {
    return {std::string(kInvalidCharacterJson)};
}

Gecko::Character RandomCharacter1() {
    return {std::string(kRandomCharacter1Json)};
}

Gecko::Character RandomCharacter2() {
    return {std::string(kRandomCharacter2Json)};
}

} // namespace fyleria::test
