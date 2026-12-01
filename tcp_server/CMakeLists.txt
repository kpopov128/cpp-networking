add_executable(tcp_server
    main.cpp
    TcpServer.h
    TcpServer.cpp
    TcpServerEvent.h
    ClientConnection.h
    ClientConnection.cpp
)

target_link_libraries(tcp_server PRIVATE common)
