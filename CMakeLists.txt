cmake_minimum_required(VERSION 3.9)
project(mumuzinho VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD     17)
set(EXECUTABLE_OUTPUT_PATH "../build/")

file(GLOB_RECURSE MUMUZINHO_SRC_FILES "src/*.cpp")

include_directories(src)
include_directories($ENV{EKG})

add_executable(mumuzinho ${MUMUZINHO_SRC_FILES})
target_link_libraries(mumuzinho mingw32
                                ekg
                                SDL2main
                                SDL2
                                glew32
                                opengl32
                                freetype
                                -static-libgcc -static-libstdc++)