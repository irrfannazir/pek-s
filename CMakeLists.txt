cmake_minimum_required(VERSION 3.10)
project(PekDeckProject C)

set(CMAKE_C_STANDARD 11)
if(MSVC)
    # Windows/MSVC specific flags
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} /W4")
else()
    # Linux/macOS/GCC/Clang specific flags
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra")
endif()

include_directories(include)

# Find threading library
find_package(Threads REQUIRED)


set(NET_SRC src/net/socket.c src/net/io.c src/net/event_loop.c)
set(PROTO_SRC src/protocol/parser.c src/protocol/commands.c)
set(THREAD_SRC src/thread/pool.c src/thread/sync.c)
set(PLUGIN_SRC src/plugin/loader.c)

# This forces the .exe files to the root of your project
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_SOURCE_DIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_SOURCE_DIR})

#  (peks)
add_executable(peks src/server.c ${NET_SRC} ${PROTO_SRC} ${THREAD_SRC} ${PLUGIN_SRC})
target_link_libraries(peks PRIVATE Threads::Threads ${CMAKE_DL_LIBS})

#  (pek)
add_executable(pek src/client.c ${NET_SRC} ${PROTO_SRC})
target_link_libraries(pek PRIVATE Threads::Threads)