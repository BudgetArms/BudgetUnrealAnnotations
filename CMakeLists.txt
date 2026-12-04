cmake_minimum_required(VERSION 4.3)


project(BudgetUnrealAnnotations)

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(PROJECT_FOLDER "Game")
set(RESOURCE_FOLDER_NAME "Resources")

message("\nRoot CMakeList")

#add_compile_options(-freflection)

# Steamworks
set(STEAMWORKS_ROOT "${CMAKE_SOURCE_DIR}/3rdParty/steamworks")
set(STEAMWORKS_ENABLED ON)

# Enable Console
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    set(ENABLE_CONSOLE ON)
else()
    set(ENABLE_CONSOLE OFF)
endif()


if(STEAMWORKS_ENABLED AND NOT EMSCRIPTEN AND EXISTS "${STEAMWORKS_ROOT}")
    set(STEAMWORKS_ENABLED ON)
else()
    set(STEAMWORKS_ENABLED OFF)
endif()

