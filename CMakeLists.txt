cmake_minimum_required(VERSION 4.3.1)

project(game CXX)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# to export compile commands for use with tools like clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) 

# ---------- Adding Raylib ----------------
set(RAYLIB_LOCAL_DIR "C:/raylib/raylib" CACHE PATH
    "Path to a local raylib checkout; used instead of fetching from git if it exists")

set(FETCHCONTENT_QUIET FALSE)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE) # don't build the supplied examples
set(BUILD_GAMES    OFF CACHE BOOL "" FORCE) # don't build the supplied example games
set(GLFW_BUILD_WAYLAND ON CACHE BOOL "" FORCE) # enable wayland on linux
set(GLFW_BUILD_X11 OFF CACHE BOOL "" FORCE) # disable x11 on linux (switch these settings around as you please)

if(EXISTS "${RAYLIB_LOCAL_DIR}/CMakeLists.txt")
    message(STATUS "Found local raylib at ${RAYLIB_LOCAL_DIR}, skipping fetch")
    add_subdirectory("${RAYLIB_LOCAL_DIR}" "${CMAKE_BINARY_DIR}/_deps/raylib-build")
else()
    message(STATUS "No local raylib found at ${RAYLIB_LOCAL_DIR}, fetching from GitHub")
    include(FetchContent)
    set(FETCHCONTENT_QUIET FALSE)
    FetchContent_Declare(
        raylib
        GIT_REPOSITORY "https://github.com/raysan5/raylib.git"
        GIT_TAG "6.0"
        GIT_PROGRESS TRUE
        GIT_SHALLOW TRUE # only fetch the latest commits
    )
    FetchContent_MakeAvailable(raylib)
endif()

# Adding our source files
file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_LIST_DIR}/sources/*.cpp") # Define PROJECT_SOURCES as a list of all source files
set(PROJECT_INCLUDE "${CMAKE_CURRENT_LIST_DIR}/sources/") # Define PROJECT_INCLUDE to be the path to the include directory of the project

# Declaring our executable
add_executable(${PROJECT_NAME})
target_sources(${PROJECT_NAME} PRIVATE ${PROJECT_SOURCES})
target_include_directories(${PROJECT_NAME} PRIVATE ${PROJECT_INCLUDE})
target_link_libraries(${PROJECT_NAME} PRIVATE raylib)

target_compile_definitions(${PROJECT_NAME} PUBLIC ASSETS_PATH="./assets/") 
target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wshadow) # for clear errors 
 
# --- WEB ASSEMBLY CONFIGURATIONS ---
if(PLATFORM STREQUAL "Web")
    # Force platform definition flag inside raylib engine builds
    add_compile_definitions(PLATFORM_WEB)

    target_compile_definitions(${PROJECT_NAME} PUBLIC ASSETS_PATH="./assets/")
    
    # Instruct Emscripten to output a production index.html pag e wrapper instead of a raw binary
    set_target_properties(${PROJECT_NAME} PROPERTIES SUFFIX ".html")
    
    # Pass Emscripten optimization linker variables (Enable HTML Canvas / GLFW3 translation)
    target_link_options(${PROJECT_NAME} PRIVATE 
        "-sUSE_GLFW=3"
        "-sASYNCIFY"
        "--preload-file=${CMAKE_CURRENT_SOURCE_DIR}/assets@assets" # Maps local folder to virtual root /assets
        "-sSINGLE_FILE=0"  # FORCE asset and code into separate files
        "--shell-file=${CMAKE_CURRENT_SOURCE_DIR}/shell.html"
    ) 
endif()