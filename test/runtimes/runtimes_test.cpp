#include <aex/runtimes/capables/arch.hpp>
#include <aex/runtimes/capables/base.hpp>
#include <aex/runtimes/capables/debugs.hpp>
#include <aex/runtimes/compiler.hpp>
#include <aex/runtimes/cpp_version.hpp>
#include <aex/runtimes/os.hpp>
#include <gtest/gtest.h>

namespace {

constexpr int kCompilerCount = AEX_COMPILER_CLANG + AEX_COMPILER_GCC + AEX_COMPILER_MSVC;
constexpr int kOsCount       = AEX_OS_LINUX + AEX_OS_WINDOWS + AEX_OS_MACOS;
constexpr int kArchCount =
    AEX_ARCH_X86_64 + AEX_ARCH_AARCH64 + AEX_ARCH_ARM + AEX_ARCH_RISCV32 + AEX_ARCH_RISCV64;

AEX_NODISCARD int NodiscardProbe() {
    return 1;
}

[[maybe_unused]] AEX_DEPRECATED("use NodiscardProbe") int DeprecatedProbe() {
    return 0;
}

static_assert(kCompilerCount == 1, "exactly one compiler family must be detected");
static_assert(kOsCount == 1, "exactly one OS family must be detected");
static_assert(kArchCount == 1, "exactly one architecture family must be detected");
static_assert(AEX_CXX_VERSION >= 202100L, "aex requires C++23");

TEST(Runtimes, CompilerFamilyIsExclusive) {
    EXPECT_EQ(kCompilerCount, 1);
}

TEST(Runtimes, OsFamilyIsExclusive) {
    EXPECT_EQ(kOsCount, 1);
}

TEST(Runtimes, ArchFamilyIsExclusive) {
    EXPECT_EQ(kArchCount, 1);
}

TEST(Runtimes, PosixFlagFollowsOs) {
    EXPECT_EQ(AEX_OS_POSIX, AEX_OS_WINDOWS ? 0 : 1);
}

TEST(Runtimes, AttributeMacrosAreUsable) {
    EXPECT_EQ(NodiscardProbe(), 1);
}

TEST(Runtimes, CapabilityFlagsAreBoolean) {
    EXPECT_TRUE(AEX_HAS_EXCEPTIONS == 0 || AEX_HAS_EXCEPTIONS == 1);
    EXPECT_TRUE(AEX_HAS_RTTI == 0 || AEX_HAS_RTTI == 1);
    EXPECT_TRUE(AEX_HAS_HOSTED == 0 || AEX_HAS_HOSTED == 1);
    EXPECT_TRUE(AEX_HAS_MESSAGES == 0 || AEX_HAS_MESSAGES == 1);
    EXPECT_TRUE(AEX_HAS_SOURCE_LOCATION == 0 || AEX_HAS_SOURCE_LOCATION == 1);
}

}  // namespace
