# Add source files
set(BEDROCK_SOURCES
    crypto.c
    sha256.c
    random.c
    version.c
)

# Create library
add_library(bedrock STATIC ${BEDROCK_SOURCES})

# Link platform-specific libraries
if(WIN32)
    target_link_libraries(bedrock PRIVATE bcrypt)
endif()

# Set include directories
target_include_directories(bedrock PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../include
)

# Installation
install(TARGETS bedrock
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
)

install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/../include/bedrock
    DESTINATION include
)
