/**
 * @file compiler.hpp
 * @author CharlieChen114514 (725610365@qq.com)
 * @brief Detects the compiler family and defines the AEX_COMPILER_* flags.
 * @version 0.1
 * @date 2026-11-14
 *
 * @copyright Copyright (c) 2026
 *
 */
#pragma once

#if defined(__clang__)
#    define AEX_COMPILER_CLANG 1
#    define AEX_COMPILER_GCC   0
#    define AEX_COMPILER_MSVC  0
#elif defined(__GNUC__)
#    define AEX_COMPILER_CLANG 0
#    define AEX_COMPILER_GCC   1
#    define AEX_COMPILER_MSVC  0
#elif defined(_MSC_VER)
#    define AEX_COMPILER_CLANG 0
#    define AEX_COMPILER_GCC   0
#    define AEX_COMPILER_MSVC  1
#else
#    error "AEX: unsupported compiler"
#endif
