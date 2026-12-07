/* 
 * Platform detection macros
 */

#ifndef PLATFORM_DETECTION_H
#define PLATFORM_DETECTION_H

/* Detect operating system */
#if defined(_WIN32) || defined(_WIN64)
    #define PLATFORM_WINDOWS 1
    #define PLATFORM_NAME "Windows"
    #ifdef _WIN64
        #define PLATFORM_BITS 64
    #else
        #define PLATFORM_BITS 32
    #endif
#elif defined(__APPLE__)
    #define PLATFORM_MACOS 1
    #define PLATFORM_UNIX 1
    #define PLATFORM_NAME "macOS"
    #if defined(__arm64__) || defined(__aarch64__)
        #define PLATFORM_BITS 64
    #else
        #define PLATFORM_BITS 32
    #endif
#elif defined(__linux__)
    #define PLATFORM_LINUX 1
    #define PLATFORM_UNIX 1
    #define PLATFORM_NAME "Linux"
    #if defined(__LP64__) || defined(_WIN64)
        #define PLATFORM_BITS 64
    #else
        #define PLATFORM_BITS 32
    #endif
#elif defined(__unix__)
    #define PLATFORM_UNIX 1
    #define PLATFORM_NAME "Unix"
    #define PLATFORM_BITS 64
#else
    #error "Unknown platform"
#endif

/* Detect compiler */
#if defined(__GNUC__)
    #define COMPILER_GCC 1
    #define COMPILER_NAME "GCC"
#elif defined(__clang__)
    #define COMPILER_CLANG 1
    #define COMPILER_NAME "Clang"
#elif defined(_MSC_VER)
    #define COMPILER_MSVC 1
    #define COMPILER_NAME "MSVC"
#else
    #define COMPILER_UNKNOWN 1
    #define COMPILER_NAME "Unknown"
#endif

/* Compiler-specific features */
#if COMPILER_GCC || COMPILER_CLANG
    #define ATTRIBUTE_UNUSED __attribute__((unused))
    #define ATTRIBUTE_NONNULL __attribute__((nonnull))
    #define ATTRIBUTE_PURE __attribute__((pure))
    #define ATTRIBUTE_CONST __attribute__((const))
    #define FORCE_INLINE inline __attribute__((always_inline))
#elif COMPILER_MSVC
    #define ATTRIBUTE_UNUSED
    #define ATTRIBUTE_NONNULL
    #define ATTRIBUTE_PURE
    #define ATTRIBUTE_CONST
    #define FORCE_INLINE __forceinline
#else
    #define ATTRIBUTE_UNUSED
    #define ATTRIBUTE_NONNULL
    #define ATTRIBUTE_PURE
    #define ATTRIBUTE_CONST
    #define FORCE_INLINE inline
#endif

/* Endianness detection */
#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
    #define IS_LITTLE_ENDIAN 1
#elif defined(_WIN32)
    #define IS_LITTLE_ENDIAN 1
#else
    #include <endian.h>
    #if __BYTE_ORDER == __LITTLE_ENDIAN
        #define IS_LITTLE_ENDIAN 1
    #endif
#endif

#endif /* PLATFORM_DETECTION_H */