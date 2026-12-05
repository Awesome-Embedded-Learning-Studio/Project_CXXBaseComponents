#include <aex/debug/source_location.hpp>
#include <type_traits>

static_assert(AEX_HAS_SOURCE_LOCATION == 0,
              "this test target must disable the standard source location type");
static_assert(std::is_same_v<decltype(AEX_CURRENT_LOCATION), aex::debug::SourceLocation>);

int main() {
    const auto kLocation = AEX_CURRENT_LOCATION;
    if (kLocation.file_name() == nullptr || kLocation.line() == 0) {
        return 1;
    }
    return 0;
}
