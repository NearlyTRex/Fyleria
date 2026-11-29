// SPDX-License-Identifier: BSD-2-Clause

#include "support/Samples.h"

#include <string>
#include <string_view>

namespace fyleria::test {
namespace {

constexpr std::string_view kEmptyAllyPartyJson = R"(
{
    "AvailableTargetTypes": [
        "Ally1",
        "Ally2",
        "Ally3",
        "Ally4",
        "Ally5",
        "Ally6"
    ],
    "Items": {},
    "Members": {},
    "PartyID": "EmptyAllyParty",
    "PartyType": "Ally",
    "PlayTime": 0,
    "TakenTargetTypes": []
}
)";

constexpr std::string_view kEmptyEnemyPartyJson = R"(
{
    "AvailableTargetTypes": [
        "Enemy1",
        "Enemy2",
        "Enemy3",
        "Enemy4",
        "Enemy5",
        "Enemy6"
    ],
    "Items": {},
    "Members": {},
    "PartyID": "EmptyEnemyParty",
    "PartyType": "Enemy",
    "PlayTime": 0,
    "TakenTargetTypes": []
}
)";

} // namespace

Gecko::CharacterParty EmptyAllyParty() {
    return {std::string(kEmptyAllyPartyJson)};
}

Gecko::CharacterParty EmptyEnemyParty() {
    return {std::string(kEmptyEnemyPartyJson)};
}

} // namespace fyleria::test
