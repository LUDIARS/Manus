#include "test_harness.hpp"

#include <exception>
#include <string_view>

namespace manus::test {
namespace {
int g_failures = 0;
const char* g_current = "";
std::filesystem::path g_fixtures;

// Accepts only `--fixtures <dir>`; anything else is a usage error.
bool parse_arguments(int argc, char** argv) {
    for (int i = 1; i < argc; ++i) {
        const std::string_view arg = argv[i];
        if (arg == "--fixtures" && i + 1 < argc) {
            g_fixtures = argv[++i];
            continue;
        }
        std::cerr << "usage: " << argv[0] << " [--fixtures <dir>]\n";
        return false;
    }
    return true;
}
}  // namespace

std::vector<TestCase>& registry() {
    static std::vector<TestCase> cases;
    return cases;
}

void record_failure(const char* file, int line, const std::string& message) {
    ++g_failures;
    std::cerr << "FAIL [" << g_current << "] " << file << ":" << line << "\n" << message << "\n";
}

const std::filesystem::path& fixtures_dir() {
    if (g_fixtures.empty()) record_failure(__FILE__, __LINE__, "--fixtures <dir> was not given");
    return g_fixtures;
}

}  // namespace manus::test

int main(int argc, char** argv) {
    using namespace manus::test;
    if (!parse_arguments(argc, argv)) return 2;
    int failed_cases = 0;
    for (const auto& tc : registry()) {
        g_current = tc.name;
        const int before = g_failures;
        try {
            tc.body();
        } catch (const std::exception& ex) {
            record_failure(__FILE__, __LINE__, std::string("unexpected exception: ") + ex.what());
        } catch (...) {
            record_failure(__FILE__, __LINE__, "unexpected non-standard exception");
        }
        if (g_failures != before) {
            ++failed_cases;
            std::cout << "[FAIL] " << tc.name << "\n";
        } else {
            std::cout << "[ ok ] " << tc.name << "\n";
        }
    }
    std::cout << registry().size() - static_cast<std::size_t>(failed_cases) << "/" << registry().size()
              << " test cases passed\n";
    return failed_cases == 0 ? 0 : 1;
}
