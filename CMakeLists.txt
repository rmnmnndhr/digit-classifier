cmake_minimum_required(VERSION 3.16)
project(app)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


# Add SDL3 and SDL_Image
add_subdirectory(dependencies/SDL3 EXCLUDE_FROM_ALL)
add_subdirectory(dependencies/SDL3_image EXCLUDE_FROM_ALL)


set(IMGUI_SRC
    dependencies/imgui/imgui.cpp
    dependencies/imgui/imgui_draw.cpp
    dependencies/imgui/imgui_tables.cpp
    dependencies/imgui/imgui_widgets.cpp
    dependencies/imgui/imgui_impl_sdl3.cpp
    dependencies/imgui/imgui_impl_opengl3.cpp
    dependencies/imgui/imgui_impl_sdlrenderer3.cpp
)

add_library(imgui STATIC ${IMGUI_SRC})

target_include_directories(imgui PUBLIC 
    dependencies/imgui
)

target_link_libraries(imgui PUBLIC SDL3::SDL3)


# ---- Source Files ----
file(GLOB_RECURSE SRC_FILES
    ${CMAKE_SOURCE_DIR}/src/*.cpp
)

set(IMPLOT_SRC
    dependencies/implot/implot.cpp
    dependencies/implot/implot_demo.cpp
    dependencies/implot/implot_items.cpp
)

add_library(implot STATIC ${IMPLOT_SRC})

target_link_libraries(implot PUBLIC imgui)


# ---- Create Executable ----
add_executable(${PROJECT_NAME}
    ${SRC_FILES}
)


# ---- Include Directories ----
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/dependencies
)

# ---- Link Libraries ----
target_link_libraries(${PROJECT_NAME}
    PRIVATE
        SDL3::SDL3
        SDL3_image::SDL3_image
        imgui
        implot
)

# ---- Copy assets ----
set(ASSETS_SRC_DIR "${CMAKE_SOURCE_DIR}/assets")
set(ASSETS_DST_DIR "${CMAKE_BINARY_DIR}/assets")

add_custom_command(
    TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${ASSETS_SRC_DIR} ${ASSETS_DST_DIR}
    COMMENT "Copying assets to build directory"
)
