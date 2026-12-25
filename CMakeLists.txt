cmake_minimum_required(VERSION 3.20)

project(DevFlow
    VERSION 0.1.0
    DESCRIPTION "A lightweight developer productivity command-line toolkit"
    LANGUAGES CXX
)

include(CTest)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(devflow_core
    src/doctor.cpp
)

target_include_directories(devflow_core
    PUBLIC ${PROJECT_SOURCE_DIR}/include
)

if(MSVC)
    target_compile_options(devflow_core PRIVATE /W4 /permissive-)
else()
    target_compile_options(devflow_core PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wshadow)
endif()

add_executable(devflow src/main.cpp)
target_link_libraries(devflow PRIVATE devflow_core)

if(BUILD_TESTING)
    add_executable(devflow_tests tests/test_doctor.cpp)
    target_link_libraries(devflow_tests PRIVATE devflow_core)
    add_test(NAME devflow_tests COMMAND devflow_tests)
endif()

install(TARGETS devflow RUNTIME DESTINATION bin)
