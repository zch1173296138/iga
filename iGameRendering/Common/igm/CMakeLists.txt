file(GLOB srcs CONFIGURE_DEPENDS src/*.cpp include/igm/*.h)
add_library(igmLib STATIC ${srcs})

target_include_directories(igmLib PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
