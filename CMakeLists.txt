cmake_minimum_required(VERSION 3.23) 
project(RingBufferIPC)

set(CMAKE_CXX_STANDARD          20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS        OFF)

add_executable(WriteMemory)
add_executable(ReadMemory)
add_executable(DestroyMemory)

target_sources(WriteMemory
  PRIVATE
    write_memory.cpp  
)

target_sources(ReadMemory
  PRIVATE
    read_memory.cpp
)

target_sources(DestroyMemory
  PRIVATE
    destroy_memory.cpp
)

add_library(SharedMemory)

target_sources(SharedMemory
  PRIVATE
    shared_memory.cpp

  PUBLIC
    shared_memory.hpp 
)

add_library(Producer INTERFACE)

target_sources(Producer
    INTERFACE
      producer.hpp
)

add_library(Consumer INTERFACE)

target_sources(Consumer
    INTERFACE
      consumer.hpp
)


target_link_libraries(WriteMemory
  PRIVATE
    Producer
    SharedMemory
)


target_link_libraries(ReadMemory
  PRIVATE
    Consumer
    SharedMemory
)


target_link_libraries(DestroyMemory
 PRIVATE
    SharedMemory
)
