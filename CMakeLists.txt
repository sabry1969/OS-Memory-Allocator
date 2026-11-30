cmake_minimum_required(VERSION 3.14)
project(OSMemoryAllocator VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# Core modules (added by Issues #2, #3, #4)
set(CORE_SOURCES "")
foreach(src_file
    src/Allocator.cpp
    src/Metrics.cpp
    src/Visualizer.cpp
)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${src_file}")
        list(APPEND CORE_SOURCES "${src_file}")
    endif()
endforeach()

# Main CLI executable (Issue #6)
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp")
    add_executable(memory_allocator src/main.cpp ${CORE_SOURCES})
endif()

# Unit tests executable (Issue #5)
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_main.cpp")
    enable_testing()
    add_executable(run_tests tests/test_main.cpp ${CORE_SOURCES})
    add_test(NAME AllocatorUnitTests COMMAND run_tests)
endif()