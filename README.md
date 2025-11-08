# Bedrock Crypto Library

A lightweight, cross-platform cryptographic library written in C.

## Features

- **SHA-256 Hashing**: Secure hashing algorithm implementation
- **Random Number Generation**: Cryptographically secure random bytes
- **Cross-Platform**: Supports Windows, Linux, and macOS
- **Zero Dependencies**: Pure C implementation with minimal system dependencies
- **Easy Integration**: Simple C API with clear error handling

## Building

### Prerequisites

- CMake 3.14 or higher
- C compiler (GCC, Clang, or MSVC)
- C++ compiler (for C++17 support)

### Build Instructions

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

### Build Options

- `BEDROCK_BUILD_TESTS`: Build test suite (default: ON)
- `BEDROCK_BUILD_EXAMPLES`: Build example programs (default: ON)

Example:
```bash
cmake -DBEDROCK_BUILD_TESTS=OFF -DBEDROCK_BUILD_EXAMPLES=ON ..
```

## Running Tests

After building:

```bash
cd build
ctest
```

Or run individual tests:
```bash
./tests/test_sha256
./tests/test_random
```

## Examples

### SHA-256 Hashing

```c
#include "bedrock/crypto.h"

uint8_t digest[BEDROCK_SHA256_DIGEST_SIZE];
const char *message = "Hello, World!";

bedrock_error_t err = bedrock_sha256(
    (const uint8_t*)message, 
    strlen(message), 
    digest
);

if (err == BEDROCK_OK) {
    // Use digest
}
```

### Random Number Generation

```c
#include "bedrock/crypto.h"

uint8_t random_bytes[32];
bedrock_error_t err = bedrock_random_bytes(random_bytes, 32);

if (err == BEDROCK_OK) {
    // Use random_bytes
}
```

### Running Example Programs

```bash
# Hash example
./examples/hash_example "Hello, World!"

# Random number generation
./examples/random_example
```

## API Reference

### Error Handling

All functions return `bedrock_error_t`:
- `BEDROCK_OK`: Success
- `BEDROCK_ERROR_INVALID_PARAM`: Invalid parameter
- `BEDROCK_ERROR_BUFFER_TOO_SMALL`: Buffer too small
- `BEDROCK_ERROR_NOT_IMPLEMENTED`: Feature not implemented

Get error description:
```c
const char* bedrock_error_string(bedrock_error_t error);
```

### SHA-256 Functions

#### One-shot hashing
```c
bedrock_error_t bedrock_sha256(
    const uint8_t *data, 
    size_t len, 
    uint8_t digest[BEDROCK_SHA256_DIGEST_SIZE]
);
```

#### Incremental hashing
```c
bedrock_sha256_ctx ctx;
bedrock_sha256_init(&ctx);
bedrock_sha256_update(&ctx, data1, len1);
bedrock_sha256_update(&ctx, data2, len2);
bedrock_sha256_final(&ctx, digest);
```

### Random Number Generation

```c
bedrock_error_t bedrock_random_bytes(uint8_t *buffer, size_t len);
```

Generates cryptographically secure random bytes using:
- Windows: BCryptGenRandom
- Linux/macOS: /dev/urandom

### Utility Functions

```c
const char* bedrock_version(void);  // Get library version
```

## Platform Support

| Platform | Status | RNG Source |
|----------|--------|------------|
| Linux    | ✅     | /dev/urandom |
| macOS    | ✅     | /dev/urandom |
| Windows  | ✅     | BCryptGenRandom |

## License

MIT License - See [LICENSE](LICENSE) for details.

## Contributing

Contributions are welcome! Please ensure:
1. Code follows the existing style
2. Tests pass (`ctest`)
3. New features include tests
4. Documentation is updated

## Security

For security vulnerabilities, please contact the maintainers directly rather than opening a public issue.