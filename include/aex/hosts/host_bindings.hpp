/**
 * @file host_bindings.hpp
 * @author CharlieChen114514 (725610365@qq.com)
 * @brief Host binding entry points that each platform must provide.
 * @version 0.1
 * @date 2026-11-14
 *
 * @copyright Copyright (c) 2026
 *
 */
#pragma once

#include <aex/debug/source_location.hpp>

namespace aex::host {

/**
 * @brief Reports a failed assertion through the consuming platform.
 *
 * The application, BSP, or platform adapter must provide exactly one definition
 * when this function is referenced. aex provides no default implementation.
 * The implementation must not return or throw. It can terminate the process,
 * reset the target, or halt execution according to platform policy.
 *
 * @param[in] k_message Failure message. May be null.
 * @param[in] location Source location captured at the call site.
 *
 * @since 0.1.0
 */
[[noreturn]] void AssertionFailed(const char*           k_message,
                                  debug::SourceLocation location = AEX_CURRENT_LOCATION) noexcept;

}  // namespace aex::host
