/**
* @file
* @brief    Scene rendering with OpenGL.
* @details  iGameRendering module.
* @version  v1.0.0
* @date     4/12/2024
* @author   Sumzeek
* @par Copyright(c): Hangzhou Dianzi University iGame Laboratory
* @par History:
*    v1.0.0: Sumzeek, 4/12/2024, first create this file\n
*/

#ifndef OPENIGAME_IGAMERENDEREROPENGL_H
#define OPENIGAME_IGAMERENDEREROPENGL_H

#include "iGameRendererBase.h"

namespace iGameRenderer
{

/**
* @class OpenGLRenderer
* @brief Handles scene rendering using OpenGL.
*/
class OpenGLRenderer : public RendererBase, protected QOpenGLExtraFunctions {
public:
    /**
    * @brief Constructor for OpenGLRenderer.
    */
    OpenGLRenderer();

    /**
    * @brief Disable copy constructor and assignment operator because the class contains non-copyable resource members
    */
    OpenGLRenderer(const OpenGLRenderer&) = delete;
    OpenGLRenderer& operator=(const OpenGLRenderer&) = delete;

public:
    /**
    * @brief Initializes the OpenGL renderer.
    */
    void initialize() override;

    /**
    * @brief Draws the scene.
    * @return True if drawing is successful, false otherwise.
    */
    bool draw() override;
    void test();

    /**
    * @brief Cleans up resources used by the renderer.
    */
    void clean() override;

    /**
    * @brief Resizes the rendering viewport.
    * @param width New width of the viewport.
    * @param height New height of the viewport.
    * @param pixelRatio Device pixel ratio.
    */
    void resize(int width, int height, int pixelRatio = 1) override;

    /**
    * @brief Changes the background color of the rendering scene.
    * @param red Red component of the background color.
    * @param green Green component of the background color.
    * @param blue Blue component of the background color.
    */
    void changeBackgroundColor(float red, float green, float blue) override;

    /**
    * @brief Sets a uniform value for the shader programs.
    * @param name Name of the uniform variable.
    * @param v0 First float value.
    * @param v1 Second float value.
    * @param v2 Third float value.
    * @param v3 Fourth float value.
    */
    void setShaderUnifomValue(std::string name, float v0, float v1, float v2,
                              float v3) {
        this->patchShader.bind();
        this->patchShader.setUniformValue(name.data(), v0, v1, v2, v3);
        this->wireframeShader.bind();
        this->wireframeShader.setUniformValue(name.data(), v0, v1, v2, v3);
    }

private:
    int64_t time = 0;
    unsigned int mvpBlock,
            uboBlock;                 ///< Blocks for uniform buffer objects.
    QOpenGLShaderProgram patchShader; ///< Shader program for patches.
    QOpenGLShaderProgram wireframeShader; ///< Shader program for wireframes.
    QOpenGLShaderProgram
            pointsAndLinesShader; ///< Shader program for points and lines.
    QOpenGLShaderProgram
            cullingShader;           ///< Shader program for occulusion culling.
    QOpenGLShaderProgram axesShader; ///< Shader program for axes.
    QOpenGLShaderProgram
            fontTextureShader; ///< Shader program for font textures.

    /**
    * @brief Initializes OpenGL settings and resources.
    */
    void initOpenGL();

    /**
    * @brief Initializes the axes for the rendering scene.
    */
    void initAxes();

    /**
    * @brief Updates uniform data for shaders.
    */
    void updateUniformData();

    /**
    * @brief Updates the uniform buffer objects.
    */
    void updateUniformBuffer();

    /**
    * @brief Draws the frame for the current scene.
    */
    void drawFrame();

    /**
    * @brief Draws the actors in the scene.
    */
    void drawActors();

    /**
    * @brief Draws the axes in the scene.
    */
    void drawAxes();

    /**
    * @brief Conduct occlusion query on actors in the scene
    */
    void occlusionQueryActors();
};

} // namespace iGameRenderer

#endif // OPENIGAME_IGAMERENDEREROPENGL_H
