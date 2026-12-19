cmake_minimum_required(VERSION 3.16)

project(calculator LANGUAGES CXX)

add_library(calc_lib STATIC src/calculator.cpp)

target_include_directories(calc_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_compile_features(calc_lib PUBLIC cxx_std_17)

target_compile_options(calc_lib PRIVATE -Wall -Wextra -Wpedantic)

add_executable(calc_app src/main.cpp)

target_compile_options(calc_app PRIVATE -Wall -Wextra -Wpedantic)

target_link_libraries(calc_app PRIVATE calc_lib)

enable_testing()

add_executable(calc_tests tests/test_calc.cpp)
target_link_libraries(calc_tests PRIVATE calc_lib)
target_compile_options(calc_tests PRIVATE -Wall -Wextra -Wpedantic)

add_test(NAME calc_unit_tests COMMAND calc_tests)