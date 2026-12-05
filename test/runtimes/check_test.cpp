#include <aex/runtimes/check.hpp>
#include <gtest/gtest.h>

namespace {

TEST(Check, PassesOnTrue) {
    EXPECT_NO_THROW(aex::safety::Check(true));
}

TEST(Check, AbortsOnFalse) {
    EXPECT_DEATH((aex::safety::Check(false, "aex-check-failure")),
                 "check_test\\.cpp:[0-9]+: assertion failed: aex-check-failure");
}

#ifndef NDEBUG
TEST(DCheck, AbortsOnFalseInDebug) {
    EXPECT_DEATH((aex::safety::DCheck(false, "aex-dcheck-failure")),
                 "check_test\\.cpp:[0-9]+: assertion failed: aex-dcheck-failure");
}
#else
TEST(DCheck, IsNoopInRelease) {
    EXPECT_NO_THROW(aex::safety::DCheck(false, "aex-dcheck-failure"));
}
#endif

}  // namespace
