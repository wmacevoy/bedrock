#include "bedrock/crypto.h"
#include <stdio.h>
#include <string.h>

static int test_random_basic() {
    uint8_t buffer1[32];
    uint8_t buffer2[32];
    bedrock_error_t err;

    memset(buffer1, 0, sizeof(buffer1));
    memset(buffer2, 0, sizeof(buffer2));

    err = bedrock_random_bytes(buffer1, sizeof(buffer1));
    if (err != BEDROCK_OK) {
        printf("FAIL: bedrock_random_bytes returned error: %s\n", bedrock_error_string(err));
        return 1;
    }

    err = bedrock_random_bytes(buffer2, sizeof(buffer2));
    if (err != BEDROCK_OK) {
        printf("FAIL: bedrock_random_bytes returned error: %s\n", bedrock_error_string(err));
        return 1;
    }

    /* Check that buffers are different (extremely unlikely to be the same) */
    if (memcmp(buffer1, buffer2, sizeof(buffer1)) == 0) {
        printf("FAIL: Random bytes are identical (very unlikely)\n");
        return 1;
    }

    /* Check that buffer is not all zeros */
    int all_zeros = 1;
    for (size_t i = 0; i < sizeof(buffer1); i++) {
        if (buffer1[i] != 0) {
            all_zeros = 0;
            break;
        }
    }
    if (all_zeros) {
        printf("FAIL: Random buffer is all zeros\n");
        return 1;
    }

    printf("PASS: Random bytes generation\n");
    return 0;
}

static int test_random_sizes() {
    uint8_t buffer[256];
    bedrock_error_t err;

    /* Test various sizes */
    size_t sizes[] = {1, 8, 16, 32, 64, 128, 256};
    for (size_t i = 0; i < sizeof(sizes) / sizeof(sizes[0]); i++) {
        err = bedrock_random_bytes(buffer, sizes[i]);
        if (err != BEDROCK_OK) {
            printf("FAIL: bedrock_random_bytes(%zu) returned error: %s\n", 
                   sizes[i], bedrock_error_string(err));
            return 1;
        }
    }

    printf("PASS: Random bytes various sizes\n");
    return 0;
}

int main(void) {
    int failures = 0;

    printf("Running random number generation tests...\n");
    failures += test_random_basic();
    failures += test_random_sizes();

    if (failures == 0) {
        printf("\nAll tests passed!\n");
        return 0;
    } else {
        printf("\n%d test(s) failed!\n", failures);
        return 1;
    }
}
