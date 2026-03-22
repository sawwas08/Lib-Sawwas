cmake_minimum_required(VERSION 3.18)
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
endif()

# cpp language
project(libsawwas LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} ${CMAKE_CURRENT_SOURCE_DIR}/cmake)

#find_package(GLFW3 3.4 REQUIRED)

add_executable(libsawwas)
target_link_libraries(libsawwas glfw)
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/dependencies/glfw-3.4")
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/src")

#target_include_directories(libsawwas PRIVATE libs)