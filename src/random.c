#include "bedrock/crypto.h"
#include "bedrock/platform.h"

#if defined(BEDROCK_PLATFORM_WINDOWS)

bedrock_error_t bedrock_random_bytes(uint8_t *buffer, size_t len) {
    NTSTATUS status;

    if (!buffer || len == 0) {
        return BEDROCK_ERROR_INVALID_PARAM;
    }

    status = BCryptGenRandom(NULL, buffer, (ULONG)len, BCRYPT_USE_SYSTEM_PREFERRED_RNG);
    if (!BCRYPT_SUCCESS(status)) {
        return BEDROCK_ERROR_NOT_IMPLEMENTED;
    }

    return BEDROCK_OK;
}

#elif defined(BEDROCK_PLATFORM_LINUX) || defined(BEDROCK_PLATFORM_MACOS)

bedrock_error_t bedrock_random_bytes(uint8_t *buffer, size_t len) {
    int fd;
    ssize_t result;
    size_t total = 0;

    if (!buffer || len == 0) {
        return BEDROCK_ERROR_INVALID_PARAM;
    }

    fd = open("/dev/urandom", O_RDONLY);
    if (fd < 0) {
        return BEDROCK_ERROR_NOT_IMPLEMENTED;
    }

    while (total < len) {
        result = read(fd, buffer + total, len - total);
        if (result < 0) {
            close(fd);
            return BEDROCK_ERROR_NOT_IMPLEMENTED;
        }
        total += result;
    }

    close(fd);
    return BEDROCK_OK;
}

#else

bedrock_error_t bedrock_random_bytes(uint8_t *buffer, size_t len) {
    (void)buffer;
    (void)len;
    return BEDROCK_ERROR_NOT_IMPLEMENTED;
}

#endif
