cmake_minimum_required(VERSION 3.16)

# Версия проекта берется из -DPATCH_VERSION (из GitHub Actions), по умолчанию 1
set(PATCH_VERSION "1" CACHE INTERNAL "Patch version")
set(PROJECT_VERSION 0.0.${PATCH_VERSION})

project(lab_7 VERSION ${PROJECT_VERSION})

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Поиск библиотек Boost
find_package(Boost REQUIRED COMPONENTS
    filesystem
    program_options
)

# Для Windows создаем пропатченную копию duplicate_finder.cpp в папке build/,
# не меняя исходный файл в репозитории
set(DUP_FINDER_SRC src/duplicate_finder.cpp)
if(WIN32)
    file(READ "${CMAKE_CURRENT_SOURCE_DIR}/src/duplicate_finder.cpp" DUP_CONTENT)
    string(PREPEND DUP_CONTENT "#include <boost/filesystem/fstream.hpp>\n")
    string(REPLACE "std::ifstream" "boost::filesystem::ifstream" DUP_CONTENT "${DUP_CONTENT}")
    file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/duplicate_finder_win.cpp" "${DUP_CONTENT}")
    set(DUP_FINDER_SRC "${CMAKE_CURRENT_BINARY_DIR}/duplicate_finder_win.cpp")
endif()

set(SRC_FILES
    main.cpp
    src/options.cpp
    src/scanner.cpp
    src/hasher.cpp
    ${DUP_FINDER_SRC}
)

add_executable(${PROJECT_NAME} ${SRC_FILES})

target_include_directories(${PROJECT_NAME} PRIVATE headers)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Boost::headers
    Boost::filesystem
    Boost::program_options
)

# Установка (необходима для работы CPack)
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION bin
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
)

# Настройка CPack
set(CPACK_PACKAGE_NAME ${PROJECT_NAME})
set(CPACK_PACKAGE_VERSION_MAJOR "${PROJECT_VERSION_MAJOR}")
set(CPACK_PACKAGE_VERSION_MINOR "${PROJECT_VERSION_MINOR}")
set(CPACK_PACKAGE_VERSION_PATCH "${PROJECT_VERSION_PATCH}")
set(CPACK_PACKAGE_CONTACT "example@example.com")

# Настройки пакета для Linux (.deb)
if(UNIX OR APPLE)
    set(CPACK_DEBIAN_PACKAGE_MAINTAINER "example@example.com")
    set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)
    set(CPACK_PACKAGE_FILE_NAME "${PROJECT_NAME}-${PROJECT_VERSION}-Linux")
    set(CPACK_GENERATOR "DEB")
endif()

# Настройки пакета для Windows (.zip)
if(WIN32)
    set(CPACK_PACKAGE_FILE_NAME "${PROJECT_NAME}-${PROJECT_VERSION}-Windows")
    set(CPACK_GENERATOR "ZIP")
endif()

include(CPack)
