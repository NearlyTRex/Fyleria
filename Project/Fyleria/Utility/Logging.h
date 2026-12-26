// SPDX-License-Identifier: BSD-2-Clause

#pragma once

#include <cstdint>
#include <spdlog/spdlog.h>
#include <string>
#include <utility>

namespace Gecko {

// The least severe entry a log writes, in spdlog's order
enum class LogLevel : std::uint8_t { Trace, Debug, Info, Warning, Error, Critical, Off };

// Logs to the file, and on Linux to the console as well, from a thread of its own
void SetupLogging(const std::string &name, const std::string &file, LogLevel level);

// Writes what is still queued and closes the log
void ShutdownLogging();

template <typename... Args>
void LogInfo(spdlog::format_string_t<Args...> format, Args &&...args) {
    spdlog::info(format, std::forward<Args>(args)...);
}

template <typename... Args>
void LogWarning(spdlog::format_string_t<Args...> format, Args &&...args) {
    spdlog::warn(format, std::forward<Args>(args)...);
}

template <typename... Args>
void LogError(spdlog::format_string_t<Args...> format, Args &&...args) {
    spdlog::error(format, std::forward<Args>(args)...);
}

} // namespace Gecko
