cmake_minimum_required(VERSION 4.1)
project(bd_word_count)
set(CMAKE_CXX_STANDARD 20)

add_executable(bd_word_count src/main.cpp)
target_include_directories(bd_word_count PRIVATE src)

# Google Test
find_package(GTest REQUIRED)

add_executable(tests
        tests/TestWordCount.cpp
)

target_include_directories(tests PRIVATE src)
target_link_libraries(tests GTest::GTest GTest::Main)