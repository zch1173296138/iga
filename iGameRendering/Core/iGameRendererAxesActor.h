/**
* @file
* @brief    Represents the axis object in the rendered scene.
* @details  iGameRendering module.
* @version  v1.0.0
* @date     5/21/2024
* @author   Sumzeek
* @par Copyright(c): Hangzhou Dianzi University iGame Laboratory
* @par History:
*    v1.0.0: Sumzeek, 5/21/2024, first create this file\n
*/

#ifndef OPENIGAME_IGAMERENDERERAXESACTOR_H
#define OPENIGAME_IGAMERENDERERAXESACTOR_H

#include "iGameRendererCommon.h"

namespace iGameRenderer
{

/**
* @class AxesActor
* @brief Class representing an axis object in the rendered scene.
*/
class AxesActor {
private:
    /**
    * @brief Initializes the AxesActor.
    */
    void initialize();

    /**
    * @brief Requests the vertex and color data for the axes.
    * @param vertices Vector to store the vertex data.
    * @param colors Vector to store the color data.
    */
    void requestData(std::vector<igm::vec3>& vertices,
                     std::vector<igm::vec3>& colors);

public:
    /**
    * @brief Constructor for AxesActor with position parameters.
    * @param x X-coordinate of the actor's center.
    * @param y Y-coordinate of the actor's center.
    */
    AxesActor(int x, int y);

    /**
    * @brief Constructor for AxesActor with position and visibility parameters.
    * @param x X-coordinate of the actor's center.
    * @param y Y-coordinate of the actor's center.
    * @param visibility Initial visibility status of the actor.
    */
    explicit AxesActor(int x, int y, bool visibility);

    /**
    * @brief Destructor for AxesActor.
    */
    ~AxesActor();

    /**
    * @brief Draws the axes.
    */
    void draw();

    /**
    * @brief Sets the visibility of the axes actor.
    * @param visibility The visibility status to be set.
    */
    void setVisibility(bool visibility);

    /**
    * @brief Gets the visibility status of the axes actor.
    * @return The visibility status.
    */
    [[nodiscard]] inline uint32_t getVisibility() const {
        return this->visibility;
    }

    void setTextureUniformLocation();

private:
    QOpenGLBuffer vertexVBO{
            QOpenGLBuffer::
                    VertexBuffer}; ///< Vertex Buffer Object for vertices.
    QOpenGLBuffer colorVBO{
            QOpenGLBuffer::VertexBuffer}; ///< Vertex Buffer Object for colors.
    QOpenGLVertexArrayObject triVAO; ///< Vertex Array Object for triangles.
    QOpenGLBuffer triEBO{
            QOpenGLBuffer::
                    IndexBuffer};     ///< Element Buffer Object for triangles.
    QOpenGLVertexArrayObject quadVAO; ///< Vertex Array Object for quads.
    QOpenGLBuffer quadEBO{
            QOpenGLBuffer::IndexBuffer}; ///< Element Buffer Object for quads.


    int centerX = 0; ///< X-coordinate of the center of the axes actor.
    int centerY = 0; ///< Y-coordinate of the center of the axes actor.

    float shaftLength = 1.0f; ///< Length of the axes shafts.
    float shaftSize = 0.03f;  ///< Thickness of the axes shafts.
    float arrowSize = 0.06f;  ///< Size of the arrowheads on the axes.
    float originSize = 0.05f; ///< Size of the origin point.

    float textureSize = 4.f; ///< Size of the texture.
    bool visibility = true;  ///< Visibility status of the axes actor.
};

} // namespace iGameRenderer

#endif // OPENIGAME_IGAMERENDERERAXESACTOR_H
