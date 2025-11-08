#ifndef BEDROCK_CRYPTO_H
#define BEDROCK_CRYPTO_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stddef.h>

/* Platform detection */
#if defined(BEDROCK_PLATFORM_WINDOWS)
    #define BEDROCK_EXPORT __declspec(dllexport)
#else
    #define BEDROCK_EXPORT __attribute__((visibility("default")))
#endif

/* Hash constants */
#define BEDROCK_SHA256_DIGEST_SIZE 32
#define BEDROCK_SHA256_BLOCK_SIZE 64

/* Error codes */
typedef enum {
    BEDROCK_OK = 0,
    BEDROCK_ERROR_INVALID_PARAM = -1,
    BEDROCK_ERROR_BUFFER_TOO_SMALL = -2,
    BEDROCK_ERROR_NOT_IMPLEMENTED = -3
} bedrock_error_t;

/* SHA-256 context structure */
typedef struct {
    uint32_t state[8];
    uint64_t count;
    uint8_t buffer[BEDROCK_SHA256_BLOCK_SIZE];
} bedrock_sha256_ctx;

/* SHA-256 functions */
BEDROCK_EXPORT bedrock_error_t bedrock_sha256_init(bedrock_sha256_ctx *ctx);
BEDROCK_EXPORT bedrock_error_t bedrock_sha256_update(bedrock_sha256_ctx *ctx, const uint8_t *data, size_t len);
BEDROCK_EXPORT bedrock_error_t bedrock_sha256_final(bedrock_sha256_ctx *ctx, uint8_t digest[BEDROCK_SHA256_DIGEST_SIZE]);
BEDROCK_EXPORT bedrock_error_t bedrock_sha256(const uint8_t *data, size_t len, uint8_t digest[BEDROCK_SHA256_DIGEST_SIZE]);

/* Random number generation */
BEDROCK_EXPORT bedrock_error_t bedrock_random_bytes(uint8_t *buffer, size_t len);

/* Utility functions */
BEDROCK_EXPORT const char* bedrock_version(void);
BEDROCK_EXPORT const char* bedrock_error_string(bedrock_error_t error);

#ifdef __cplusplus
}
#endif

#endif /* BEDROCK_CRYPTO_H */
