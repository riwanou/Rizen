cmake_minimum_required(VERSION 3.18)

# set project
project(app)

# basic info
message(STATUS "CMAKE_BINARY_DIR: " ${CMAKE_BINARY_DIR})
message(STATUS "CMAKE_SOURCE_DIR: " ${CMAKE_SOURCE_DIR})
message(STATUS "CMAKE_COMMAND: " ${CMAKE_COMMAND})
message(STATUS "CMAKE_VERSION: " ${CMAKE_VERSION})
message(STATUS "CMAKE_C_COMPILER: " ${CMAKE_C_COMPILER})
message(STATUS "CMAKE_PROJECT_NAME: " ${CMAKE_PROJECT_NAME})
message(STATUS "CMAKE_FINDCMAKE: " ${CMAKE_SOURCE_DIR}/CMAKE)

# set cmake vars
set(CMAKE_CXX_STANDARD 17)
add_definitions(-DGLM_ENABLE_EXPERIMENTAL)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} "${CMAKE_SOURCE_DIR}/CMAKE")

# download entt, imgui and stb_image in extern/ the first time
set(EXTERN ${CMAKE_SOURCE_DIR}/extern)
if (NOT EXISTS ${EXTERN}/stb_image.h)
    file(DOWNLOAD https://github.com/skypjack/entt/archive/refs/tags/v3.7.1.tar.gz ${CMAKE_BINARY_DIR}/entt.tar.gz)
    file(DOWNLOAD https://github.com/ocornut/imgui/archive/refs/tags/v1.79.tar.gz ${CMAKE_BINARY_DIR}/imgui.tar.gz)
    file(ARCHIVE_EXTRACT INPUT ${CMAKE_BINARY_DIR}/entt.tar.gz DESTINATION ${CMAKE_BINARY_DIR})
    file(ARCHIVE_EXTRACT INPUT ${CMAKE_BINARY_DIR}/imgui.tar.gz DESTINATION ${CMAKE_BINARY_DIR})
    file(COPY ${CMAKE_BINARY_DIR}/entt-3.7.1/src/entt DESTINATION ${EXTERN})
    file(GLOB IMGUI_FILES ${CMAKE_BINARY_DIR}/imgui-1.79/*.* ${CMAKE_BINARY_DIR}/imgui-1.79/examples/imgui_impl_opengl3.* ${CMAKE_BINARY_DIR}/imgui-1.79/examples/imgui_impl_sdl.*)
    file(COPY ${IMGUI_FILES} DESTINATION ${EXTERN}/imgui)
    file(DOWNLOAD https://raw.githubusercontent.com/nothings/stb/0224a44a10564a214595797b4c88323f79a5f934/stb_image.h ${EXTERN}/stb_image.h)
endif()

# source files
set(SOURCE_FILES 
    main.cpp
    zgame/component/transform_comp.cpp
    zgame/system/render_system.cpp
    zgame/system/move_system.cpp
    zgame/system/input_move_system.cpp
    zgame/system/bounce_system.cpp
    zgame/game/main_game.cpp
    zgame/game/main_scene.cpp
    zgame/game/day_manager.cpp
    zgame/game/camera_control.cpp
    zgame/game/shadow_map.cpp
)

message("")
message(STATUS "SOURCE entry point : " ${SOURCE_FILES})

# imgui files
set(IMGUI_SOURCE_FILES
    ../extern/imgui/imgui_draw.cpp
    ../extern/imgui/imgui.cpp
    ../extern/imgui/imgui_impl_opengl3.cpp
    ../extern/imgui/imgui_impl_sdl.cpp
    ../extern/imgui/imgui_widgets.cpp
    ../extern/imgui/imgui_demo.cpp
)

# rizen files
set(RIZEN_SOURCE_FILES
    ../rizen/utils/rizen_time.cpp
    ../rizen/utils/rizen_math.cpp
    ../rizen/app/app.cpp
    ../rizen/app/input.cpp
    ../rizen/app/ressource_manager.cpp
    ../rizen/opengl/opengl_2d.cpp
    ../rizen/opengl/shader.cpp
    ../rizen/opengl/texture.cpp
    ../rizen/opengl/camera.cpp
    ../rizen/opengl/model.cpp
    ../rizen/opengl/renderer.cpp
    ../rizen/world/map.cpp
    ../rizen/world/skybox.cpp
)

add_library(imgui STATIC ${IMGUI_SOURCE_FILES})
add_library(rizen STATIC ${RIZEN_SOURCE_FILES})

message(STATUS "LIBRARY RIZEN ADDED: " ${RIZEN_SOURCE_FILES})

# executable
add_executable(${CMAKE_PROJECT_NAME} ${SOURCE_FILES})

# # find sdl
find_package(SDL2 REQUIRED)
message("")
message(STATUS "FINDING SDL2")
if (${SDL2_FOUND})
    message(STATUS "SDL2_FOUND: " ${SDL2_FOUND})
    message(STATUS "SDL2_INCLUDE_DIRS: " ${SDL2_INCLUDE_DIRS})
    message(STATUS "SDL2_LIBRARIES: " ${SDL2_LIBRARIES})
else()
    message(STATUS "SDL2_FOUND: " ${SDL2_FOUND})
    message(FATAL_ERROR "SDL2 NOT FOUND")
endif()

# # find opengl
find_package(OpenGL REQUIRED)
message("")
message(STATUS "FINDING OPENGL")
if (${OPENGL_FOUND})
    message(STATUS "OPENGL_FOUND: " ${OPENGL_FOUND})
    message(STATUS "OPENGL_INCLUDE_DIR: " ${OPENGL_INCLUDE_DIR})
    message(STATUS "OPENGL_LIBRARY: " ${OPENGL_LIBRARY})
else()
    message(STATUS "OPENGL_FOUND: " ${OPENGL_FOUND})
    message(FATAL_ERROR "OPENGL NOT FOUND")
endif()

# find glew
find_package(GLEW 2.0 REQUIRED)
message("")
message(STATUS "FINDING GLEW")
if (${GLEW_FOUND})
    message(STATUS "GLEW_FOUND: " ${GLEW_FOUND})
    message(STATUS "GLEW_INCLUDE_DIRS: " ${GLEW_INCLUDE_DIRS})
    message(STATUS "GLEW_LIBRARIES: " ${GLEW_LIBRARIES})
else()
    message(STATUS "GLEW_FOUND: " ${GLEW_FOUND})
    message(FATAL_ERROR "GLEW NOT FOUND")
endif()

# find glm
find_package(GLM REQUIRED)
message("")
message(STATUS "FINDING GLM")
if (${GLM_FOUND})
    message(STATUS "GLM_FOUND: " ${GLM_FOUND})
    message(STATUS "GLM_INCLUDE_DIRS: " ${GLM_INCLUDE_DIRS})
else()
    message(STATUS "GLM_FOUND: " ${GLM_FOUND})
    message(FATAL_ERROR "GLM NOT FOUND")
endif()

# include and link
message("")
include_directories(${SDL2_INCLUDE_DIRS} ${OPENGL_INCLUDE_DIR} ${GLEW_INCLUDE_DIRS} ${GLM_INCLUDE_DIRS})
target_link_libraries(${PROJECT_NAME} ${SDL2_LIBRARIES} ${OPENGL_LIBRARY} ${GLEW_LIBRARIES} rizen imgui)