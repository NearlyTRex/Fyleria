// SPDX-License-Identifier: BSD-2-Clause

#include "Utility/Errors.h"

#include <source_location>
#include <stdexcept>
#include <string>

namespace Gecko {

GeneralError::GeneralError(const std::string &message, std::source_location where)
    : std::runtime_error(message), where_(where) {}

const std::source_location &GeneralError::Where() const noexcept {
    return where_;
}

} // namespace Gecko
