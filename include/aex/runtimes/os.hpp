/**
 * @file os.hpp
 * @author CharlieChen114514 (725610365@qq.com)
 * @brief Detects the target operating system and defines the AEX_OS_* flags.
 * @version 0.1
 * @date 2026-11-14
 *
 * @copyright Copyright (c) 2026
 *
 */
#pragma once

#if defined(_WIN32)
#    define AEX_OS_WINDOWS 1
#    define AEX_OS_LINUX   0
#    define AEX_OS_MACOS   0
#elif defined(__linux__)
#    define AEX_OS_WINDOWS 0
#    define AEX_OS_LINUX   1
#    define AEX_OS_MACOS   0
#elif defined(__APPLE__) && defined(__MACH__)
#    define AEX_OS_WINDOWS 0
#    define AEX_OS_LINUX   0
#    define AEX_OS_MACOS   1
#else
#    error "AEX: unsupported OS"
#endif

#if AEX_OS_WINDOWS
#    define AEX_OS_POSIX 0
#else
#    define AEX_OS_POSIX 1
#endif
