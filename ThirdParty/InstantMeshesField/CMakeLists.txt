cmake_minimum_required(VERSION 3.25)
project(InstantMeshesField)

set(CMAKE_CXX_STANDARD 14)

include_directories(
  # Eigen
  ../
  # Intel Thread Building Blocks
  ../tbb/include
  # Disjoint set data structure
  ../dset
  # Parallel stable sort
  ../pss
  # Half precision type
  ../half
  # Resource file
  ${CMAKE_CURRENT_BINARY_DIR}
)

add_library(${PROJECT_NAME}
  src/aabb.h
  src/normal.h src/normal.cpp
  src/adjacency.h src/adjacency.cpp
  src/hierarchy.h src/hierarchy.cpp
  src/field.h src/field.cpp
  src/batch.h src/batch.cpp
  src/dedge.h src/dedge.cpp
  src/bvh.h src/bvh.cpp
  src/meshstats.h src/meshstats.cpp
  #src/meshstats.h src/pcg32.h
        )


if(MSVC)
    add_definitions(/bigobj -DNOMINMAX -D_CRT_SECURE_NO_DEPRECATE -D_CRT_SECURE_NO_WARNINGS
            -D_SCL_SECURE_NO_DEPRECATE)
    add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/source-charset:utf-8>")
    #    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -O2")
    #    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /MD")
    #    string(PREPEND "/RTC1" "" CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG}")
endif()


if(WIN32)
    add_definitions(-D_USE_MATH_DEFINES)
endif()

set(LIB_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/${PROJECT_NAME}/Release")
set(TARGET_LIB_DIR "${CMAKE_SOURCE_DIR}/ThirdParty/lib")
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy "$<TARGET_FILE:${PROJECT_NAME}>" "${TARGET_LIB_DIR}"
        COMMENT "Copying .lib file to ${TARGET_LIB_DIR}"
)

add_definitions(/utf-8)