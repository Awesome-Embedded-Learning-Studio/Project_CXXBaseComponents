#include <aex/debug/source_location.hpp>
#include <cstdint>
#include <gtest/gtest.h>

namespace {

TEST(SourceLocation, DefaultIsEmpty) {
    const aex::debug::SourceLocation kLocation;
    EXPECT_STREQ(kLocation.file_name(), "");
    EXPECT_STREQ(kLocation.function_name(), "");
    EXPECT_EQ(kLocation.line(), 0U);
    EXPECT_EQ(kLocation.column(), 0U);
}

TEST(SourceLocation, StoresExplicitFields) {
    const aex::debug::SourceLocation kLocation{"file.cpp", "function_name", 42, 7};
    EXPECT_STREQ(kLocation.file_name(), "file.cpp");
    EXPECT_STREQ(kLocation.function_name(), "function_name");
    EXPECT_EQ(kLocation.line(), 42U);
    EXPECT_EQ(kLocation.column(), 7U);
}

TEST(SourceLocation, CapturesCallSite) {
    const auto kLocation     = AEX_CURRENT_LOCATION;
    const auto kExpectedLine = static_cast<std::uint_least32_t>(__LINE__ - 1);
    EXPECT_STREQ(kLocation.file_name(), __FILE__);
    EXPECT_EQ(kLocation.line(), kExpectedLine);
}

#if AEX_HAS_SOURCE_LOCATION
TEST(SourceLocation, ConvertsFromStandardType) {
    const std::source_location       kStandardLocation = std::source_location::current();
    const aex::debug::SourceLocation kLocation{kStandardLocation};
    EXPECT_STREQ(kLocation.file_name(), kStandardLocation.file_name());
    EXPECT_STREQ(kLocation.function_name(), kStandardLocation.function_name());
    EXPECT_EQ(kLocation.line(), kStandardLocation.line());
    EXPECT_EQ(kLocation.column(), kStandardLocation.column());
}
#endif

}  // namespace
