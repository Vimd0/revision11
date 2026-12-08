cmake_minimum_required(VERSION 3.16)
project(Revision11 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(REV11_SOURCE_DIR "${CMAKE_CURRENT_LIST_DIR}/../../src")
set(REV11_EXTERNAL_DIR "${CMAKE_CURRENT_LIST_DIR}/../../external")

file(GLOB_RECURSE REV11_SOURCES CONFIGURE_DEPENDS "${REV11_SOURCE_DIR}/*.cpp")

add_executable(Revision11 ${REV11_SOURCES})
target_include_directories(Revision11 PRIVATE
    "${REV11_SOURCE_DIR}"
    "${REV11_EXTERNAL_DIR}/include")

# GLEW pulls in a lot of Windows headers on the Win32 build, so the vendored
# static lib is used there; on the SDL backends it comes from the system.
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
        OpenAL32
        zlibstatic
        ws2_32
        psapi)
else()
    find_package(SDL2 REQUIRED)
    find_package(OpenGL REQUIRED)

    # zlib ships with every desktop distro; the Windows build uses the vendored
    # static lib instead (see ZipFile.cpp / CompressedStreamTools.cpp).
    find_package(ZLIB REQUIRED)
    find_package(Threads REQUIRED)

    # OpenAL soft: absent on desktops without it, so probe rather than require.
    find_package(OpenAL QUIET)

    # GLEW is cross-platform and required by src/platform/GL.cpp and
    # src/platform/Window.cpp (the multitexture/VBO/occlusion-query entry
    # points resolve through GLEW's function table).
    find_package(GLEW REQUIRED)

    target_link_libraries(Revision11 PRIVATE
        SDL2::SDL2
        OpenGL::GL
        GLEW::GLEW
        ZLIB::ZLIB
        Threads::Threads
        ${CMAKE_DL_LIBS})
    if(OPENAL_FOUND)
        target_link_libraries(Revision11 PRIVATE OpenAL::OpenAL)
    endif()
    if(ANDROID OR EMSCRIPTEN)
        target_link_libraries(Revision11 PRIVATE log)
    endif()
endif()