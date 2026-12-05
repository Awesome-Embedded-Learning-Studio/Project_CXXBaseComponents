/**
 * @file debugs.hpp
 * @author CharlieChen114514 (725610365@qq.com)
 * @brief Debug capability probes, including std::source_location detection.
 * @version 0.1
 * @date 2026-11-14
 *
 * @copyright Copyright (c) 2026
 *
 */
#pragma once

// Define AEX_HAS_SOURCE_LOCATION before inclusion to override detection. This
// is useful when a target provides its own source location type.
#ifndef AEX_HAS_SOURCE_LOCATION
#    if defined(__has_include)
#        if __has_include(<source_location>)
#            include <source_location>
#            if defined(__cpp_lib_source_location) && __cpp_lib_source_location >= 201907L
#                define AEX_HAS_SOURCE_LOCATION 1
#            endif
#        endif
#    endif
#endif

/**
 * @brief Selects the fallback location type when no standard type is present.
 */
#ifndef AEX_HAS_SOURCE_LOCATION
#    define AEX_HAS_SOURCE_LOCATION 0
#endif
