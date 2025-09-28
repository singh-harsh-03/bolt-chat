cmake_minimum_required(VERSION 3.15)
project(bolt-chat LANGUAGES CXX)

# Require C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Boost (needs asio, system, thread, etc.)
find_package(Boost REQUIRED COMPONENTS system)

# Add include directories
include_directories(${Boost_INCLUDE_DIRS} include)

# Source files
set(SOURCES
    src/main.cpp
    src/webSocketServer.cpp
    src/clientSession.cpp
    src/message_router.cpp
    src/chatRoom.cpp
)

# Create executable
add_executable(bolt-chat ${SOURCES})

# Link libraries
target_link_libraries(bolt-chat PRIVATE Boost::system pthread)
