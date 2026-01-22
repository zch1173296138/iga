/**
* @file
* @brief    Common basic data structure of iGame Rendering module.
* @details  iGameRendering module.
* @author   Sumzeek
* @date     4/13/2024
* @version  v1.0.0
* @par Copyright(c): Hangzhou Dianzi University iGame Laboratory
* @par History:
*	v1.0.0: Sumzeek, 4/13/2024, first create this file\n
*/

#ifndef OPENIGAME_IGAMERENDERERCOMMON_H
#define OPENIGAME_IGAMERENDERERCOMMON_H

#include "iGameRendererCamera.h"
#include <QDebug>
#include <QOpenGLBuffer>
#include <QOpenGLExtraFunctions>
#include <QOpenGLFunctions_4_5_Core> // necessary to use glCreateQueries & glBeginConditionalRender
#include <QOpenGLShaderProgram>
#include <QOpenGLVertexArrayObject>
#include <format>
#include <iostream>
#include <optional>
#include <vector>

namespace iGameRenderer
{

/**
* @brief    Enumeration for mouse buttons.
*
* This enumeration defines different mouse buttons that can be used
* within the application. Each button is represented by a distinct bit mask.
*/
typedef enum MouseButton {
    NoButton = 0x00000000,    ///< No mouse button is pressed.
    LeftButton = 0x00000001,  ///< Left mouse button is pressed.
    RightButton = 0x00000002, ///< Right mouse button is pressed.
    MiddleButton =
            0x00000004 ///< Middle mouse button (usually the scroll wheel) is pressed.
} MouseButton;

/**
* @brief    Enumeration for editing modes.
*
* This enumeration defines the different modes of editing that can be used
* within the application. Each mode is represented by a distinct bit mask.
*/
typedef enum EditMode {
    MODELVIEW = 0x00000000, ///< Mode for viewing and manipulating the model.
    PICKITEM = 0x00000001 ///< Mode for picking or selecting items in the scene.
} EditMode;

/**
* @enum DrawMode
* @brief Defines various drawing modes for rendering.
*
* This enumeration specifies different modes that can be used for rendering
* geometric primitives in a graphics application. Each mode corresponds to
* a different type of primitive or rendering style.
*/
typedef enum DrawMode {
    DRAW_POINT = 0x00000001,    ///< Draw individual points.
    DRAW_LINE = 0x00000002,     ///< Draw lines connecting points.
    DRAW_TRIANGLE = 0x00000004, ///< Draw filled triangles.
    DRAW_WIREFRAME = 0x00000008 ///< Draw wireframe (outline) mode.
} DrawMode;

/**
* @brief    Structure to hold Model-View-Projection (MVP) matrices.
*
* This structure contains the model, normal, and MVP matrices required for
* rendering. Each matrix is aligned to 16 bytes for optimal memory alignment.
*/
struct MVPMatrix {
    alignas(16) igm::mat4 model; ///< Model matrix, size: 64 bytes.
    alignas(16) igm::mat4
            normal; ///< Normal matrix, computed as transpose(inverse(model)).
    alignas(16) igm::mat4
            mvp; ///< MVP matrix, computed as projection * view * model.
};

/**
* @brief    Structure to hold uniform buffer object (UBO) data.
*
* This structure contains the view position and a flag indicating whether to
* use color. The view position vector is aligned to 16 bytes, and the color
* usage flag is aligned to 4 bytes.
*/
struct UniformBufferObject {
    alignas(16)
            igm::vec3 viewPos; ///< View position vector, aligned to 16 bytes.
    alignas(4) int useColor; ///< Flag to indicate if color should be used. Use a
                             ///< boolean in shader since bool aligns to 4 bytes
                             ///< in std140.
};

typedef enum DataType {
    POSITION_NULL = 0x00000000,
    POSITION_ARRAY = 0x00000001,
    POSITION_ELEMENT = 0x00000002,
    //  POSITION_STRIP = 0x00000003
} DataType;

struct PointInputStateInfo {
    DataType dataType = DataType::POSITION_ARRAY;

    float* positions = nullptr;
    float* colors = nullptr;
    uint64_t positionSize = 0;
    float unifiedColor[3]{-1.0f, -1.0f, -1.0f};

    uint32_t* indices = nullptr;
    uint32_t indexSize = 0;
};

struct LineInputStateInfo {
    DataType dataType = DataType::POSITION_ARRAY;

    float* positions = nullptr;
    float* colors = nullptr;
    uint64_t positionSize = 0;
    float unifiedColor[3]{-1.0f, -1.0f, -1.0f};

    uint32_t* indices = nullptr;
    uint32_t indexSize = 0;
};

struct TriangleInputStateInfo {
    DataType dataType = DataType::POSITION_NULL;

    float* positions = nullptr;
    float* colors = nullptr;
    float* normals = nullptr;
    float* textures = nullptr;
    uint64_t positionSize = 0;

    uint32_t* indices = nullptr;
    uint32_t indexSize = 0;

    // quad may be removed in a future version
    DataType quadDataType = DataType::POSITION_NULL;
    uint32_t* quadIndices = nullptr;
    uint32_t quadIndexSize = 0;
};

struct VertexInputStateInfo {
    std::optional<PointInputStateInfo> pointInfo;
    std::optional<LineInputStateInfo> lineInfo;
    std::optional<TriangleInputStateInfo> triangleInfo;
};

} // namespace iGameRenderer

#endif // OPENIGAME_IGAMERENDERERCOMMON_H