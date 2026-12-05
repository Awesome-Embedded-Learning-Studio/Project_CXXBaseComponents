#include <aex/debug/source_location.hpp>
#include <aex/runtimes/capables/arch.hpp>
#include <aex/runtimes/capables/base.hpp>
#include <aex/runtimes/capables/debugs.hpp>
#include <aex/runtimes/compiler.hpp>
#include <aex/runtimes/cpp_version.hpp>
#include <aex/runtimes/os.hpp>

static_assert(AEX_HAS_EXCEPTIONS == 0, "exceptions must be disabled in this target");
static_assert(AEX_HAS_RTTI == 0, "RTTI must be disabled in this target");
static_assert(AEX_HAS_HOSTED == 1, "this target builds as hosted");
static_assert(AEX_HAS_MESSAGES == 1, "messages follow hosted by default");

int main() {
    return 0;
}
