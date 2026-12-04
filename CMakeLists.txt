cmake_minimum_required(VERSION 3.15)

project(CppNetworkingLab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/build/bin")

add_subdirectory(common)
add_subdirectory(tcp_server)
add_subdirectory(tcp_client)
add_subdirectory(udp_sender)
add_subdirectory(udp_receiver)
add_subdirectory(multicast_sender)
add_subdirectory(multicast_receiver)
add_subdirectory(broadcast_sender)
add_subdirectory(broadcast_receiver)
