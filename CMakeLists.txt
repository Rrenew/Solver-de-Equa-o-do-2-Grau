cmake_minimum_required(VERSION 3.11)
project(Solver_de_Equacao_2_Grau C)

set(CMAKE_C_STANDARD 99)

# Fetch raylib
include(FetchContent)
FetchContent_Declare(raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 4.5.0
)
FetchContent_MakeAvailable(raylib)

# Criar executável principal
add_executable(solver main.c)
target_link_libraries(solver raylib)
