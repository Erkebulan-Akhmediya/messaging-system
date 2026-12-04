cmake_minimum_required(VERSION 3.20)

project(MessagingSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# socket library
add_library(socket src/core/socket.cpp)
target_include_directories(socket PUBLIC ${PROJECT_SOURCE_DIR}/include)

# server executable
add_executable(server src/server/main.cpp)
target_link_libraries(server PRIVATE socket)

# client executable
add_executable(client src/client/main.cpp)
target_link_libraries(client PRIVATE socket)
