# Shared code used by both the server and the client
add_library(ftp_common STATIC)

# List every .cpp of the library here, one per line
target_sources(ftp_common
    PRIVATE
        src/socket.cpp
        src/line_channel.cpp
        src/command.cpp
        src/util.cpp
)

# header/ is PUBLIC: ftp_common and anything that links it (server, client) can include it.
# src/ is PRIVATE: only ftp_common's own .cpp files see it.
target_include_directories(ftp_common
    PUBLIC  ${CMAKE_CURRENT_SOURCE_DIR}/header
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_compile_features(ftp_common PUBLIC cxx_std_17)

target_link_libraries(ftp_common
    PUBLIC  Threads::Threads
    PRIVATE ftp_warnings
)
