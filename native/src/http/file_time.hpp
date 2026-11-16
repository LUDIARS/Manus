#pragma once

#include <cstdint>
#include <filesystem>

namespace manus::http {

// A file's last-write time as Unix epoch milliseconds (fs.statSync().mtimeMs,
// truncated), the value the ETag is built from. Uses std::chrono::clock_cast,
// which every C++20 standard library provides (file_clock::to_sys is
// libstdc++/libc++ only; MSVC's file_clock has to_utc instead).
std::int64_t file_time_to_epoch_ms(std::filesystem::file_time_type time);

}  // namespace manus::http
