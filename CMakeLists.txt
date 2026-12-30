cmake_minimum_required(VERSION 3.28)
project(Blocks2D VERSION 1.0.0 LANGUAGES C CXX)

set(PROJECT_STAGE "pre-alpha")

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

if(NOT PROJECT_STAGE)
    set(PROJECT_FULL_TITLE "${PROJECT_NAME} ${PROJECT_VERSION}")
else()
    set(PROJECT_FULL_TITLE "${PROJECT_NAME} ${PROJECT_VERSION} ${PROJECT_STAGE}")
endif()

# ==========================================
# GLOBAL SETTINGS STATIC BUILD
# ==========================================
set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build shared libraries" FORCE)

include(FetchContent)

# ==========================================
# FETCH GLFW
# ==========================================
FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw
    GIT_TAG 3.4
    UPDATE_DISCONNECTED ON
)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(glfw)

# ==========================================
# FETCH GLM
# ==========================================
FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm
    GIT_TAG 1.0.1
    UPDATE_DISCONNECTED ON
)
FetchContent_MakeAvailable(glm)

# ==========================================
# FETCH GLAD
# ==========================================
FetchContent_Declare(
    glad
    GIT_REPOSITORY https://github.com/dav1dde/glad
    GIT_TAG v0.1.36
    UPDATE_DISCONNECTED ON
)
set(GLAD_PROFILE "core" CACHE STRING "" FORCE)
set(GLAD_API "gl=3.3" CACHE STRING "" FORCE)
set(GLAD_GENERATOR "c" CACHE STRING "" FORCE)
FetchContent_MakeAvailable(glad)

# ==========================================
# FETCH IMGUI
# ==========================================
FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui
    GIT_TAG v1.91.6-docking
    UPDATE_DISCONNECTED ON
)
FetchContent_MakeAvailable(imgui)

set(IMGUI_SOURCES
    "${imgui_SOURCE_DIR}/imgui.cpp"
    "${imgui_SOURCE_DIR}/imgui_draw.cpp"
    "${imgui_SOURCE_DIR}/imgui_tables.cpp"
    "${imgui_SOURCE_DIR}/imgui_widgets.cpp"
    "${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp"
    "${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp"
)

# ==========================================
# FIND SYSTEM OPENGL
# ==========================================
find_package(OpenGL REQUIRED)

# ==========================================
# COLLECT PROJECT SOURCE FILES
# ==========================================
file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.h"
)

add_executable(${PROJECT_NAME} ${PROJECT_SOURCES} ${IMGUI_SOURCES})

configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/src/engine/config/CMakeConfig.hpp.in"
    "${CMAKE_CURRENT_BINARY_DIR}/generated/src/engine/config/CMakeConfig.hpp"
)

target_include_directories(${PROJECT_NAME} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
    "${CMAKE_CURRENT_BINARY_DIR}/generated"
    "${imgui_SOURCE_DIR}"
    "${imgui_SOURCE_DIR}/backends"
    "${CMAKE_CURRENT_SOURCE_DIR}/libs/stb"
    "${CMAKE_CURRENT_SOURCE_DIR}/libs/json"
    "${CMAKE_CURRENT_SOURCE_DIR}/libs/noise"
)

# ==========================================
# LINK LIBRARIES
# ==========================================
target_link_libraries(${PROJECT_NAME} PRIVATE
    glfw
    glm::glm
    glad
    OpenGL::GL
)

if(WIN32 AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_link_libraries(${PROJECT_NAME} PRIVATE stdc++exp)
endif()

# ==========================================
# OTHER FLAGS FOR BUILD
# ==========================================
if(WIN32)
    target_link_options(${PROJECT_NAME} PRIVATE
        "-static"
        "-static-libgcc"
        "-static-libstdc++"
    )
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    target_link_options(${PROJECT_NAME} PRIVATE
        "-static-libgcc"
        "-static-libstdc++"
    )
endif()

# ==========================================
# FLAGS FOR BUILDS
# ==========================================
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    include(CheckIPOSupported)
    check_ipo_supported(RESULT ipo_supported OUTPUT error)
    if(ipo_supported)
        set_target_properties(${PROJECT_NAME} PROPERTIES INTERPROCEDURAL_OPTIMIZATION TRUE)
    endif()

    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(${PROJECT_NAME} PRIVATE
            -O2
            -march=x86-64
            -mtune=generic
            -fno-math-errno
            -ffunction-sections
            -fdata-sections
        )

        target_link_options(${PROJECT_NAME} PRIVATE
            "-Wl,--strip-all"
            "-Wl,--gc-sections"
        )
    endif()
endif()

# ==========================================
# COPY RESOURCES TO BUILD DIRECTORY
# ==========================================
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/res")
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/res"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/res"
        COMMENT "Copying resources to build directory..."
    )
endif()
