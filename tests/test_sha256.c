#include "bedrock/crypto.h"
#include <stdio.h>
#include <string.h>

static int test_sha256_empty() {
    uint8_t digest[BEDROCK_SHA256_DIGEST_SIZE];
    uint8_t expected[BEDROCK_SHA256_DIGEST_SIZE] = {
        0xe3, 0xb0, 0xc4, 0x42, 0x98, 0xfc, 0x1c, 0x14,
        0x9a, 0xfb, 0xf4, 0xc8, 0x99, 0x6f, 0xb9, 0x24,
        0x27, 0xae, 0x41, 0xe4, 0x64, 0x9b, 0x93, 0x4c,
        0xa4, 0x95, 0x99, 0x1b, 0x78, 0x52, 0xb8, 0x55
    };
    bedrock_error_t err;

    err = bedrock_sha256((const uint8_t*)"", 0, digest);
    if (err != BEDROCK_OK) {
        printf("FAIL: bedrock_sha256 returned error: %s\n", bedrock_error_string(err));
        return 1;
    }

    if (memcmp(digest, expected, BEDROCK_SHA256_DIGEST_SIZE) != 0) {
        printf("FAIL: SHA-256 digest mismatch for empty string\n");
        return 1;
    }

    printf("PASS: SHA-256 empty string\n");
    return 0;
}

static int test_sha256_abc() {
    uint8_t digest[BEDROCK_SHA256_DIGEST_SIZE];
    uint8_t expected[BEDROCK_SHA256_DIGEST_SIZE] = {
        0xba, 0x78, 0x16, 0xbf, 0x8f, 0x01, 0xcf, 0xea,
        0x41, 0x41, 0x40, 0xde, 0x5d, 0xae, 0x22, 0x23,
        0xb0, 0x03, 0x61, 0xa3, 0x96, 0x17, 0x7a, 0x9c,
        0xb4, 0x10, 0xff, 0x61, 0xf2, 0x00, 0x15, 0xad
    };
    bedrock_error_t err;

    err = bedrock_sha256((const uint8_t*)"abc", 3, digest);
    if (err != BEDROCK_OK) {
        printf("FAIL: bedrock_sha256 returned error: %s\n", bedrock_error_string(err));
        return 1;
    }

    if (memcmp(digest, expected, BEDROCK_SHA256_DIGEST_SIZE) != 0) {
        printf("FAIL: SHA-256 digest mismatch for 'abc'\n");
        return 1;
    }

    printf("PASS: SHA-256 'abc'\n");
    return 0;
}

static int test_sha256_incremental() {
    bedrock_sha256_ctx ctx;
    uint8_t digest[BEDROCK_SHA256_DIGEST_SIZE];
    uint8_t expected[BEDROCK_SHA256_DIGEST_SIZE] = {
        0xba, 0x78, 0x16, 0xbf, 0x8f, 0x01, 0xcf, 0xea,
        0x41, 0x41, 0x40, 0xde, 0x5d, 0xae, 0x22, 0x23,
        0xb0, 0x03, 0x61, 0xa3, 0x96, 0x17, 0x7a, 0x9c,
        0xb4, 0x10, 0xff, 0x61, 0xf2, 0x00, 0x15, 0xad
    };
    bedrock_error_t err;

    err = bedrock_sha256_init(&ctx);
    if (err != BEDROCK_OK) {
        printf("FAIL: bedrock_sha256_init returned error: %s\n", bedrock_error_string(err));
        return 1;
    }

    err = bedrock_sha256_update(&ctx, (const uint8_t*)"a", 1);
    if (err != BEDROCK_OK) {
        printf("FAIL: bedrock_sha256_update returned error: %s\n", bedrock_error_string(err));
        return 1;
    }

    err = bedrock_sha256_update(&ctx, (const uint8_t*)"bc", 2);
    if (err != BEDROCK_OK) {
        printf("FAIL: bedrock_sha256_update returned error: %s\n", bedrock_error_string(err));
        return 1;
    }

    err = bedrock_sha256_final(&ctx, digest);
    if (err != BEDROCK_OK) {
        printf("FAIL: bedrock_sha256_final returned error: %s\n", bedrock_error_string(err));
        return 1;
    }

    if (memcmp(digest, expected, BEDROCK_SHA256_DIGEST_SIZE) != 0) {
        printf("FAIL: SHA-256 digest mismatch for incremental 'abc'\n");
        return 1;
    }

    printf("PASS: SHA-256 incremental update\n");
    return 0;
}

int main(void) {
    int failures = 0;

    printf("Running SHA-256 tests...\n");
    failures += test_sha256_empty();
    failures += test_sha256_abc();
    failures += test_sha256_incremental();

    if (failures == 0) {
        printf("\nAll tests passed!\n");
        return 0;
    } else {
        printf("\n%d test(s) failed!\n", failures);
        return 1;
    }
}
