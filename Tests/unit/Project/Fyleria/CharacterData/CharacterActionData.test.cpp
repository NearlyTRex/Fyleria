// SPDX-License-Identifier: BSD-2-Clause

#include "CharacterData/CharacterActionData.h"

#include "Character/CharacterManager.h"
#include "CharacterAction/CharacterAction.h"
#include "support/AppLoaded.h"

#include <gtest/gtest.h>

namespace fyleria::test {
namespace {

using CharacterActionDataTest = AppLoaded;

TEST_F(CharacterActionDataTest, AnActionsCostsComeOffTheirOwnPoints) {
    ASSERT_TRUE(Gecko::GetManagers()->GetCharacterManager()->CreateCharacter("Spender"));
    Gecko::Character &character =
        Gecko::GetManagers()->GetCharacterManager()->GetCharacter("Spender");
    Gecko::CharacterProgressData &progress = character.GetProgressData();
    progress.SetHealthPointsCurrent(20);
    progress.SetMagicPointsCurrent(20);
    progress.SetEnergyPointsCurrent(20);
    Gecko::CharacterAction action;
    action.SetCostHP(3);
    action.SetCostMP(4);
    action.SetCostEP(5);

    character.GetActionData().ApplyActionCost("Spender", action);

    EXPECT_EQ(progress.GetHealthPointsCurrent(), 17);
    EXPECT_EQ(progress.GetMagicPointsCurrent(), 16);
    EXPECT_EQ(progress.GetEnergyPointsCurrent(), 15);
}

} // namespace
} // namespace fyleria::test
