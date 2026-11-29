// SPDX-License-Identifier: BSD-2-Clause

#pragma once

#include <ctime>
#include <string>

namespace Gecko {

// A time in the local time zone, formatted with std::strftime's fields
std::string GetFormattedTimestamp(std::time_t time, const std::string &format);

} // namespace Gecko
