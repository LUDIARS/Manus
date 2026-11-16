#include "http/file_time.hpp"

#include <chrono>

namespace manus::http {

std::int64_t file_time_to_epoch_ms(std::filesystem::file_time_type time) {
    const auto sys = std::chrono::clock_cast<std::chrono::system_clock>(time);
    return std::chrono::duration_cast<std::chrono::milliseconds>(sys.time_since_epoch()).count();
}

}  // namespace manus::http
