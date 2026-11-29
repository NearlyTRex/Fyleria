// SPDX-License-Identifier: BSD-2-Clause

#include "CharacterParty/CharacterPartyManager.h"

#include "Character/CharacterManager.h"
#include "Utility/Enum.h"
#include "support/AppLoaded.h"
#include "support/Samples.h"

#include <gtest/gtest.h>

#include <exception>
#include <memory>
#include <string>

namespace fyleria::test {
namespace {

using CharacterPartyManagerTest = AppLoaded;

std::shared_ptr<Gecko::CharacterPartyManager> Parties() {
    return Gecko::GetManagers()->GetCharacterPartyManager();
}

std::string Ally() {
    return GetEnumString(Gecko::CharacterPartyType::Ally);
}

std::string Enemy() {
    return GetEnumString(Gecko::CharacterPartyType::Enemy);
}

std::string JsonFile() {
    return GetEnumString(Gecko::FileType::TextJson);
}

TEST_F(CharacterPartyManagerTest, LoadParty) {
    EXPECT_TRUE(Parties()->LoadParty(EmptyAllyParty(), false));
    EXPECT_TRUE(Parties()->LoadParty(EmptyAllyParty(), true));
}

TEST_F(CharacterPartyManagerTest, LoadPartyFromFile) {
    std::string file;
    ASSERT_TRUE(Gecko::GetManagers()->GetFileManager()->CreateTempFile(file));
    ASSERT_TRUE(Parties()->CreateParty("EmptyParty", Ally(), false));
    ASSERT_TRUE(Parties()->SavePartyToFile("EmptyParty", file, JsonFile()));
    ASSERT_TRUE(Parties()->UnloadParty("EmptyParty"));

    EXPECT_TRUE(Parties()->LoadPartyFromFile(file, JsonFile(), false));
    EXPECT_TRUE(Parties()->UnloadParty("EmptyParty"));
    EXPECT_TRUE(Parties()->LoadPartyFromFile(file, JsonFile(), true));
}

TEST_F(CharacterPartyManagerTest, SavePartyToFile) {
    std::string file;
    ASSERT_TRUE(Gecko::GetManagers()->GetFileManager()->CreateTempFile(file));
    ASSERT_TRUE(Parties()->CreateParty("EmptyParty", Ally(), false));

    EXPECT_TRUE(Parties()->SavePartyToFile("EmptyParty", file, JsonFile()));
}

TEST_F(CharacterPartyManagerTest, CreateParty) {
    EXPECT_TRUE(Parties()->CreateParty("EmptyParty", Ally(), false));
    EXPECT_FALSE(Parties()->CreateParty("", Ally(), false));
}

TEST_F(CharacterPartyManagerTest, UnloadParty) {
    ASSERT_TRUE(Parties()->CreateParty("AllyParty", Ally(), false));
    EXPECT_TRUE(Parties()->UnloadParty("AllyParty"));
    ASSERT_TRUE(Parties()->CreateParty("EnemyParty", Enemy(), false));
    EXPECT_TRUE(Parties()->UnloadParty("EnemyParty"));
}

TEST_F(CharacterPartyManagerTest, SetAsCurrentParty) {
    ASSERT_TRUE(Parties()->CreateParty("AllyParty", Ally(), false));
    ASSERT_TRUE(Parties()->CreateParty("EnemyParty", Enemy(), false));

    EXPECT_TRUE(Parties()->SetAsCurrentParty("AllyParty", Ally()));
    EXPECT_TRUE(Parties()->SetAsCurrentParty("EnemyParty", Enemy()));
}

TEST_F(CharacterPartyManagerTest, UnloadAllParties) {
    ASSERT_TRUE(Parties()->CreateParty("AllyParty", Ally(), false));
    ASSERT_TRUE(Parties()->CreateParty("EnemyParty", Enemy(), false));

    EXPECT_TRUE(Parties()->UnloadAllParties());
}

TEST_F(CharacterPartyManagerTest, DoesPartyExistByID) {
    ASSERT_TRUE(Parties()->CreateParty("AllyParty", Ally(), false));

    EXPECT_TRUE(Parties()->DoesPartyExistByID("AllyParty"));
}

TEST_F(CharacterPartyManagerTest, DoesPartyExistByType) {
    ASSERT_TRUE(Parties()->CreateParty("AllyParty", Ally(), false));

    EXPECT_TRUE(Parties()->DoesPartyExistByType(Ally()));
}

TEST_F(CharacterPartyManagerTest, IsValidPartyID) {
    EXPECT_TRUE(Parties()->IsValidPartyID("PartyID"));
    EXPECT_TRUE(Parties()->IsValidPartyID("Ano ther party ID String@!"));
    EXPECT_FALSE(Parties()->IsValidPartyID(""));
}

TEST_F(CharacterPartyManagerTest, GetPartyByID) {
    ASSERT_TRUE(Parties()->LoadParty(EmptyAllyParty(), false));

    EXPECT_NO_THROW(Parties()->GetPartyByID("EmptyAllyParty"));
    EXPECT_THROW(Parties()->GetPartyByID("UnknownParty"), Gecko::GeneralError);
}

TEST_F(CharacterPartyManagerTest, GetPartyByType) {
    ASSERT_TRUE(Parties()->LoadParty(EmptyAllyParty(), false, true));

    EXPECT_NO_THROW(Parties()->GetPartyByType(Ally()));
    EXPECT_THROW(Parties()->GetPartyByType(""), std::exception);
}

TEST_F(CharacterPartyManagerTest, GetCurrentAllyParty) {
    ASSERT_TRUE(Parties()->LoadParty(EmptyAllyParty(), false, true));

    EXPECT_NO_THROW(Parties()->GetCurrentAllyParty());
}

TEST_F(CharacterPartyManagerTest, GetCurrentEnemyParty) {
    ASSERT_TRUE(Parties()->LoadParty(EmptyEnemyParty(), false, true));

    EXPECT_NO_THROW(Parties()->GetCurrentEnemyParty());
}

TEST_F(CharacterPartyManagerTest, GetAllPartyIDs) {
    ASSERT_TRUE(Parties()->LoadParty(EmptyAllyParty(), false));
    ASSERT_TRUE(Parties()->LoadParty(EmptyEnemyParty(), false));

    EXPECT_EQ(Parties()->GetAllPartyIDs().size(), 2U);
}

} // namespace
} // namespace fyleria::test
