cmake_minimum_required(VERSION 3.28)
project(threadsIndexingAndSearchProject C)

set(CMAKE_C_STANDARD 11)

file(GLOB SOURCES "*.c")
add_executable(hw4-Devilbull ${SOURCES})

target_link_libraries(hw4-Devilbull PRIVATE m pthread)
