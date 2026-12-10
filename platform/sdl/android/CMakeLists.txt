cmake_minimum_required(VERSION 3.22)
project(Revision11 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(REV11_ROOT "${CMAKE_CURRENT_LIST_DIR}/../../..")
set(REV11_SOURCE_DIR "${REV11_ROOT}/src")
set(REV11_EXTERNAL_DIR "${REV11_ROOT}/external")
set(REV11_ANDROID_DIR "${CMAKE_CURRENT_LIST_DIR}")

# ---------------------------------------------------------------------------
# SDL2 for Android. The Java host classes in app/src/main/java/org/libsdl/app
# come from the same release (2.32.10), so keep this URL in sync when bumping.
# Set -DREV11_SDL2_DIR=<source tree> to use a local checkout instead.
# ---------------------------------------------------------------------------
set(REV11_SDL2_DIR "" CACHE PATH "Local SDL2 source tree (optional)")

set(SDL_SHARED ON CACHE BOOL "" FORCE)
set(SDL_STATIC OFF CACHE BOOL "" FORCE)
set(SDL_TEST OFF CACHE BOOL "" FORCE)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SDL_INSTALL OFF CACHE BOOL "" FORCE)

if(REV11_SDL2_DIR)
    add_subdirectory("${REV11_SDL2_DIR}" "${CMAKE_BINARY_DIR}/sdl2")
else()
    include(FetchContent)
    # DOWNLOAD_EXTRACT_TIMESTAMP needs CMake 3.24. The Android SDK ships 3.22.
    if(CMAKE_VERSION VERSION_GREATER_EQUAL 3.24)
        set(REV11_SDL2_FETCH_ARGS DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
    else()
        set(REV11_SDL2_FETCH_ARGS "")
    endif()
    FetchContent_Declare(SDL2
        URL https://github.com/libsdl-org/SDL/releases/download/release-2.32.10/SDL2-2.32.10.tar.gz
        ${REV11_SDL2_FETCH_ARGS})
    FetchContent_MakeAvailable(SDL2)
endif()

# ---------------------------------------------------------------------------
# Game sources. GL.cpp is the desktop GLEW backend; Android uses the GLES1
# translation layer below instead.
# ---------------------------------------------------------------------------
file(GLOB_RECURSE REV11_SOURCES CONFIGURE_DEPENDS "${REV11_SOURCE_DIR}/*.cpp")
list(REMOVE_ITEM REV11_SOURCES "${REV11_SOURCE_DIR}/platform/GL.cpp")

add_library(main SHARED
    ${REV11_SOURCES}
    "${REV11_ANDROID_DIR}/src/GLESBackend.cpp"
    "${REV11_ANDROID_DIR}/src/AndroidNative.cpp"
    "${REV11_ANDROID_DIR}/src/AndroidOpenAL.cpp")

target_include_directories(main PRIVATE
    "${REV11_SOURCE_DIR}"
    "${REV11_EXTERNAL_DIR}/include"
    "${REV11_ANDROID_DIR}/src")

target_compile_definitions(main PRIVATE
    GL_GLEXT_PROTOTYPES=0)

target_compile_options(main PRIVATE
    -fexceptions
    -frtti
    -Wno-unused-parameter)

target_link_libraries(main PRIVATE
    SDL2::SDL2
    GLESv1_CM
    EGL
    log
    android
    z
    # dladdr() in the crash handler's unwinder.
    dl)

# CMake strips symbols from release builds by default; keep the JNI entry
# points and SDL_main exported.
set_target_properties(main PROPERTIES
    LINK_FLAGS "-Wl,--no-undefined")
