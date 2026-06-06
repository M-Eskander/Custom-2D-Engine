cmake_minimum_required(VERSION 4.1)
project(Trying_to_make_smth)

set(CMAKE_CXX_STANDARD 20)

find_package(SFML 3.1 COMPONENTS Graphics Window System REQUIRED)

add_executable(Trying_to_make_smth main.cpp
        GameEngine.h
        Player.cpp
        Player.h
        GameObject.h
)
target_link_libraries(Trying_to_make_smth sfml-graphics sfml-window sfml-system)
