cmake_minimum_required(VERSION 3.10)
project(Snake)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(GLEW 2.0 REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package (Eigen3 5.0 REQUIRED)

add_executable(app src/main.cpp)

target_compile_options(app PRIVATE
    $<$<CONFIG:Release>:-O3 -march=native -ffast-math -save-temps=obj>
)

target_include_directories(app PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/include/dev
)

target_link_libraries(app PRIVATE
    GLEW::GLEW
    glfw
    opengl32
    Eigen3::Eigen
)

file(GLOB_RECURSE GAME_RESOURCES
    CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/res/*"
)

set(RESOURCE_STAMP "${CMAKE_BINARY_DIR}/resources.stamp")

add_custom_command(
    OUTPUT ${RESOURCE_STAMP}
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/res
            $<TARGET_FILE_DIR:app>/res
    COMMAND ${CMAKE_COMMAND} -E touch ${RESOURCE_STAMP}
    DEPENDS ${GAME_RESOURCES}
)

add_custom_target(copy_resources ALL
    DEPENDS ${RESOURCE_STAMP}
)