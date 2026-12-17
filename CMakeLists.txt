cmake_minimum_required(VERSION 3.16)
project(ClimbCatalog VERSION 0.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(ClimbCatalog
    src/main.cpp
    src/domain/Hold.cpp
    src/domain/Route.cpp
    src/domain/StickFigure.cpp
    src/domain/Step.cpp
    src/storage/RouteStorage.cpp
)

target_include_directories(ClimbCatalog PRIVATE include)
