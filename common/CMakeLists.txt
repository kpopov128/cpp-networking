add_library(common STATIC
    Socket.h
    Socket.cpp
    SocketPlatform.h
    NetworkRuntime.h

    tcp/TcpSocket.h
    tcp/TcpSocket.cpp
    tcp/MessageProtocol.h
    tcp/MessageProtocol.cpp

    udp/UdpSocket.h
    udp/UdpSocket.cpp

    utils/Thread.h
    utils/Thread.cpp
    utils/ShutdownHandler.h
)

target_include_directories(common PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/tcp"
    "${CMAKE_CURRENT_SOURCE_DIR}/udp"
    "${CMAKE_CURRENT_SOURCE_DIR}/utils"
)

find_package(Threads REQUIRED)
target_link_libraries(common PUBLIC Threads::Threads)

if(WIN32)
    target_sources(common PRIVATE
        NetworkRuntimeWindows.cpp
        utils/ShutdownHandlerWindows.cpp
    )

    target_link_libraries(common PUBLIC ws2_32)

elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    target_sources(common PRIVATE
        NetworkRuntimeLinux.cpp
        utils/ShutdownHandlerLinux.cpp
    )

else()
    message(FATAL_ERROR "Unsupported operating system")
endif()
