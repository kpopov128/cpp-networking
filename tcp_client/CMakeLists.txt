add_executable(tcp_client
    main.cpp
    TcpClient.h
    TcpClient.cpp
)

target_link_libraries(tcp_client PRIVATE common)
