/**
* @class   iGameBillboardTextActor
* @brief   iGameBillboardTextActor's brief
*/

#pragma once

#include "iGameRendererCommon.h"
#include <QOpenGLBuffer>
#include <QOpenGLExtraFunctions>
#include <QOpenGLVertexArrayObject>

class QOpenGLTexture;
namespace iGameRenderer
{
class billboardTextActor {
public:
    explicit billboardTextActor(int centerX, int centerY,
                                bool visibility = true);

    ~billboardTextActor();
    /**
    * @brief Sets the texture uniform location in the shader.
    * @param textureUniformIdxLocation The uniform index location for the
    * texture.
    * @param locations Vector of uniform locations for textures.
    */
    void setUniformLocation(GLint textureUniformIdxLocation,
                            const std::vector<GLint>& locations);

    /**
    * @brief Draws the font labels on the axes.
    */
    void draw();

    void setVisibility(bool b);

    bool getVisibility() const;

    void update(const QMatrix4x4& _mvp, const std::vector<int>& viewPort);

private:
    /**
    * @brief Initializes the AxesActor.
    */
    void initialize();

    void displayCoordToWorldCoord(QVector4D& dc, QVector4D& wc);

    void worldCoordToDisplayCoord(QVector4D& wc, QVector4D& dc);

private:
    int centerX = 0;        ///< X-coordinate of the center of the axes actor.
    int centerY = 0;        ///< Y-coordinate of the center of the axes actor.
    bool visibility = true; ///< Visibility status of the axes actor.

    double Viewport
            [4]; ///< window's Bottom-left x , Bottom-left y coordinates, window's width, height
private:
    QOpenGLBuffer textureCoordVBO{
            QOpenGLBuffer::
                    VertexBuffer}; ///< Vertex Buffer Object for text's texture coordinate.
    QOpenGLBuffer worldCoordVBO{
            QOpenGLBuffer::
                    VertexBuffer}; ///< Vertex Buffer Object for text's world coordinate.
    QOpenGLVertexArrayObject
            fontTextureVAO; ///< Vertex Array Object for font textures.
    QOpenGLBuffer fontTextureEBO{
            QOpenGLBuffer::
                    IndexBuffer}; ///< Element Buffer Object for font textures.


    QMatrix4x4 mvp{QMatrix4x4()};
    QMatrix4x4 inv_mvp{QMatrix4x4()};
    std::vector<GLint>
            shaderTextureUniformLocations; ///< Vector of shader texture uniform
    ///< locations.
    GLint textureUniformIdxLocation; ///< Texture uniform index location.
    QOpenGLTexture* textures[3];     ///< Array of textures.
};
} // namespace iGameRenderer