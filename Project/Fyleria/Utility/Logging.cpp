// SPDX-License-Identifier: BSD-2-Clause

#include "Utility/Logging.h"

#include <cstddef>
#include <memory>
#include <spdlog/async.h>
#include <spdlog/async_logger.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <string>
#include <utility>
#include <vector>

namespace Gecko {
namespace {

// Entries queued for the logging thread before a writer waits for room
constexpr std::size_t kQueuedEntries = 8192;

static_assert(static_cast<int>(LogLevel::Trace) == spdlog::level::trace);
static_assert(static_cast<int>(LogLevel::Debug) == spdlog::level::debug);
static_assert(static_cast<int>(LogLevel::Info) == spdlog::level::info);
static_assert(static_cast<int>(LogLevel::Warning) == spdlog::level::warn);
static_assert(static_cast<int>(LogLevel::Error) == spdlog::level::err);
static_assert(static_cast<int>(LogLevel::Critical) == spdlog::level::critical);
static_assert(static_cast<int>(LogLevel::Off) == spdlog::level::off);

spdlog::level::level_enum ToSpdlog(LogLevel level) {
    return static_cast<spdlog::level::level_enum>(std::to_underlying(level));
}

} // namespace

void SetupLogging(const std::string &name, const std::string &file, LogLevel level) {
    spdlog::init_thread_pool(kQueuedEntries, 1);
    std::vector<spdlog::sink_ptr> sinks{
        std::make_shared<spdlog::sinks::basic_file_sink_mt>(file, true)};
#ifndef _WIN32
    // The game is a windowed program on Windows, which has no console to write to
    sinks.push_back(std::make_shared<spdlog::sinks::stdout_color_sink_mt>());
#endif
    auto logger = std::make_shared<spdlog::async_logger>(name, sinks.begin(), sinks.end(),
                                                         spdlog::thread_pool(),
                                                         spdlog::async_overflow_policy::block);
    logger->set_level(ToSpdlog(level));
    spdlog::set_default_logger(std::move(logger));
}

void ShutdownLogging() {
    spdlog::shutdown();
}

} // namespace Gecko
