#ifndef BEDROCK_PLATFORM_H
#define BEDROCK_PLATFORM_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#include <stdint.h>

/* Platform-specific includes and definitions */
#if defined(BEDROCK_PLATFORM_WINDOWS)
    #include <windows.h>
    #include <bcrypt.h>
#elif defined(BEDROCK_PLATFORM_LINUX) || defined(BEDROCK_PLATFORM_MACOS)
    #include <unistd.h>
    #include <fcntl.h>
    #include <sys/types.h>
#endif

/* Endianness detection */
#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
    #define BEDROCK_BIG_ENDIAN 1
#else
    #define BEDROCK_LITTLE_ENDIAN 1
#endif

/* Byte order conversion */
static inline uint32_t bedrock_be32(uint32_t x) {
#ifdef BEDROCK_BIG_ENDIAN
    return x;
#else
    return ((x & 0xFF000000) >> 24) |
           ((x & 0x00FF0000) >> 8)  |
           ((x & 0x0000FF00) << 8)  |
           ((x & 0x000000FF) << 24);
#endif
}

static inline uint64_t bedrock_be64(uint64_t x) {
#ifdef BEDROCK_BIG_ENDIAN
    return x;
#else
    return ((x & 0xFF00000000000000ULL) >> 56) |
           ((x & 0x00FF000000000000ULL) >> 40) |
           ((x & 0x0000FF0000000000ULL) >> 24) |
           ((x & 0x000000FF00000000ULL) >> 8)  |
           ((x & 0x00000000FF000000ULL) << 8)  |
           ((x & 0x0000000000FF0000ULL) << 24) |
           ((x & 0x000000000000FF00ULL) << 40) |
           ((x & 0x00000000000000FFULL) << 56);
#endif
}

#ifdef __cplusplus
}
#endif

#endif /* BEDROCK_PLATFORM_H */
