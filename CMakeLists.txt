cmake_minimum_required(VERSION 3.10.0)
project(SOLVER VERSION 0.1.0 LANGUAGES CXX)



# Build settings

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# set(CMAKE_CXX_EXTENSIONS OFF)
# set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
# message(STATUS "C++ compiler: ${CMAKE_CXX_COMPILER}")
# message(STATUS "C++ flags: ${CMAKE_CXX_FLAGS}")
find_package(OpenMP)
find_package(MPI)


# Source files

# Manually list source files to avoid issues with CMake's file(GLOB)
add_executable(SOLVER 
    "src/main.cpp"
    "src/config/config.cpp"
    "src/enums/enums.cpp"
    "src/utility/string_utils.cpp"
)

target_include_directories(SOLVER PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(SOLVER PUBLIC ${MPI_INCLUDE_DIRS})
set_target_properties(SOLVER PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin")

if(OpenMP_CXX_FOUND)
    target_link_libraries(SOLVER PUBLIC OpenMP::OpenMP_CXX)
elseif(OpenMP_C_FOUND)
    target_link_libraries(SOLVER PUBLIC OpenMP::OpenMP_C)
endif()

if(MPI_CXX_FOUND)
    target_include_directories(SOLVER PUBLIC ${MPI_INCLUDE_DIRS})
    target_link_libraries(SOLVER PUBLIC MPI::MPI_CXX)
    target_compile_definitions(SOLVER PUBLIC USE_MPI)
endif()


# Testing configuration

include(CTest)
enable_testing()

# Add test executable
add_executable(SOLVER_TESTS 
    "tests/test_main.cpp"
    "tests/test_config.cpp"
    "tests/test_enums.cpp"
    "tests/test_utility.cpp"
)

target_include_directories(SOLVER_TESTS PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(SOLVER PUBLIC ${MPI_INCLUDE_DIRS})
set_target_properties(SOLVER_TESTS PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin/testing")

if(OpenMP_CXX_FOUND)
    target_link_libraries(SOLVER_TESTS PUBLIC OpenMP::OpenMP_CXX)
elseif(OpenMP_C_FOUND)
    target_link_libraries(SOLVER_TESTS PUBLIC OpenMP::OpenMP_C)
endif()

if(MPI_CXX_FOUND)
    target_include_directories(SOLVER_TESTS PUBLIC ${MPI_INCLUDE_DIRS})
    target_link_libraries(SOLVER_TESTS PUBLIC MPI::MPI_CXX)
    target_compile_definitions(SOLVER_TESTS PUBLIC USE_MPI)
endif()

add_test(NAME SOLVER_TESTS COMMAND SOLVER_TESTS --reporter junit --out ${CMAKE_SOURCE_DIR}/output/testing/test_results.xml)
