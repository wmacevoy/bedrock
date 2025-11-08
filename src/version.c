#include "bedrock/crypto.h"
#include <string.h>

const char* bedrock_version(void) {
    return "0.1.0";
}

const char* bedrock_error_string(bedrock_error_t error) {
    switch (error) {
        case BEDROCK_OK:
            return "Success";
        case BEDROCK_ERROR_INVALID_PARAM:
            return "Invalid parameter";
        case BEDROCK_ERROR_BUFFER_TOO_SMALL:
            return "Buffer too small";
        case BEDROCK_ERROR_NOT_IMPLEMENTED:
            return "Not implemented";
        default:
            return "Unknown error";
    }
}
