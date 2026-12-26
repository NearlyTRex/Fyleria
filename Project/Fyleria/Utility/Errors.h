// SPDX-License-Identifier: BSD-2-Clause

#pragma once

#include <source_location>
#include <stdexcept>
#include <string>

namespace Gecko {

// An engine error: what went wrong, and where in the engine it was raised
class GeneralError : public std::runtime_error {
public:
    explicit GeneralError(const std::string &message,
                          std::source_location where = std::source_location::current());

    [[nodiscard]] const std::source_location &Where() const noexcept;

private:
    std::source_location where_;
};

} // namespace Gecko
