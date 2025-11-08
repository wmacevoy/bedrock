# Test executables
set(TEST_SOURCES
    test_sha256.c
    test_random.c
)

foreach(test_source ${TEST_SOURCES})
    get_filename_component(test_name ${test_source} NAME_WE)
    add_executable(${test_name} ${test_source})
    target_link_libraries(${test_name} PRIVATE bedrock)
    add_test(NAME ${test_name} COMMAND ${test_name})
endforeach()
