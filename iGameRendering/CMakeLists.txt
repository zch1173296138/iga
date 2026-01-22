cmake_minimum_required(VERSION 3.12 FATAL_ERROR)

project(IGRENDERER VERSION 1.0.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(RENDERER_LIB_NAME "renderLib")
# Create a dummy source file to bypass the CMake restriction that static libraries must have source files
file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/dummy.cpp "")
add_library(${RENDERER_LIB_NAME} STATIC
        ${CMAKE_CURRENT_BINARY_DIR}/dummy.cpp
)
target_include_directories(${RENDERER_LIB_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

#--------------------------------------------------------------------
# Add subdirectories
#--------------------------------------------------------------------
add_subdirectory(Common)

#--------------------------------------------------------------------
# Add subdirectories
#--------------------------------------------------------------------
add_subdirectory(Core)
target_link_libraries(${RENDERER_LIB_NAME} PUBLIC
        coreLib
)