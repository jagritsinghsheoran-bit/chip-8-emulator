cmake_minimum_required(VERSION 3.24)#set the minimum cmake version
project(chip8 LANGUAGES C CXX)#sets the type of languages to be used, C is there cause of raylib and will also find the complier for the defined languages

#set(NAME value) creates variables starting with CMAKE_ are ones CMAKE reads 

set(CMAKE_CXX_STANDARD 20)            # use C++20
set(CMAKE_CXX_STANDARD_REQUIRED ON)   # error if unsupported, don't fall back
set(CMAKE_CXX_EXTENSIONS OFF)         # -std=c++20, not -std=gnu++20
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # write build/compile_commands.json


include(FetchContent)#basically cmakes version of #include without it the raylib wont be included 

FetchContent_Declare(raylib URL https://github.com/raysan5/raylib/archive/refs/tags/6.2.tar.gz)
FetchContent_MakeAvailable(raylib)



add_executable(chip8 src/main.cpp src/chip8.cpp)

target_link_libraries(chip8 PRIVATE raylib)

if(MSVC)
    target_compile_options(chip8 PRIVATE /W4)
else()
    target_compile_options(chip8 PRIVATE -Wall -Wextra -Wpedantic)
endif()

