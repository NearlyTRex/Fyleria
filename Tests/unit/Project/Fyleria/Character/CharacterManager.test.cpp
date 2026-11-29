// SPDX-License-Identifier: BSD-2-Clause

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

using CharacterManagerTest = AppLoaded;

std::shared_ptr<Gecko::CharacterManager> Characters() {
    return Gecko::GetManagers()->GetCharacterManager();
}

std::string JsonFile() {
    return GetEnumString(Gecko::FileType::TextJson);
}

TEST_F(CharacterManagerTest, CreateEmptyCharacter) {
    EXPECT_TRUE(Characters()->CreateCharacter("EmptyCharacter"));
}

TEST_F(CharacterManagerTest, CreateEmptyCharacterFromInvalidCharID) {
    EXPECT_FALSE(Characters()->CreateCharacter(""));
}

TEST_F(CharacterManagerTest, LoadCharacterFromJson) {
    EXPECT_TRUE(Characters()->LoadCharacter(EmptyCharacter(), false));
}

TEST_F(CharacterManagerTest, LoadCharacterFromInvalidJson) {
    EXPECT_THROW(Characters()->LoadCharacter(InvalidCharacter(), false), std::exception);
}

TEST_F(CharacterManagerTest, LoadCharacterFromFile) {
    std::string file;
    ASSERT_TRUE(Gecko::GetManagers()->GetFileManager()->CreateTempFile(file));
    ASSERT_TRUE(Characters()->LoadCharacter(EmptyCharacter(), false));
    ASSERT_TRUE(Characters()->SaveCharacterToFile("EmptyCharacter", file, JsonFile()));
    ASSERT_TRUE(Characters()->UnloadCharacter("EmptyCharacter"));

    EXPECT_TRUE(Characters()->LoadCharacterFromFile(file, JsonFile(), false));
}

TEST_F(CharacterManagerTest, LoadCharacterFromInvalidFile) {
    EXPECT_FALSE(Characters()->LoadCharacterFromFile("invalidfile.json", JsonFile(), false));
}

TEST_F(CharacterManagerTest, SaveCharacterToFile) {
    std::string file;
    ASSERT_TRUE(Gecko::GetManagers()->GetFileManager()->CreateTempFile(file));
    ASSERT_TRUE(Characters()->CreateCharacter("EmptyCharacter"));

    EXPECT_TRUE(Characters()->SaveCharacterToFile("EmptyCharacter", file, JsonFile()));
}

TEST_F(CharacterManagerTest, UnloadCharacter) {
    ASSERT_TRUE(Characters()->LoadCharacter(EmptyCharacter(), false));

    EXPECT_TRUE(Characters()->UnloadCharacter("EmptyCharacter"));
}

TEST_F(CharacterManagerTest, LoadMultipleCharacters) {
    EXPECT_TRUE(Characters()->LoadCharacter(RandomCharacter1(), false));
    EXPECT_TRUE(Characters()->LoadCharacter(RandomCharacter2(), false));
}

TEST_F(CharacterManagerTest, GetInvalidCharacter) {
    EXPECT_THROW(Characters()->GetCharacter("InvalidCharacter"), Gecko::GeneralError);
}

TEST_F(CharacterManagerTest, GenerateCharacterFromGeneratorJson) {
    std::string file;
    ASSERT_TRUE(Gecko::GetManagers()->GetFileManager()->CreateTempFile(file));

    EXPECT_TRUE(
        Characters()->GenerateCharacter("GeneratedCharacter", RandomCharacterGenerator(), true));
    EXPECT_TRUE(Characters()->SaveCharacterToFile("GeneratedCharacter", file, JsonFile()));
}

TEST_F(CharacterManagerTest, GenerateCompletelyRandomCharacter) {
    std::string file;
    ASSERT_TRUE(Gecko::GetManagers()->GetFileManager()->CreateTempFile(file));
    Gecko::CharacterGenerator generator;
    generator.RandomizeAll();

    EXPECT_TRUE(Characters()->GenerateCharacter("RandomCharacter", generator, true));
    EXPECT_TRUE(Characters()->SaveCharacterToFile("RandomCharacter", file, JsonFile()));
}

TEST_F(CharacterManagerTest, RegenerateCharacterData) {
    EXPECT_TRUE(Characters()->LoadCharacter(EmptyCharacter(), true));
}

} // namespace
} // namespace fyleria::test
