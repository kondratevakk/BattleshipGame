cmake_minimum_required(VERSION 3.10) 

project(BattleshipGame)  

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

set(SOURCES
    main.cpp
    BattleshipGame.cpp
)

set(HEADERS
    BattleshipGame.h
)

add_executable(BattleshipGame ${SOURCES} ${HEADERS})

