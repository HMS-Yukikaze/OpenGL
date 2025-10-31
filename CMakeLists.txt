cmake_minimum_required(VERSION 3.14)

project(OpenGLWork LANGUAGES CXX)

#list(APPEND CMAKE_MODULE_PATH )
include(FetchContent)

#glfw
FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG        3.4
)
FetchContent_MakeAvailable(glfw)

# GLM (header-only math lib)
FetchContent_Declare(
  glm
  GIT_REPOSITORY https://github.com/g-truc/glm.git
  GIT_TAG        1.0.2
)
FetchContent_MakeAvailable(glm)

FetchContent_Declare(
    Assimp
    GIT_REPOSITORY https://github.com/assimp/assimp.git
    GIT_TAG        v6.0.2
)
FetchContent_MakeAvailable(Assimp)

#add head-only glad/gh.h
add_library(glad INTERFACE)

#source file
file(GLOB_RECURSE SRC_FILES
    src/*.cpp
)

target_include_directories(glad INTERFACE $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>)

add_executable(${PROJECT_NAME} main.cpp ${SRC_FILES})

target_link_libraries(${PROJECT_NAME} PRIVATE glfw glad glm assimp)

target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_17)
#target_compile_definitions(${PROJECT_NAME} PRIVATE GLAD_GL_IMPLEMENTATION)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/shaders"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/shaders"
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/texture"
    "$<TARGET_FILE_DIR:${PROJECT_NAME}>/res"
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD    
    COMMAND ${CMAKE_COMMAND} -E copy
        "$<TARGET_FILE:assimp>"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/"
    COMMENT "Copying assimp runtime DLL/SO to executable directory."
)