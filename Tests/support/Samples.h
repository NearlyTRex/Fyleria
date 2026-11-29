// SPDX-License-Identifier: BSD-2-Clause

#pragma once

#include "Character/Character.h"
#include "Character/CharacterGenerator.h"
#include "CharacterParty/CharacterParty.h"

// Characters, generators and parties built from JSON as the engine's save and data files hold it
namespace fyleria::test {

Gecko::Character EmptyCharacter();
// Throws: its JSON is missing a comma and misspells null
Gecko::Character InvalidCharacter();
Gecko::Character RandomCharacter1();
Gecko::Character RandomCharacter2();

Gecko::CharacterGenerator RandomCharacterGenerator();

Gecko::CharacterParty EmptyAllyParty();
Gecko::CharacterParty EmptyEnemyParty();

} // namespace fyleria::test
