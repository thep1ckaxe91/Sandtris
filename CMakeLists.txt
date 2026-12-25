cmake_minimum_required(VERSION 3.24)

project(Sandtris VERSION 0.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(GTest REQUIRED)
find_package(libsdlgame REQUIRED)

enable_testing()

# Sanitizer configuration for Lab builds
if(CMAKE_BUILD_TYPE STREQUAL "Debug" OR CMAKE_BUILD_TYPE STREQUAL "RelWithDebInfo")
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
endif()

file(GLOB_RECURSE CORE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)
list(REMOVE_ITEM CORE_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp")

add_library(sandtris_core STATIC ${CORE_SOURCES})

# The "Gauntlet" - Strict warnings for high-performance systems
target_compile_options(sandtris_core PRIVATE
    -Wall
    -Wextra
    -Wshadow
    -Wpedantic
    # -Werror
)

target_link_libraries(sandtris_core PUBLIC libsdlgame::libsdlgame)

target_include_directories(sandtris_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

add_executable(Sandtris src/main.cpp)

target_compile_options(Sandtris PRIVATE
    -Wall
    -Wextra
    -Wshadow
    -Wpedantic
    # -Werror
)

target_link_libraries(Sandtris PRIVATE sandtris_core)

add_custom_command(TARGET Sandtris POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:Sandtris>/assets
    COMMENT "Copying assets..."
)

add_subdirectory(tests)
