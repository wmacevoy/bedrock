# Example executables
add_executable(hash_example hash_example.c)
target_link_libraries(hash_example PRIVATE bedrock)

add_executable(random_example random_example.c)
target_link_libraries(random_example PRIVATE bedrock)
