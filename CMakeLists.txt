cmake_minimum_required(VERSION 3.20)
project(CppSeniorEngine VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror -O3)
endif()

include_directories(include)

add_executable(CppSeniorEngine src/main.cpp)

find_package(Threads REQUIRED)
target_link_libraries(CppSeniorEngine PRIVATE Threads::Threads)
