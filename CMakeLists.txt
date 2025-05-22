cmake_minimum_required(VERSION 3.16)
project(threadsIndexingAndSearchProject C)

set(CMAKE_C_STANDARD 11)

# Dodaj ovo da bi podrazumevano bio Debug build ako nije postavljeno
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

file(GLOB SOURCES "src/*.c")
add_executable(hw4-Devilbull ${SOURCES})

target_link_libraries(hw4-Devilbull PRIVATE m pthread)
