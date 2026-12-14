cmake_minimum_required(VERSION 3.16)

project(Project_2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Client executable
add_executable(client_app
    client/Client.cpp
)

# Server executable
add_executable(server_app
    server/Server.cpp
)