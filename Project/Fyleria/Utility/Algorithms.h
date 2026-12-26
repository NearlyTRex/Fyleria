// SPDX-License-Identifier: BSD-2-Clause

#pragma once

#include <algorithm>
#include <iterator>
#include <utility>
#include <vector>

namespace Gecko {

// The value held between lower and upper; when the bounds cross, lower wins
template <typename T>
[[nodiscard]] T ClipValue(const T &value, const T &lower, const T &upper) {
    return std::max(lower, std::min(value, upper));
}

// The elements both hold, sorted, each as many times as the one holding it fewer times does
template <typename T>
[[nodiscard]] std::vector<T> FindVectorIntersection(std::vector<T> first, std::vector<T> second) {
    std::ranges::sort(first);
    std::ranges::sort(second);
    std::vector<T> both;
    std::ranges::set_intersection(first, second, std::back_inserter(both));
    return both;
}

// Whether every required element is among the held ones; the held may hold others, and a
// required element given more than once is met by one held
template <typename T>
[[nodiscard]] bool ContainsAll(const std::vector<T> &held, const std::vector<T> &required) {
    return std::ranges::all_of(
        required, [&held](const T &element) { return std::ranges::contains(held, element); });
}

// Whether any of the candidates is among the held elements
template <typename T>
[[nodiscard]] bool ContainsAny(const std::vector<T> &held, const std::vector<T> &candidates) {
    return std::ranges::find_first_of(held, candidates) != held.end();
}

// Removes the first element equal to value, moving the last element into its place, so the order
// of the others is not kept
template <typename T>
void RemoveVectorElement(std::vector<T> &values, const T &value) {
    const auto found = std::ranges::find(values, value);
    if (found == values.end()) {
        return;
    }
    if (found != std::prev(values.end())) {
        *found = std::move(values.back());
    }
    values.pop_back();
}

// Sorts the values and keeps one of each
template <typename T>
void RemoveVectorDuplicates(std::vector<T> &values) {
    std::ranges::sort(values);
    const auto duplicates = std::ranges::unique(values);
    values.erase(duplicates.begin(), duplicates.end());
}

} // namespace Gecko
