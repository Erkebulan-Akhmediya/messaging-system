cmake_minimum_required(VERSION 3.20)

project(MessagingSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# socket library
add_library(socket
  src/core/socket/exceptions.cpp
  src/core/socket/wrapper.cpp
  src/core/socket/owner.cpp
  src/core/socket/operator.cpp
  src/core/socket/unique.cpp
  src/core/socket/weak.cpp
)
target_include_directories(socket PUBLIC ${PROJECT_SOURCE_DIR}/include)

# messages library
add_library(messages src/core/messages/messages.cpp)
target_link_libraries(messages PRIVATE socket)
target_include_directories(messages PUBLIC ${PROJECT_SOURCE_DIR}/include)

# events library
add_library(events
  src/core/events/emitter.cpp
  src/core/events/loop.cpp
  src/core/events/dispatcher.cpp
  src/core/events/handler.cpp
)
target_include_directories(events PUBLIC ${PROJECT_SOURCE_DIR}/include)

# threads server executable
add_executable(threads src/server/threads/main.cpp)
target_link_libraries(threads PRIVATE messages socket)

# epoll server executable
add_executable(epoll
  src/server/epoll/main.cpp

  src/server/epoll/epoll.h
  src/server/epoll/epoll.cpp

  src/server/epoll/listener.h
  src/server/epoll/listener.cpp

  src/server/epoll/handlers/event/dispatcher.h
  src/server/epoll/handlers/event/dispatcher.cpp
  src/server/epoll/handlers/event/handlers.h
  src/server/epoll/handlers/event/handlers.cpp

  src/server/epoll/handlers/message/dispatcher.h
  src/server/epoll/handlers/message/dispatcher.cpp
  src/server/epoll/handlers/message/handlers.h
  src/server/epoll/handlers/message/handlers.cpp

  src/server/epoll/server.h
  src/server/epoll/server.cpp
)
target_link_libraries(epoll PRIVATE messages socket events)
target_compile_options(epoll PRIVATE -fsanitize=address -fno-omit-frame-pointer)
target_link_options(epoll PRIVATE -fsanitize=address)
