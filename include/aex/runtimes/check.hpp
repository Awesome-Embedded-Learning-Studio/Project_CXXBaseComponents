/**
 * @file check.hpp
 * @author CharlieChen114514 (725610365@qq.com)
 * @brief Runtime and debug-only condition checks.
 * @version 0.1
 * @date 2026-11-14
 *
 * @copyright Copyright (c) 2026
 *
 */
#pragma once

#include <aex/hosts/host_bindings.hpp>

namespace aex::safety {

/**
 * @brief Checks a condition and reports a failure through the host.
 *
 * @param[in] condition_result Condition to evaluate.
 * @param[in] k_messages Failure message. Empty by default.
 * @param[in] location Source location captured at the call site.
 */
inline void Check(bool condition_result, const char* k_messages = "",
                  debug::SourceLocation location = AEX_CURRENT_LOCATION) {
    if (condition_result) {
        return;
    }

    host::AssertionFailed(k_messages, location);
}

/**
 * @brief Checks a condition only when NDEBUG is not defined.
 *
 * @param[in] condition_result Condition to evaluate.
 * @param[in] k_messages Failure message. Empty by default.
 * @param[in] location Source location captured at the call site.
 */
inline void DCheck(bool                  condition_result [[maybe_unused]],
                   const char*           k_messages [[maybe_unused]] = "",
                   debug::SourceLocation location [[maybe_unused]]   = AEX_CURRENT_LOCATION) {
#ifndef NDEBUG
    Check(condition_result, k_messages, location);
#endif
}

}  // namespace aex::safety
