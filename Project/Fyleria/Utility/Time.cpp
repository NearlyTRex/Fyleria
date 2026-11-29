// SPDX-License-Identifier: BSD-2-Clause

#include "Utility/Time.h"

#include <ctime>
#include <iomanip>
#include <sstream>
#include <string>

namespace Gecko {

std::string GetFormattedTimestamp(std::time_t time, const std::string &format) {
    std::tm local{};
    // The reentrant forms: std::localtime shares one result between every thread
#ifdef _WIN32
    localtime_s(&local, &time);
#else
    localtime_r(&time, &local);
#endif
    std::ostringstream stream;
    stream << std::put_time(&local, format.c_str());
    return stream.str();
}

} // namespace Gecko
