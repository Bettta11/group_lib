cmake_minimum_required(VERSION 3.15)
project(MyProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Boost 1.75 REQUIRED CONFIG)

add_library(group_lib
  src/permutation.cpp
  src/schreier-sims-builder.cpp
  src/stabilizer-chain.cpp
  src/group.cpp
  src/group-element.cpp
)

target_include_directories(group_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(group_lib PUBLIC Boost::headers)

add_executable(play main.cpp)

target_link_libraries(play PRIVATE group_lib)

option(BUILD_TESTING "Build group_lib tests" OFF)
include(CTest)

if(BUILD_TESTING)
  find_package(GTest CONFIG REQUIRED)

  add_executable(group_lib_tests test/permutation_test.cpp test/group_test.cpp)
  target_link_libraries(group_lib_tests PRIVATE group_lib GTest::gtest_main)

  include(GoogleTest)
  gtest_discover_tests(group_lib_tests)
endif()
