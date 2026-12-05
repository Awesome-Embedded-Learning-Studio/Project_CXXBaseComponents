/**
 * @file cpp_version.hpp
 * @author CharlieChen114514 (725610365@qq.com)
 * @brief Defines AEX_CXX_VERSION from the compiler language version macros.
 * @version 0.1
 * @date 2026-11-14
 * @note This probe stays standalone and reads only the compiler's predefined
 *       macros, so it works regardless of include order.
 *
 * @copyright Copyright (c) 2026
 *
 */
#pragma once

/**
 * @brief Reports the C++ language version as a yyyymm value.
 */
#if defined(_MSVC_LANG)
#    define AEX_CXX_VERSION _MSVC_LANG
#else
#    define AEX_CXX_VERSION __cplusplus
#endif
