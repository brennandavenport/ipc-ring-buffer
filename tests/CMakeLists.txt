include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)


add_executable(my_tests test_main.cpp)

target_link_libraries(my_tests 
    PRIVATE 
     GTest::gtest_main
     SharedMemory
)

include(GoogleTest)
gtest_discover_tests(my_tests)  # Auto-discovers all TEST() macros