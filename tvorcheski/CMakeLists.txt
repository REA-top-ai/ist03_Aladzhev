cmake_minimum_required(VERSION 3.16)
project(NeonSnake)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

add_executable(NeonSnake
    src/main.cpp
    src/Game.cpp
    src/Snake.cpp
    src/Food.cpp
)

target_link_libraries(NeonSnake PRIVATE sfml-graphics sfml-window sfml-system)

# Копируем шрифт рядом с exe, если он есть
file(GLOB FONT_FILES "${CMAKE_SOURCE_DIR}/resources/*")
if(FONT_FILES)
    file(COPY ${FONT_FILES} DESTINATION ${CMAKE_BINARY_DIR}/resources)
endif()