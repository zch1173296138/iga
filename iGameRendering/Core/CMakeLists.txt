set(MODULE_NAME "coreLib")
file(GLOB srcs CONFIGURE_DEPENDS *.cpp *.h)
add_library(${MODULE_NAME} STATIC ${srcs}
        iGameBillboardTextActor.cpp
        iGameBillboardTextActor.h)


# add igmLib
target_link_libraries(${MODULE_NAME} PUBLIC igmLib)
# find OpenGL


# add igmLib
target_link_libraries(${MODULE_NAME} PUBLIC igmLib)
# find OpenGL
# Windows的MSVC编译器
if ("${CMAKE_CXX_COMPILER_ID}" STREQUAL "MSVC")
    message(STATUS "Compiler is MSVC")
    #设置QT的目录
    set(QT_CMAKE_PATH "D:/yjs/qt/5.14.2/msvc2017_64/lib/cmake")
    set(CMAKE_PREFIX_PATH "D:/yjs/qt/5.14.2/msvc2017_64/lib/cmake")

    #以UTF-8格式进行编译
    add_compile_options("$<$<C_COMPILER_ID:MSVC>:/utf-8>")
    add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/utf-8>")
elseif ("${CMAKE_CXX_COMPILER_ID}" STREQUAL "GNU")
    message(STATUS "Compiler is GCC")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fpermissive -O2 -pthread")
    #设置QT的目录
    set(QT_CMAKE_PATH "/home/mky/Qt/6.5.3/gcc_64/lib/cmake")
    set(CMAKE_PREFIX_PATH "/home/mky/Qt/6.5.3/gcc_64/lib/cmake")
elseif ("${CMAKE_CXX_COMPILER_ID}" STREQUAL "AppleClang")
    message(STATUS "Compiler is AppleClang")
    #设置QT的目录
    set(QT_CMAKE_PATH "D:/yjs/qt/5.14.2/msvc2017_64/lib/cmake")
    set(CMAKE_PREFIX_PATH "D:/yjs/qt/5.14.2/msvc2017_64/lib/cmake")
endif ()

# web platform
if (EMSCRIPTEN)
    target_compile_definitions(${MODULE_NAME} PRIVATE PLATFORM_EMSCRIPTEN)
endif ()

#find OpenGL

find_package(OpenGL REQUIRED)
if (OpenGL_FOUND)
    target_include_directories(${MODULE_NAME} PUBLIC ${OPENGL_INCLUDE_DIR})
    target_link_libraries(${MODULE_NAME} PRIVATE OpenGL::GL)
endif ()

# find Qt5
if ("${CMAKE_CXX_COMPILER_ID}" STREQUAL "MSVC")
    message(STATUS "Compiler is MSVC")
    #设置QT的目录
    #set(QT_CMAKE_PATH "E:/Software/Visualsoft/Qt/Qt5.14.2/5.14.2/msvc2017_64/lib/cmake")
    #set(CMAKE_PREFIX_PATH "E:/Software/Visualsoft/Qt/Qt5.14.2/5.14.2/msvc2017_64/lib/cmake")
        set(QT_CMAKE_PATH "D:/yjs/qt/5.14.2/msvc2017_64/lib/cmake")
        set(CMAKE_PREFIX_PATH "D:/yjs/qt/5.14.2/msvc2017_64/lib/cmake")
    #    set(QT_CMAKE_PATH "D:/Software/Qt/5.14.2/msvc2017_64/lib/cmake")
    #    set(CMAKE_PREFIX_PATH "D:/Software/Qt/5.14.2/msvc2017_64/lib/cmake")
    #以UTF-8格式进行编译
    add_compile_options("$<$<C_COMPILER_ID:MSVC>:/utf-8>")
    add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/utf-8>")
endif ()
find_package(Qt5 COMPONENTS Core Gui OpenGL REQUIRED)
set(LINK_LIBS)
list(APPEND LINK_LIBS
        Qt5::Core
        Qt5::Gui
        Qt5::OpenGL
)
target_link_libraries(${MODULE_NAME} PRIVATE
        ${LINK_LIBS}
)


# add definition to find shader source file
target_compile_definitions(${MODULE_NAME} PRIVATE SHADER_SOURCE_DIR="${PROJECT_SOURCE_DIR}/Shaders")

# Set "Core" folder files to reference each other
target_include_directories(${MODULE_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")