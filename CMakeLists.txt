cmake_minimum_required(VERSION 3.24)

project(AtherShortcuts
    VERSION 0.1.0
    DESCRIPTION "Global shortcut contracts and service for the Ather platform"
    LANGUAGES CXX
)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
include(CTest)

option(ATHER_SHORTCUTS_BUILD_TESTS "Build Shortcuts tests" ON)
option(ATHER_SHORTCUTS_USE_LOCAL_CORE "Use sibling ather-core source tree when AtherCore is not installed" ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(ATHER_SHORTCUTS_INSTALL_CMAKEDIR "${CMAKE_INSTALL_LIBDIR}/cmake/AtherShortcuts")

find_package(AtherCore QUIET)

if(NOT TARGET Ather::CoreFoundation)
    if(ATHER_SHORTCUTS_USE_LOCAL_CORE AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../ather-core/CMakeLists.txt")
        set(ATHER_CORE_BUILD_TESTS OFF CACHE BOOL "" FORCE)
        set(ATHER_CORE_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
        set(ATHER_CORE_INSTALL_DOCS OFF CACHE BOOL "" FORCE)
        set(ATHER_CORE_INSTALL_SCHEMAS OFF CACHE BOOL "" FORCE)
        add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../ather-core" "${CMAKE_CURRENT_BINARY_DIR}/ather-core" EXCLUDE_FROM_ALL)
    else()
        message(FATAL_ERROR "AtherCore was not found. Install AtherCore or enable ATHER_SHORTCUTS_USE_LOCAL_CORE.")
    endif()
endif()

add_library(AtherShortcuts
    src/ShortcutConflict.cpp
    src/ShortcutContext.cpp
    src/ShortcutDefinition.cpp
    src/ShortcutId.cpp
    src/ShortcutRegistry.cpp
    src/ShortcutService.cpp
    src/ShortcutTrigger.cpp
)

add_library(Ather::Shortcuts ALIAS AtherShortcuts)

target_compile_definitions(AtherShortcuts
    PRIVATE BUILDING_ATHER_SHORTCUTS
)

target_include_directories(AtherShortcuts
    PUBLIC
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
        "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
)

target_link_libraries(AtherShortcuts
    PUBLIC
        Ather::CoreFoundation
)

set_target_properties(AtherShortcuts PROPERTIES
    OUTPUT_NAME AtherShortcuts
    VERSION "${PROJECT_VERSION}"
    SOVERSION "${PROJECT_VERSION_MAJOR}"
    EXPORT_NAME Shortcuts
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN YES
)

install(TARGETS AtherShortcuts
    EXPORT AtherShortcutsTargets
    RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
    LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
    ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
)

install(DIRECTORY include/
    DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
    FILES_MATCHING
        PATTERN "*.hpp"
)

install(EXPORT AtherShortcutsTargets
    NAMESPACE Ather::
    DESTINATION "${ATHER_SHORTCUTS_INSTALL_CMAKEDIR}"
)

write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/AtherShortcutsConfigVersion.cmake"
    VERSION "${PROJECT_VERSION}"
    COMPATIBILITY SameMajorVersion
)

configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/AtherShortcutsConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/AtherShortcutsConfig.cmake"
    INSTALL_DESTINATION "${ATHER_SHORTCUTS_INSTALL_CMAKEDIR}"
)

install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/AtherShortcutsConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/AtherShortcutsConfigVersion.cmake"
    DESTINATION "${ATHER_SHORTCUTS_INSTALL_CMAKEDIR}"
)

if(ATHER_SHORTCUTS_BUILD_TESTS)
    add_subdirectory(tests)
endif()
