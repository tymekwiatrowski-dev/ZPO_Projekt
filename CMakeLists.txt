cmake_minimum_required(VERSION 3.16)
project(ClimbCatalog VERSION 0.3.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(domain_lib
    src/domain/Hold.cpp
    src/domain/Route.cpp
    src/domain/StickFigure.cpp
    src/domain/Step.cpp
    src/storage/RouteStorage.cpp
)
target_include_directories(domain_lib PUBLIC include)

add_executable(ClimbCatalog src/main.cpp)
target_link_libraries(ClimbCatalog PRIVATE domain_lib)

include(FetchContent)
FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.5.4
)
FetchContent_MakeAvailable(Catch2)

include(CTest)
if(BUILD_TESTING)
    add_executable(ClimbCatalogTests
        tests/test_domain.cpp
    )
    target_link_libraries(ClimbCatalogTests PRIVATE domain_lib Catch2::Catch2WithMain)
    include(Catch)
    catch_discover_tests(ClimbCatalogTests)
endif()
