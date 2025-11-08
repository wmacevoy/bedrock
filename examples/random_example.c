#include "bedrock/crypto.h"
#include <stdio.h>

static void print_hex(const uint8_t *data, size_t len) {
    for (size_t i = 0; i < len; i++) {
        printf("%02x", data[i]);
        if ((i + 1) % 16 == 0) {
            printf("\n");
        } else if ((i + 1) % 8 == 0) {
            printf("  ");
        } else {
            printf(" ");
        }
    }
    if (len % 16 != 0) {
        printf("\n");
    }
}

int main(void) {
    bedrock_error_t err;
    uint8_t random_bytes[32];

    printf("Bedrock Crypto Library - Random Example\n");
    printf("Version: %s\n\n", bedrock_version());

    printf("Generating 32 random bytes:\n");
    err = bedrock_random_bytes(random_bytes, sizeof(random_bytes));
    if (err != BEDROCK_OK) {
        fprintf(stderr, "Error: %s\n", bedrock_error_string(err));
        return 1;
    }

    print_hex(random_bytes, sizeof(random_bytes));

    return 0;
}
