// SPDX-License-Identifier: BSD-2-Clause

#include "Utility/Algorithms.h"

#include <gtest/gtest.h>

#include <string>
#include <vector>

namespace fyleria::test {
namespace {

using Strings = std::vector<std::string>;

TEST(Algorithms, ClipValueHoldsAValueBetweenItsBounds) {
    EXPECT_EQ(Gecko::ClipValue(5, 0, 10), 5);
    EXPECT_EQ(Gecko::ClipValue(-3, 0, 10), 0);
    EXPECT_EQ(Gecko::ClipValue(12, 0, 10), 10);
}

TEST(Algorithms, ClipValueGivesTheLowerBoundWhenTheBoundsCross) {
    EXPECT_EQ(Gecko::ClipValue(5, 10, 0), 10);
}

TEST(Algorithms, AnIntersectionIsSortedAndKeepsTheFewerRepeats) {
    EXPECT_EQ(
        Gecko::FindVectorIntersection<std::string>({"b", "a", "a", "c"}, {"a", "b", "a", "a"}),
        (Strings{"a", "a", "b"}));
    EXPECT_TRUE(Gecko::FindVectorIntersection<std::string>({"a"}, {"b"}).empty());
}

TEST(Algorithms, ContainsAllHoldsWhenEveryRequiredElementIsHeld) {
    EXPECT_TRUE(Gecko::ContainsAll<std::string>({"a", "b"}, {"b", "a"}));
    EXPECT_TRUE(Gecko::ContainsAll<std::string>({"a", "b", "c"}, {"a", "c"}));
}

TEST(Algorithms, ContainsAllMeetsARepeatedRequirementWithOneHeld) {
    EXPECT_TRUE(Gecko::ContainsAll<std::string>({"a"}, {"a", "a"}));
}

TEST(Algorithms, ContainsAllFailsWhenARequiredElementIsMissing) {
    EXPECT_FALSE(Gecko::ContainsAll<std::string>({"a", "c"}, {"a", "b"}));
    EXPECT_FALSE(Gecko::ContainsAll<std::string>({}, {"a"}));
}

TEST(Algorithms, ContainsAllHoldsWhenNothingIsRequired) {
    EXPECT_TRUE(Gecko::ContainsAll<std::string>({"a"}, {}));
}

TEST(Algorithms, ContainsAnyHoldsWhenAnyCandidateIsHeld) {
    EXPECT_TRUE(Gecko::ContainsAny<std::string>({"a", "b"}, {"c", "b"}));
    EXPECT_FALSE(Gecko::ContainsAny<std::string>({"a", "b"}, {"c"}));
    EXPECT_FALSE(Gecko::ContainsAny<std::string>({}, {"c"}));
}

TEST(Algorithms, RemovingAnElementMovesTheLastIntoItsPlace) {
    Strings values{"a", "b", "c", "d"};
    Gecko::RemoveVectorElement<std::string>(values, "b");

    EXPECT_EQ(values, (Strings{"a", "d", "c"}));
}

TEST(Algorithms, RemovingTheLastElementLeavesTheOthersInOrder) {
    Strings values{"a", "b", "c"};
    Gecko::RemoveVectorElement<std::string>(values, "c");

    EXPECT_EQ(values, (Strings{"a", "b"}));
}

TEST(Algorithms, RemovingAnElementTakesOnlyTheFirstOfItsRepeats) {
    Strings values{"a", "b", "a"};
    Gecko::RemoveVectorElement<std::string>(values, "a");

    EXPECT_EQ(values, (Strings{"a", "b"}));
}

TEST(Algorithms, RemovingAnAbsentElementChangesNothing) {
    Strings values{"a", "b"};
    Gecko::RemoveVectorElement<std::string>(values, "c");

    EXPECT_EQ(values, (Strings{"a", "b"}));
}

TEST(Algorithms, RemovingDuplicatesSortsAndKeepsOneOfEach) {
    Strings values{"c", "a", "b", "a", "c"};
    Gecko::RemoveVectorDuplicates(values);

    EXPECT_EQ(values, (Strings{"a", "b", "c"}));
}

} // namespace
} // namespace fyleria::test
