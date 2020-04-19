cmake_minimum_required(VERSION 2.8)
project(fbv C)

set(CMAKE_C_STANDARD 11)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall")
set(CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS} -O0 -g3")
set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS} -O3")

include_directories(.)

add_executable(fbv
        bmp.c
        fb_display.c
        fbv.h
        gif.c
        jpeg.c
        main.c
        png.c
        transforms.c)

target_link_libraries(fbv gif png jpeg)
