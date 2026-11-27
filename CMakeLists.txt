cmake_minimum_required(VERSION 3.20)
project(PhysicsSandbox2D VERSION 1.0.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "Disable raylib examples" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "Disable raylib games" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build raylib static" FORCE)
FetchContent_Declare(raylib
  GIT_REPOSITORY https://github.com/raysan5/raylib.git
  GIT_TAG 5.5
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(raylib)

add_executable(PhysicsSandbox2D main.cpp)
target_link_libraries(PhysicsSandbox2D PRIVATE raylib)
if(MSVC)
  target_compile_options(PhysicsSandbox2D PRIVATE /W4 /permissive-)
else()
  target_compile_options(PhysicsSandbox2D PRIVATE -Wall -Wextra -Wpedantic)
endif()
