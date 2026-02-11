cmake_minimum_required(VERSION 3.16)

project(option_pricer VERSION 1.0 PROJECT_DESCRIPTION "Option Pricing Library" ENABLED_LANGUAGES C CXX)

option(BUILD_TESTS "Build unit tests" ON)
option(BUILD_BENCHMARKS "Build benchmarks" ON)
option(BUILD_SHARED_LIBS "Build shared libraries" ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --- Compiler warnings --- 
if (MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

file(GLOB_RECURSE LIB_SOURCES
    src/*.cpp
    c_api/*.cpp
)

# --- Create target --- 
add_library(option_pricer ${LIB_SOURCES})

target_include_directories(option_pricer
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/c_api
)

target_compile_definitions(option_pricer
    PRIVATE OPTION_PRICER_EXPORTS
)

# Position-independent code (important for shared libs)
set_target_properties(option_pricer PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)

# --- Installation rules --- 
install(TARGETS option_pricer
    EXPORT option_pricer_targets
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    RUNTIME DESTINATION bin
)

install(DIRECTORY include/
    DESTINATION include
)

install(DIRECTORY c_api/
    DESTINATION include
    FILES_MATCHING PATTERN "*.h"
)

# --- Tests --- 
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# --- Benchmarking ---
if(BUILD_BENCHMARKS)
    add_subdirectory(benchmarks)
endif()

# --- Examples --- 
add_subdirectory(examples)