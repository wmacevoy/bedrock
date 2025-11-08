cmake_minimum_required(VERSION 3.14)
project(bedrock VERSION 0.1.0 LANGUAGES C CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Export compile commands for IDEs
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Options
option(BEDROCK_BUILD_TESTS "Build tests" ON)
option(BEDROCK_BUILD_EXAMPLES "Build examples" ON)

# Platform detection
if(WIN32)
    add_definitions(-DBEDROCK_PLATFORM_WINDOWS)
elseif(APPLE)
    add_definitions(-DBEDROCK_PLATFORM_MACOS)
elseif(UNIX)
    add_definitions(-DBEDROCK_PLATFORM_LINUX)
endif()

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# Add subdirectories
add_subdirectory(src)

if(BEDROCK_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

if(BEDROCK_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
