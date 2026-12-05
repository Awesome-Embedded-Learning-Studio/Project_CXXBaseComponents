/**
 * @file base.hpp
 * @author CharlieChen114514 (725610365@qq.com)
 * @brief Compiler, language, and platform capability probes.
 * @version 0.1
 * @date 2026-11-14
 *
 * @copyright Copyright (c) 2026
 *
 */
#pragma once

#include <aex/runtimes/compiler.hpp>

/**
 * @brief Detects whether exceptions are enabled.
 */
#if defined(__cpp_exceptions) || defined(__EXCEPTIONS) || defined(_CPPUNWIND)
#    define AEX_HAS_EXCEPTIONS 1
#else
#    define AEX_HAS_EXCEPTIONS 0
#endif

/**
 * @brief Detects whether RTTI is enabled.
 */
#if defined(__cpp_rtti) || defined(__GXX_RTTI) || defined(_CPPRTTI)
#    define AEX_HAS_RTTI 1
#else
#    define AEX_HAS_RTTI 0
#endif

/**
 * @brief Detects whether the implementation is hosted.
 */
#if defined(__STDC_HOSTED__) && (__STDC_HOSTED__ == 0)
#    define AEX_HAS_HOSTED 0
#else
#    define AEX_HAS_HOSTED 1
#endif

/**
 * @brief Enables rich error messages on hosted builds.
 */
#if !defined(AEX_HAS_MESSAGES)
#    define AEX_HAS_MESSAGES AEX_HAS_HOSTED
#endif

/**
 * @brief Defines the inlining and unreachable hints for the active compiler.
 */
#if AEX_COMPILER_MSVC
#    define AEX_INLINE        __forceinline
#    define AEX_NOINLINE      __declspec(noinline)
#    define AEX_UNREACHABLE() __assume(false)
#else
#    define AEX_INLINE        __attribute__((always_inline)) inline
#    define AEX_NOINLINE      __attribute__((noinline))
#    define AEX_UNREACHABLE() __builtin_unreachable()
#endif

/**
 * @brief Defines the branch prediction hints for the active compiler.
 */
#if AEX_COMPILER_MSVC
#    define AEX_LIKELY(condition)   (condition)
#    define AEX_UNLIKELY(condition) (condition)
#else
#    define AEX_LIKELY(condition)   __builtin_expect(!!(condition), 1)
#    define AEX_UNLIKELY(condition) __builtin_expect(!!(condition), 0)
#endif

/**
 * @brief Marks a return value that must not be discarded.
 */
#if defined(__cplusplus)
#    define AEX_NODISCARD [[nodiscard]]
#elif AEX_COMPILER_MSVC
#    define AEX_NODISCARD
#else
#    define AEX_NODISCARD __attribute__((warn_unused_result))
#endif

/**
 * @brief Marks a declaration as deprecated and carries a replacement message.
 */
#if defined(__cplusplus)
#    define AEX_DEPRECATED(message) [[deprecated(message)]]
#elif AEX_COMPILER_MSVC
#    define AEX_DEPRECATED(message) __declspec(deprecated(message))
#else
#    define AEX_DEPRECATED(message) __attribute__((deprecated(message)))
#endif
