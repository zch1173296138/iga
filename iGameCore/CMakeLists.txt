set(MODULE_NAME iGameCore_module)

file(GLOB_RECURSE IGAME_CORE_FILE CONFIGURE_DEPENDS src/*.h src/*.cpp)

add_library(${MODULE_NAME} STATIC 
        ${IGAME_CORE_FILE} 
        ${QUAD_FILE} 
        "src/Filters/SurfaceMeshFilters/iGameGenBaseScalar.h" "src/Core/iGameTensorRepresentation.cpp"
        )

#添加过滤器，构建VS项目时会按照文件夹自动创建项目筛选器
macro(source_group_by_dir source_files)
    if(MSVC)
        set(sgbd_cur_dir ${CMAKE_CURRENT_SOURCE_DIR})
        foreach(sgbd_file ${${source_files}})
            string(REGEX REPLACE ${sgbd_cur_dir}/\(.*\) \\1 sgbd_fpath ${sgbd_file})
            string(REGEX REPLACE "\(.*\)/.*" \\1 sgbd_group_name ${sgbd_fpath})
            string(COMPARE EQUAL ${sgbd_fpath} ${sgbd_group_name} sgbd_nogroup)
            string(REPLACE "/" "\\" sgbd_group_name ${sgbd_group_name})
            if(sgbd_nogroup)
                set(sgbd_group_name "\\")
            endif(sgbd_nogroup)
            source_group(${sgbd_group_name} FILES ${sgbd_file})
        endforeach(sgbd_file)
    endif(MSVC)
endmacro(source_group_by_dir)
source_group_by_dir(IGAME_CORE_FILE)

target_include_directories(${MODULE_NAME} PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/src/Common
        ${CMAKE_CURRENT_SOURCE_DIR}/src/Core
        ${CMAKE_CURRENT_SOURCE_DIR}/src/Core/DataModel
        ${CMAKE_CURRENT_SOURCE_DIR}/src/Core/DataModel/Mesh
        ${CMAKE_CURRENT_SOURCE_DIR}/src/IO
        ${CMAKE_CURRENT_SOURCE_DIR}/src/Rendering
        ${CMAKE_CURRENT_SOURCE_DIR}/src/Filters
        ${CMAKE_CURRENT_SOURCE_DIR}/src/Filters/MeshQualityDetection
        ${CMAKE_CURRENT_SOURCE_DIR}/src/Filters/PickItem
        ${CMAKE_CURRENT_SOURCE_DIR}/src/Filters/SurfaceMeshFilters
        ${CMAKE_CURRENT_SOURCE_DIR}/src/Filters/VolumeMeshFilters

        ${EIGEN_INCLUDE_DIR}
        ${TINYXML_INCLUDE_DIR}
)

message("moudule : ${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(${MODULE_NAME} PUBLIC
#        gtest
#        gtest_main
        tinyXML
)

target_link_libraries(${PROJECT_NAME} PUBLIC ${MODULE_NAME})