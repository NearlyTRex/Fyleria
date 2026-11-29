// SPDX-License-Identifier: BSD-2-Clause

#include "Character/CharacterGenerator.h"

#include "Utility/Enum.h"
#include "support/AppLoaded.h"

#include <gtest/gtest.h>

#include <string>

namespace fyleria::test {
namespace {

using CharacterGeneratorTest = AppLoaded;

TEST_F(CharacterGeneratorTest, SavesAnEmptyGenerator) {
    std::string file;
    ASSERT_TRUE(Gecko::GetManagers()->GetFileManager()->CreateTempFile(file));
    Gecko::CharacterGenerator generator;

    EXPECT_TRUE(generator.SaveToFile(file, GetEnumString(Gecko::FileType::TextJson)));
}

TEST_F(CharacterGeneratorTest, SavesARandomizedGenerator) {
    std::string file;
    ASSERT_TRUE(Gecko::GetManagers()->GetFileManager()->CreateTempFile(file));
    Gecko::CharacterGenerator generator;
    generator.RandomizeAll();

    EXPECT_TRUE(generator.SaveToFile(file, GetEnumString(Gecko::FileType::TextJson)));
}

} // namespace
} // namespace fyleria::test
