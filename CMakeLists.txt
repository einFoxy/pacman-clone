cmake_minimum_required(VERSION 3.28)
project(pacman C)

set(CMAKE_C_STANDARD 23)

file(GLOB SOURCE src/*.c)
add_executable(pacman ${SOURCE})
target_include_directories(pacman PRIVATE include)

#include ncursesw for wide character support
find_package(PkgConfig REQUIRED)
pkg_check_modules(NCURSESW REQUIRED ncursesw)
target_include_directories(pacman PRIVATE ${NCURSESW_INCLUDE_DIRS})
target_link_libraries(pacman PRIVATE ${NCURSESW_LIBRARIES})
