add_executable(ftp_client
    main.cpp
    # client.cpp
)

target_link_libraries(ftp_client
    PRIVATE
        ftp_common
        ftp_warnings
)
