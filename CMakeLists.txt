cmake_minimum_required(VERSION 4.3)
project(BudgetUnrealAnnotations)

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_compile_options(-freflection)

add_executable(
    ${PROJECT_NAME}
    #    "main.cpp"
    "ImguiTest.cpp"
)

target_link_libraries(${PROJECT_NAME} PRIVATE stdc++exp)


include(FetchContent)


# Add SDL3
find_package(SDL3 3.4 CONFIG QUIET)
if(SDL3_FOUND)
    message("\n")
    message("SDL3 package found")
else()
    message("\n")
    message("SDL3 package NOT found, using FetchContent to get it")

    if(WIN32)
        FetchContent_Declare(
            SDL3
            URL https://www.libsdl.org/release/SDL3-devel-3.4.0-VC.zip
            DOWNLOAD_NO_PROGRESS ON
            DOWNLOAD_DIR ${CMAKE_BINARY_DIR}/downloads
        )
        FetchContent_MakeAvailable(SDL3)

        list(PREPEND CMAKE_PREFIX_PATH "${sdl3_SOURCE_DIR}")
        find_package(SDL3 CONFIG REQUIRED)

    else()
        FetchContent_Declare(
            SDL3
            GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
            GIT_TAG release-3.4.0
            GIT_SHALLOW TRUE
            GIT_PROGRESS TRUE
        )
        FetchContent_MakeAvailable(SDL3)

    endif()
endif()


# Add imgui
find_package(imgui CONFIG QUIET)
if(imgui_FOUND)
    message("\n")
    message("imgui package found")
else()
    message("\n")
    message("imgui package NOT found, using FetchContent to get it")

    FetchContent_Declare(
        imgui
        GIT_REPOSITORY "https://github.com/ocornut/imgui.git"
        GIT_TAG "v1.92.6"
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
    )
    FetchContent_MakeAvailable(imgui)

    add_library(imgui STATIC
        ${imgui_SOURCE_DIR}/imconfig.h
        ${imgui_SOURCE_DIR}/imgui.cpp
        ${imgui_SOURCE_DIR}/imgui.h
        ${imgui_SOURCE_DIR}/imgui_demo.cpp
        ${imgui_SOURCE_DIR}/imgui_draw.cpp
        ${imgui_SOURCE_DIR}/imgui_internal.h
        ${imgui_SOURCE_DIR}/imgui_tables.cpp
        ${imgui_SOURCE_DIR}/imgui_widgets.cpp
        ${imgui_SOURCE_DIR}/imstb_rectpack.h
        ${imgui_SOURCE_DIR}/imstb_truetype.h
        ${imgui_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp
        ${imgui_SOURCE_DIR}/backends/imgui_impl_sdlrenderer3.cpp
    )

endif()


# Include directories
target_include_directories(imgui PUBLIC
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends
    SDL3::SDL3
)


# Link Libraries
target_link_libraries(imgui PUBLIC
    SDL3::SDL3
)

target_link_libraries(${PROJECT_NAME} PUBLIC
    SDL3::SDL3
    imgui
)


# Build
set(SDL_RUNTIME_DLLS
    SDL3::SDL3
)

if(WIN32)
    add_custom_command(
        TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_RUNTIME_DLLS:${PROJECT_NAME}>
        $<TARGET_FILE_DIR:${PROJECT_NAME}>
        COMMAND_EXPAND_LISTS
        VERBATIM
    )
endif()
