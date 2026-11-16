// http/file_time: file_time_type -> Unix epoch milliseconds (the ETag's mtime).
#include <chrono>
#include <filesystem>

#include "http/file_time.hpp"
#include "test_harness.hpp"

using manus::http::file_time_to_epoch_ms;

namespace {

std::filesystem::file_time_type file_time_at_ms(std::int64_t epoch_ms) {
    const std::chrono::sys_time<std::chrono::milliseconds> sys{std::chrono::milliseconds{epoch_ms}};
    return std::chrono::clock_cast<std::filesystem::file_time_type::clock>(sys);
}

}  // namespace

TEST_CASE(unix_epoch_is_zero) {
    CHECK_EQ(file_time_to_epoch_ms(file_time_at_ms(0)), std::int64_t{0});
}

TEST_CASE(known_instant_round_trips) {
    // 2024-01-02T03:04:05.678Z
    constexpr std::int64_t kMs = 1704164645678;
    CHECK_EQ(file_time_to_epoch_ms(file_time_at_ms(kMs)), kMs);
}

TEST_CASE(sub_millisecond_part_is_truncated) {
    const auto t = file_time_at_ms(1704164645678) + std::chrono::microseconds{999};
    CHECK_EQ(file_time_to_epoch_ms(t), std::int64_t{1704164645678});
}

TEST_CASE(now_matches_system_clock) {
    const auto before = std::chrono::duration_cast<std::chrono::milliseconds>(
                            std::chrono::system_clock::now().time_since_epoch())
                            .count();
    const std::int64_t ms = file_time_to_epoch_ms(std::filesystem::file_time_type::clock::now());
    const auto after = std::chrono::duration_cast<std::chrono::milliseconds>(
                           std::chrono::system_clock::now().time_since_epoch())
                           .count();
    CHECK(ms >= before - 1000);
    CHECK(ms <= after + 1000);
}
