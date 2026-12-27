cmake_minimum_required(VERSION 3.5)
project(translator CXX)

set(CMAKE_CXX_STANDARD 14)
add_definitions(-DGTEST_HAS_TR1_TUPLE=0)
if(MSVC)
  add_compile_options(/utf-8)
endif()

include_directories(include gtest)
find_package(Threads)

add_executable(sample_translator samples/sample_translator.cpp)

file(GLOB tests test/*.cpp)
add_executable(test_translator ${tests} gtest/gtest-all.cc)
target_link_libraries(test_translator ${CMAKE_THREAD_LIBS_INIT})
