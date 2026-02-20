add_executable(WriteMemory   write_memory.cpp)
add_executable(ReadMemory    read_memory.cpp)
add_executable(DestroyMemory destroy_memory.cpp)

target_link_libraries(WriteMemory   PRIVATE SharedMemory)
target_link_libraries(ReadMemory    PRIVATE SharedMemory)
target_link_libraries(DestroyMemory PRIVATE SharedMemory)