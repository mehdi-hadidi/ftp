cmake_minimum_required(VERSION 3.16)

project(ftp
    VERSION 0.1.0
    DESCRIPTION "FTP server and client (RFC 959 subset)"
    LANGUAGES CXX
)

# C++17 for every target, without compiler extensions (-std=c++17, not gnu++17)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Writes build/compile_commands.json for clangd and other editor tooling
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Default to a Debug build when no build type was given on the command line
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# Optional: treat warnings as errors (cmake -DFTP_WARNINGS_AS_ERRORS=ON ...)
option(FTP_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)

# Warning flags shared by our own targets; each target applies them PRIVATE
add_library(ftp_warnings INTERFACE)
if(MSVC)
    target_compile_options(ftp_warnings INTERFACE /W4)
    if(FTP_WARNINGS_AS_ERRORS)
        target_compile_options(ftp_warnings INTERFACE /WX)
    endif()
else()
    target_compile_options(ftp_warnings INTERFACE -Wall -Wextra -Wpedantic -Wshadow -Wconversion)
    if(FTP_WARNINGS_AS_ERRORS)
        target_compile_options(ftp_warnings INTERFACE -Werror)
    endif()
endif()

# Threads are needed by the server (one thread per session) and maybe the client
find_package(Threads REQUIRED)

add_subdirectory(common)
add_subdirectory(server)
add_subdirectory(client)

# Small test program for trying out code from common/ (main.cpp in the root)
add_executable(playground main.cpp)
target_link_libraries(playground PRIVATE ftp_common ftp_warnings)
