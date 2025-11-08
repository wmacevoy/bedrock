#include "bedrock/crypto.h"
#include <stdio.h>
#include <string.h>

static void print_hex(const uint8_t *data, size_t len) {
    for (size_t i = 0; i < len; i++) {
        printf("%02x", data[i]);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    bedrock_error_t err;
    uint8_t digest[BEDROCK_SHA256_DIGEST_SIZE];
    const char *message;

    printf("Bedrock Crypto Library - Hash Example\n");
    printf("Version: %s\n\n", bedrock_version());

    if (argc > 1) {
        message = argv[1];
    } else {
        message = "Hello, World!";
    }

    printf("Computing SHA-256 hash of: \"%s\"\n", message);

    err = bedrock_sha256((const uint8_t*)message, strlen(message), digest);
    if (err != BEDROCK_OK) {
        fprintf(stderr, "Error: %s\n", bedrock_error_string(err));
        return 1;
    }

    printf("SHA-256: ");
    print_hex(digest, BEDROCK_SHA256_DIGEST_SIZE);

    return 0;
}
