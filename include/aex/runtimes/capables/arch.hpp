/**
 * @file arch.hpp
 * @author CharlieChen114514 (725610365@qq.com)
 * @brief Detects the target architecture and defines the AEX_ARCH_* flags.
 * @version 0.1
 * @date 2026-11-15
 *
 * @copyright Copyright (c) 2026
 *
 */
#pragma once

/**
 * @brief Detects the target architecture.
 *
 * AEX_ARCH_ARM covers 32-bit ARM. AArch64 uses AEX_ARCH_AARCH64.
 */
#if defined(__x86_64__) || defined(__amd64__) || defined(_M_X64) || defined(_M_AMD64)
#    define AEX_ARCH_X86_64  1
#    define AEX_ARCH_AARCH64 0
#    define AEX_ARCH_ARM     0
#    define AEX_ARCH_RISCV32 0
#    define AEX_ARCH_RISCV64 0
#elif defined(__aarch64__) || defined(__arm64__) || defined(_M_ARM64)
#    define AEX_ARCH_X86_64  0
#    define AEX_ARCH_AARCH64 1
#    define AEX_ARCH_ARM     0
#    define AEX_ARCH_RISCV32 0
#    define AEX_ARCH_RISCV64 0
#elif defined(__arm__) || defined(_M_ARM)
#    define AEX_ARCH_X86_64  0
#    define AEX_ARCH_AARCH64 0
#    define AEX_ARCH_ARM     1
#    define AEX_ARCH_RISCV32 0
#    define AEX_ARCH_RISCV64 0
#elif defined(__riscv) && defined(__riscv_xlen) && (__riscv_xlen == 32)
#    define AEX_ARCH_X86_64  0
#    define AEX_ARCH_AARCH64 0
#    define AEX_ARCH_ARM     0
#    define AEX_ARCH_RISCV32 1
#    define AEX_ARCH_RISCV64 0
#elif defined(__riscv) && defined(__riscv_xlen) && (__riscv_xlen == 64)
#    define AEX_ARCH_X86_64  0
#    define AEX_ARCH_AARCH64 0
#    define AEX_ARCH_ARM     0
#    define AEX_ARCH_RISCV32 0
#    define AEX_ARCH_RISCV64 1
#else
#    error "AEX: Welp, you are running on the unsupported architecture"
#endif
