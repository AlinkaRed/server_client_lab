cmake_minimum_required(VERSION 3.10)
project(sk_lab)

set(CMAKE_CXX_STANDARD 11)

add_executable(server app/server1.cpp)
target_link_libraries(server pthread rt)

add_executable(client app/client1.cpp)
target_link_libraries(client pthread rt)

set_target_properties(server client PROPERTIES
	RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)


