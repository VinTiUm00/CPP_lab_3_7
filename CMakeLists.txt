cmake_minimum_required(VERSION 3.16)

set(PROJECT_VERSION 1.0.0)
project(lab_7 VERSION ${PROJECT_VERSION})

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Boost REQUIRED COMPONENTS
    filesystem
    program_options
)

set(SRC_FILES
    main.cpp
    src/options.cpp
    src/scanner.cpp
    src/hasher.cpp
    src/duplicate_finder.cpp
)

add_executable(${PROJECT_NAME} ${SRC_FILES})

target_include_directories(${PROJECT_NAME} PRIVATE headers)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Boost::filesystem
    Boost::program_options
)