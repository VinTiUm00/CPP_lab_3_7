cmake_minimum_required(VERSION 3.16)

# Получаем номер сборки из GitHub Actions
set(PATCH_VERSION "1" CACHE INTERNAL "Patch version")
set(PROJECT_VERSION 0.0.${PATCH_VERSION})

project(lab_7 VERSION ${PROJECT_VERSION})

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Поиск необходимых компонентов Boost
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

# Разрешаем неявное приведение boost::filesystem::path к std::string / std::wstring
target_compile_definitions(${PROJECT_NAME} PRIVATE
    BOOST_FILESYSTEM_DEPRECATED
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Boost::filesystem
    Boost::program_options
)

# Установка бинарного файла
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

# Настройки для Linux (.deb)
if(UNIX OR APPLE)
    set(CPACK_DEBIAN_PACKAGE_MAINTAINER "example@example.com")
    # Автоматическое определение зависимостей от системных библиотек Boost
    set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)
    set(CPACK_PACKAGE_FILE_NAME "${PROJECT_NAME}-${PROJECT_VERSION}-Linux")
    set(CPACK_GENERATOR "DEB")
endif()

# Настройки для Windows (.zip)
if(WIN32)
    set(CPACK_PACKAGE_FILE_NAME "${PROJECT_NAME}-${PROJECT_VERSION}-Windows")
    set(CPACK_GENERATOR "ZIP")
endif()

include(CPack)
