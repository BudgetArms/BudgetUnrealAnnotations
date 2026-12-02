cmake_minimum_required(VERSION 4.3)
project(BudgetUnrealAnnotations)

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_compile_options(-freflection)

add_executable(
    ${PROJECT_NAME}
    "main.cpp"
    "Player.cpp"
)

target_link_libraries(${PROJECT_NAME} PRIVATE stdc++exp)