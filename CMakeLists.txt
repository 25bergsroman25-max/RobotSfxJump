cmake_minimum_required(VERSION 3.21)
project(RobotJumpSFX)

include(${GEODE_SDK}/cmake/Geode.cmake)

add_geode_mod(RobotJumpSFX
    src/main.cpp
)
