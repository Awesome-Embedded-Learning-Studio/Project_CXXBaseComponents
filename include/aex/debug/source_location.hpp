/**
 * @file source_location.hpp
 * @author CharlieChen114514 (725610365@qq.com)
 * @brief Portable, non-owning source location for debug and error paths.
 * @version 0.1
 * @date 2026-11-14
 *
 * @copyright Copyright (c) 2026
 *
 */
#pragma once

#include <aex/runtimes/capables/debugs.hpp>
#include <cstdint>

namespace aex::debug {

/**
 * @brief Non-owning source location with a standard-like interface.
 *
 * The stored strings point to static storage owned by the compiler. They stay
 * valid for the lifetime of the program and are never copied.
 *
 * @since 0.1.0
 */
class SourceLocation {
public:
    /**
     * @brief Constructs an empty location.
     */
    constexpr SourceLocation() noexcept = default;

    /**
     * @brief Constructs a location from explicit fields.
     *
     * @param[in] file Source file name.
     * @param[in] function Function name.
     * @param[in] line Source line number.
     * @param[in] column Source column number.
     */
    constexpr SourceLocation(const char* file, const char* function, std::uint_least32_t line,
                             std::uint_least32_t column = 0) noexcept
        : file_(file), function_(function), line_(line), column_(column) {}

#if AEX_HAS_SOURCE_LOCATION
    /**
     * @brief Converts a std::source_location into an aex location.
     *
     * @param[in] location Standard library source location.
     */
    explicit constexpr SourceLocation(std::source_location location) noexcept
        : file_(location.file_name()),
          function_(location.function_name()),
          line_(location.line()),
          column_(location.column()) {}
#endif

    /**
     * @brief Returns the source file name.
     *
     * @return Non-owning file name string.
     */
    [[nodiscard]] constexpr const char* file_name() const noexcept { return file_; }

    /**
     * @brief Returns the function name.
     *
     * @return Non-owning function name string.
     */
    [[nodiscard]] constexpr const char* function_name() const noexcept { return function_; }

    /**
     * @brief Returns the source line number.
     *
     * @return One-based line number.
     */
    [[nodiscard]] constexpr std::uint_least32_t line() const noexcept { return line_; }

    /**
     * @brief Returns the source column number.
     *
     * @return One-based column number, or zero when unavailable.
     */
    [[nodiscard]] constexpr std::uint_least32_t column() const noexcept { return column_; }

private:
    const char*         file_     = "";
    const char*         function_ = "";
    std::uint_least32_t line_     = 0;
    std::uint_least32_t column_   = 0;
};

}  // namespace aex::debug

/**
 * @brief Captures the current source location.
 *
 * With std::source_location the macro expands to current() and keeps the
 * caller site when used as a default argument. Otherwise it builds an
 * aex::debug::SourceLocation from __FILE__ and __LINE__. The fallback leaves
 * the function name empty because __func__ is not available in default
 * arguments.
 */
#if AEX_HAS_SOURCE_LOCATION
#    define AEX_CURRENT_LOCATION ::aex::debug::SourceLocation(::std::source_location::current())
#else
#    define AEX_CURRENT_LOCATION ::aex::debug::SourceLocation{__FILE__, "", __LINE__, 0}
#endif
