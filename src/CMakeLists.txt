add_library(SharedMemory)

target_sources(SharedMemory
  PRIVATE
    shared_memory.cpp
)

target_include_directories(SharedMemory
  PUBLIC
    ${PROJECT_SOURCE_DIR}/includes
)