cmake_minimum_required(VERSION 3.10)       
project(My_AsyncLogger LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF) 

add_library(Logger STATIC
    Logger.cpp
    Logger.h
)

target_include_directories(Logger PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})


if(UNIX AND NOT APPLE)
    target_link_libraries(Logger PRIVATE pthread)
endif()

# = Тестовое приложение =
add_executable(LoggerTest
    test_main.cpp
)

target_link_libraries(LoggerTest PRIVATE Logger)

if(UNIX AND NOT APPLE)
    target_link_libraries(LoggerTest PRIVATE pthread)
endif()

set_target_properties(LoggerTest PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)