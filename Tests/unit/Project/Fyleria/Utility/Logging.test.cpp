// SPDX-License-Identifier: BSD-2-Clause

#include "Utility/Logging.h"

#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <tuple>

namespace fyleria::test {
namespace {

// The log file a run at a level writes, read back once the logger has shut down
std::string LogAt(Gecko::LogLevel level) {
    const auto *const info = ::testing::UnitTest::GetInstance()->current_test_info();
    const std::filesystem::path file =
        std::filesystem::path(::testing::TempDir()) / (std::string(info->name()) + ".log");
    std::filesystem::remove(file);
    Gecko::SetupLogging("Test", file.string(), level);
    Gecko::LogInfo("info {}", 1);
    Gecko::LogWarning("warning {}", 2);
    Gecko::LogError("error {}", 3);
    Gecko::ShutdownLogging();
    std::ifstream stream(file);
    return {std::istreambuf_iterator<char>(stream), std::istreambuf_iterator<char>()};
}

bool Holds(const std::string &log, const std::string &entry) {
    return log.contains(entry);
}

class LoggingAtLevel
    : public ::testing::TestWithParam<std::tuple<Gecko::LogLevel, bool, bool, bool>> {};

TEST_P(LoggingAtLevel, WritesTheEntriesAtOrAboveItsLevel) {
    const auto [level, info, warning, error] = GetParam();

    const std::string log = LogAt(level);

    EXPECT_EQ(Holds(log, "info 1"), info);
    EXPECT_EQ(Holds(log, "warning 2"), warning);
    EXPECT_EQ(Holds(log, "error 3"), error);
}

INSTANTIATE_TEST_SUITE_P(Levels, LoggingAtLevel,
                         ::testing::Values(std::tuple{Gecko::LogLevel::Trace, true, true, true},
                                           std::tuple{Gecko::LogLevel::Debug, true, true, true},
                                           std::tuple{Gecko::LogLevel::Info, true, true, true},
                                           std::tuple{Gecko::LogLevel::Warning, false, true, true},
                                           std::tuple{Gecko::LogLevel::Error, false, false, true},
                                           std::tuple{Gecko::LogLevel::Critical, false, false,
                                                      false},
                                           std::tuple{Gecko::LogLevel::Off, false, false, false}));

} // namespace
} // namespace fyleria::test
