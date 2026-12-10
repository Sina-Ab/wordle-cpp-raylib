cmake_minimum_required(VERSION 3.20)

project(Raylib_test LANGUAGES C CXX)

# =========================================================================
# PROJECT FEATURE SWITCHES (Flip OFF -> ON as needed)
# =========================================================================
option(USE_SYSTEM_LIBS        "Use pre-installed system/prefix libraries" ON)
option(ENABLE_OPENGL          "Link OpenGL + GLFW + GLM"                  OFF)
option(ENABLE_RAYLIB          "Link Raylib"                               ON)
option(ENABLE_GLAD            "Compile external/glad/src/glad.c"          OFF)
option(ENABLE_STB_IMAGE       "Compile external/stb/stb_image.cpp"        OFF)
option(ENABLE_HEADER_LIB      "Enable custom header-only library"         OFF)
option(ENABLE_PRECOMPILED_LIB "Enable custom precompiled (.lib/.a) lib"   OFF)
option(ENABLE_RESOURCES       "Define RESOURCE_DIR macro for resources/"  ON)


# =========================================================================
# GLOBAL SETTINGS (Windows & Linux/WSL)
# =========================================================================
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

add_library(project_warnings INTERFACE)
target_compile_options(project_warnings INTERFACE
    $<$<CXX_COMPILER_ID:MSVC>:/W4 /permissive->
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic>
)


# =========================================================================
# SECTION 1: EXTERNAL LIBRARIES (Pre-installed vs FetchContent fallback)
# =========================================================================
if(USE_SYSTEM_LIBS)
    if(ENABLE_OPENGL)
        find_package(OpenGL REQUIRED)
        find_package(glfw3 3.3 REQUIRED)
        find_package(glm REQUIRED)
    endif()

    if(ENABLE_RAYLIB)
        find_package(raylib REQUIRED)
    endif()
else()
    if(ENABLE_OPENGL OR ENABLE_RAYLIB)
        include(FetchContent)
    endif()

    if(ENABLE_OPENGL)
        find_package(OpenGL REQUIRED)

        FetchContent_Declare(
            glfw
            GIT_REPOSITORY https://github.com/glfw/glfw.git
            GIT_TAG 3.4
            GIT_SHALLOW TRUE
        )
        set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
        set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
        set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
        set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
        FetchContent_MakeAvailable(glfw)

        FetchContent_Declare(
            glm
            GIT_REPOSITORY https://github.com/g-truc/glm.git
            GIT_TAG 1.0.1
            GIT_SHALLOW TRUE
        )
        FetchContent_MakeAvailable(glm)
    endif()

    if(ENABLE_RAYLIB)
        FetchContent_Declare(
            raylib
            GIT_REPOSITORY https://github.com/raysan5/raylib.git
            GIT_TAG 5.5
            GIT_SHALLOW TRUE
        )
        set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
        set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
        FetchContent_MakeAvailable(raylib)
    endif()
endif()


# =========================================================================
# SECTION 2: LOCAL COMPILED LIBRARIES (external/)
# =========================================================================
if(ENABLE_GLAD)
    add_library(glad STATIC external/glad/src/glad.c)
    target_include_directories(glad PUBLIC external/glad/include)
    if(UNIX AND NOT APPLE)
        target_link_libraries(glad PRIVATE ${CMAKE_DL_LIBS})
    endif()
endif()

if(ENABLE_STB_IMAGE)
    add_library(stb_image STATIC external/stb/stb_image.cpp)
    target_include_directories(stb_image PUBLIC external/stb)
endif()


# =========================================================================
# SECTION 3: HEADER-ONLY LIBRARIES
# =========================================================================
if(ENABLE_HEADER_LIB)
    add_library(my_header_lib INTERFACE)
    target_include_directories(my_header_lib INTERFACE
        ${CMAKE_SOURCE_DIR}/external/my_header_lib/include
    )
endif()


# =========================================================================
# SECTION 4: PRECOMPILED LIBRARIES (.lib on Windows, .a on Linux/WSL)
# =========================================================================
if(ENABLE_PRECOMPILED_LIB)
    add_library(my_precompiled STATIC IMPORTED)
    if(WIN32)
        set_target_properties(my_precompiled PROPERTIES
            IMPORTED_LOCATION "${CMAKE_SOURCE_DIR}/external/mylib/lib/win/mylib.lib"
        )
    else()
        set_target_properties(my_precompiled PROPERTIES
            IMPORTED_LOCATION "${CMAKE_SOURCE_DIR}/external/mylib/lib/linux/libmylib.a"
        )
    endif()
    set_target_properties(my_precompiled PROPERTIES
        INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_SOURCE_DIR}/external/mylib/include"
    )
endif()


# =========================================================================
# SECTION 5: TARGET HELPER FUNCTION
# Usage: add_app_target(<target_name> <file1.cpp> [file2.cpp ...])
# =========================================================================
function(add_app_target target_name)
    add_executable(${target_name} ${ARGN})

    target_link_libraries(${target_name} PRIVATE project_warnings)

    if(ENABLE_OPENGL)
        target_link_libraries(${target_name} PRIVATE OpenGL::GL glfw glm::glm)
    endif()
    if(ENABLE_RAYLIB)
        target_link_libraries(${target_name} PRIVATE raylib)
        if(WIN32 AND USE_SYSTEM_LIBS)
            target_link_libraries(${target_name} PRIVATE winmm gdi32 opengl32)
        endif()
    endif()
    if(ENABLE_GLAD)
        target_link_libraries(${target_name} PRIVATE glad)
    endif()
    if(ENABLE_STB_IMAGE)
        target_link_libraries(${target_name} PRIVATE stb_image)
    endif()
    if(ENABLE_HEADER_LIB)
        target_link_libraries(${target_name} PRIVATE my_header_lib)
    endif()
    if(ENABLE_PRECOMPILED_LIB)
        target_link_libraries(${target_name} PRIVATE my_precompiled)
    endif()

    target_include_directories(${target_name} PRIVATE
        ${CMAKE_SOURCE_DIR}/include
    )

    if(ENABLE_RESOURCES)
        file(TO_CMAKE_PATH "${CMAKE_SOURCE_DIR}/resources" _resources_dir)
        target_compile_definitions(${target_name} PRIVATE
            "RESOURCE_DIR=\"${_resources_dir}/\""
        )
    endif()

    if(DEFINED CHAPTER_NAME)
        set_target_properties(${target_name} PROPERTIES
            OUTPUT_NAME ${target_name}
            RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/${CHAPTER_NAME}"
            FOLDER "${CHAPTER_NAME}"
        )
    else()
        set_target_properties(${target_name} PROPERTIES
            OUTPUT_NAME ${target_name}
            RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
        )
    endif()
endfunction()


# =========================================================================
# SECTION 6: TARGETS & SUBDIRECTORIES
# =========================================================================
add_app_target(${PROJECT_NAME} src/main.cpp src/database.cpp)

# add_subdirectory(src/1-getting-started)
