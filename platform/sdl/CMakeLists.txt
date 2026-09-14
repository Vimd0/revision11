cmake_minimum_required(VERSION 3.16)
project(Revision11 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(REV11_SOURCE_DIR "${CMAKE_CURRENT_LIST_DIR}/../../src")
set(REV11_EXTERNAL_DIR "${CMAKE_CURRENT_LIST_DIR}/../../external")

file(GLOB_RECURSE REV11_SOURCES CONFIGURE_DEPENDS "${REV11_SOURCE_DIR}/*.cpp")

add_executable(Revision11 ${REV11_SOURCES})
target_include_directories(Revision11 PRIVATE
    "${REV11_SOURCE_DIR}"
    "${REV11_EXTERNAL_DIR}/include")

if(WIN32)
    target_compile_definitions(Revision11 PRIVATE
        GLEW_STATIC
        NOMINMAX
        WIN32_LEAN_AND_MEAN
        _CRT_SECURE_NO_WARNINGS)
    target_link_directories(Revision11 PRIVATE
        "${REV11_EXTERNAL_DIR}/lib/x64")
    target_link_libraries(Revision11 PRIVATE
        opengl32
        glew32s
        SDL2
        OpenAL32)
else()
    find_package(SDL2 REQUIRED)
    find_package(OpenGL REQUIRED)
    target_link_libraries(Revision11 PRIVATE
        SDL2::SDL2
        OpenGL::GL)
endif()
