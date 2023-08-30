message("--- Building mumuzinho injector")

cmake_minimum_required(VERSION 3.9)

set(CMAKE_CXX_STANDARD     17)
set(EXECUTABLE_OUTPUT_PATH "../build/")
set(LIBRARY_OUTPUT_PATH    "../build/shared/")

project(mumuzinho VERSION 0.1.0 LANGUAGES CXX)
file(GLOB_RECURSE MUMUZINHO_SRC_FILES "src/injector/*.cpp")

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

message("--- Building mumuuu library shared")

project(mumu VERSION 0.1.0 LANGUAGES CXX)
file(GLOB_RECURSE MUMUUU_SRC_FILES "src/shared/*.cpp")

include_directories(src/dll)

add_library(mumu SHARED ${MUMUUU_SRC_FILES})
target_link_libraries(mumu -static-libgcc -static-libstdc++)