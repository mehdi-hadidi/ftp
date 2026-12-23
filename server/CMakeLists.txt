add_executable(ftp_server
    main.cpp
    # server.cpp
    # session.cpp
)

target_link_libraries(ftp_server
    PRIVATE
        ftp_common
        ftp_warnings
)
