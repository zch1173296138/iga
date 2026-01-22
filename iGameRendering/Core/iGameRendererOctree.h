/**
* @file
* @brief    The octree data structure used by the renderer.
* @details  iGameRendering module.
* @authsor  Sumzeek
* @date     6/14/2024
* @version  v1.0.0
* @par Copyright(c): Hangzhou Dianzi University iGame Laboratory
* @par History:
*	v1.0.0: Sumzeek, 6/14/2024, first create this file\n
*/

#include "iGameRendererCommon.h"
#include <array>
#include <set>
#include <vector>

#ifndef OPENIGAME_IGAMERENDEREROCTREE_H
#define OPENIGAME_IGAMERENDEREROCTREE_H

namespace iGameRenderer
{

/**
* @brief Represents a node in the octree.
*/
class iGameRendererOctreeNode {
public:
    /**
    * @brief Stores rendering information for a leaf node.
    */
    struct leafNodeRenderInfo {
        std::vector<float> positions;  /**< Vertex positions. */
        std::vector<float> colors;     /**< Vertex colors. */
        std::vector<float> normals;    /**< Vertex normals. */
        std::vector<float> textures;   /**< Vertex texture coordinates. */
        std::vector<uint32_t> indices; /**< Indices for drawing. */
    };

    /**
    * @brief Represents a triangle object for rendering.
    */
    struct TriangleObject {
        DataType dataType =
                DataType::POSITION_NULL; /**< Data type of the triangle. */
        QOpenGLVertexArrayObject VAO;    /**< Vertex Array Object. */
        QOpenGLBuffer positionVBO{
                QOpenGLBuffer::
                        VertexBuffer}; /**< Position Vertex Buffer Object. */
        QOpenGLBuffer colorVBO{
                QOpenGLBuffer::
                        VertexBuffer}; /**< Color Vertex Buffer Object. */
        QOpenGLBuffer normalVBO{
                QOpenGLBuffer::
                        VertexBuffer}; /**< Normal Vertex Buffer Object. */
        QOpenGLBuffer textureVBO{
                QOpenGLBuffer::
                        VertexBuffer}; /**< Texture Vertex Buffer Object. */
        uint32_t positionSize = 0;     /**< Size of the position data. */
        QOpenGLBuffer positionEBO{
                QOpenGLBuffer::
                        IndexBuffer}; /**< Element Buffer Object for positions. */
        uint32_t indexSize = 0;       /**< Size of the index data. */

        TriangleObject() = default;
        void create();  /**< Creates the triangle object. */
        void destroy(); /**< Destroys the triangle object. */
    };

    /**
    * @brief Represents a box object for rendering.
    */
    struct BoxObject {
        QOpenGLVertexArrayObject VAO; /**< Vertex Array Object. */
        QOpenGLBuffer positionVBO{
                QOpenGLBuffer::
                        VertexBuffer}; /**< Position Vertex Buffer Object. */
        uint32_t positionSize = 0;     /**< Size of the position data. */
        QOpenGLBuffer positionEBO{
                QOpenGLBuffer::
                        IndexBuffer}; /**< Element Buffer Object for positions. */
        uint32_t indexSize = 0;       /**< Size of the index data. */

        BoxObject() = default;
        void create();  /**< Creates the box object. */
        void destroy(); /**< Destroys the box object. */
    };

public:
    igm::vec3 center{0.0f}; /**< Center of the node. */
    float size = 0.0f;      /**< Size of the node. */
    float radius = 0.0f;    /**< Radius of the node. */
    std::array<std::unique_ptr<iGameRendererOctreeNode>, 8>
            children{}; /**< Child nodes. */

    bool isLeaf = false; /**< Flag indicating if the node is a leaf node. */
    leafNodeRenderInfo renderInfo; /**< Rendering information for leaf nodes. */
    TriangleObject triangleObject; /**< Triangle object for rendering. */
    BoxObject boxObject;           /**< Box object for rendering. */
    GLuint occlusionQuery;         /**< OpenGL occlusion query ID. */

    /**
    * @brief Constructs an octree node.
    * @param center Center of the node.
    * @param size Size of the node.
    * @param radius Radius of the node.
    */
    iGameRendererOctreeNode(const igm::vec3& center, float size, float radius);

    /**
    * @brief Destructor for the octree node.
    */
    ~iGameRendererOctreeNode();

    /**
    * @brief Disable copy constructor and assignment operator.
    */
    iGameRendererOctreeNode(const iGameRendererOctreeNode&) = delete;
    iGameRendererOctreeNode& operator=(const iGameRendererOctreeNode&) = delete;

    /**
    * @brief Maps render data to a leaf node.
    * @param triangleInputInfo Information about the triangle input state.
    * @param indices Indices of the triangles.
    */
    void
    mapRenderDataToLeafNode(const TriangleInputStateInfo& triangleInputInfo,
                            const std::vector<uint32_t> indices);

    /**
    * @brief Draws the triangles stored in the node.
    */
    void drawTriangles();

    /**
    * @brief Draws the box representing the node.
    */
    void drawBox();

private:
    /**
    * @brief Allocates data to a Vertex Buffer Object (VBO).
    * @param vbo The VBO to allocate data to.
    * @param data The data to allocate.
    * @param size The size of the data.
    */
    static void allocateVBO(QOpenGLBuffer& vbo, const void* data, int size);

    /**
    * @brief Sets a vertex attribute.
    * @param index The index of the attribute.
    * @param size The size of the attribute.
    * @param type The type of the attribute.
    * @param normalized Flag indicating if the attribute should be normalized.
    * @param stride The stride between attributes.
    * @param pointer Pointer to the attribute data.
    */
    static void setVertexAttrib(GLuint index, int size, GLenum type,
                                GLboolean normalized, GLsizei stride,
                                const void* pointer);
};

/**
* @brief Represents the octree structure used for rendering.
*/
class iGameRendererOctree : protected QOpenGLFunctions_4_5_Core {
public:
    /**
    * @brief Constructs the octree.
    * @param triangleInfo Information about the triangle input state.
    * @param maxTrianglesPerNode Maximum number of triangles per node.
    */
    explicit iGameRendererOctree(const TriangleInputStateInfo& triangleInfo,
                                 int maxTrianglesPerNode = 1 << 17);

    /**
    * @brief Destructor for the octree.
    */
    ~iGameRendererOctree();

public:
    /**
    * @brief Builds the octree.
    * @param node The current node being built.
    * @param triangleIndices Indices of the triangles to be added to the node.
    */
    void buildOctree(std::unique_ptr<iGameRendererOctreeNode>& node,
                     const std::vector<uint32_t>& triangleIndices);

    /**
    * @brief Gets the root node of the octree.
    * @return Pointer to the root node.
    */
    [[nodiscard]] const iGameRendererOctreeNode* getRoot() const;

    /**
    * @brief Gets the leaf nodes of the octree.
    * @return Vector of pointers to the leaf nodes.
    */
    [[nodiscard]] const std::vector<iGameRendererOctreeNode*>&
    getLeafNodes() const;

private:
    std::unique_ptr<iGameRendererOctreeNode>
            rootNode; /**< Root node of the octree. */
    std::vector<iGameRendererOctreeNode*> leafNodes; /**< List of leaf nodes. */
    const TriangleInputStateInfo&
            triangleInputInfo; /**< Information about the triangle input state. */
    int maxTrianglesPerNode;   /**< Maximum number of triangles per node. */

    /**
    * @brief Gets a vertex by its index.
    * @param index The index of the vertex.
    * @return The vertex.
    */
    [[nodiscard]] igm::vec3 getVertex(uint32_t index) const;

    /**
    * @brief Checks if a triangle is inside a box.
    * @param triVertices The vertices of the triangle.
    * @param boxCenter The center of the box.
    * @param boxSize The size of the box.
    * @return True if the triangle is inside the box, false otherwise.
    */
    [[nodiscard]] bool
    triangleInBox(const std::array<igm::vec3, 3>& triVertices,
                  const igm::vec3& boxCenter, float boxSize) const;

    /**
    * @brief Generates occlusion queries for the octree.
    */
    void generateOcclusionQueries();
};

} // namespace iGameRenderer

#endif //OPENIGAME_IGAMERENDEREROCTREE_H