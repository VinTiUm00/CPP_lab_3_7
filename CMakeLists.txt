cmake_minimum_required(VERSION 3.16)

# Версия: -DPATCH_VERSION=<run_number> из GitHub Actions, по умолчанию 1
set(PATCH_VERSION "1" CACHE INTERNAL "Patch version")
set(PROJECT_VERSION 0.0.${PATCH_VERSION})

project(lab_7 VERSION ${PROJECT_VERSION})

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Boost из vcpkg (триплет x64-windows-static) собран со статическим CRT (/MT).
# Проект обязан использовать тот же runtime, иначе LNK2038 / LNK2005 / LNK1169.
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

find_package(Boost REQUIRED COMPONENTS filesystem program_options)

add_executable(${PROJECT_NAME}
    main.cpp
    src/options.cpp
    src/scanner.cpp
    src/hasher.cpp
    src/duplicate_finder.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE headers)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Boost::filesystem
    Boost::program_options
)

# Линкуем Boost только через CMake-таргеты, без auto-link #pragma.
if(MSVC)
    target_compile_definitions(${PROJECT_NAME} PRIVATE BOOST_ALL_NO_LIB)
endif()

install(TARGETS ${PROJECT_NAME} RUNTIME DESTINATION bin)

# CPack: .deb для Linux (Windows-zip делает сам workflow через Compress-Archive)
if(UNIX)
    set(CPACK_GENERATOR DEB)
    set(CPACK_PACKAGE_NAME ${PROJECT_NAME})
    set(CPACK_PACKAGE_VERSION_MAJOR ${PROJECT_VERSION_MAJOR})
    set(CPACK_PACKAGE_VERSION_MINOR ${PROJECT_VERSION_MINOR})
    set(CPACK_PACKAGE_VERSION_PATCH ${PROJECT_VERSION_PATCH})
    set(CPACK_PACKAGE_CONTACT "example@example.com")
    set(CPACK_DEBIAN_PACKAGE_MAINTAINER "example@example.com")
    set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)
    set(CPACK_PACKAGE_FILE_NAME "${PROJECT_NAME}-${PROJECT_VERSION}-Linux")
    include(CPack)
endif()