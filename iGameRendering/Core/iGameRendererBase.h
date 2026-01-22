/**
* @file
* @brief    The renderers of the iGame Rendering module have common definitions
* and methods.
* @details  iGameRendering module.
* @version  v1.0.0
* @date     4/20/2024
* @author   m_ky
* @par Copyright(c): Hangzhou Dianzi University iGame Laboratory
* @par History:
*    v1.0.0: m_ky, 4/20/2024, first create this file\n
*/

#ifndef OPENIGAME_IGAMERENDERERBASE_H
#define OPENIGAME_IGAMERENDERERBASE_H

#include "iGameBillboardTextActor.h"
#include "iGameRendererActor.h"
#include "iGameRendererAxesActor.h"
#include "iGameRendererCommon.h"
#include "iGameRendererInteractor.h"

namespace iGameRenderer
{

/**
* @class RendererBase
* @brief Base class for renderers in the iGameRendering module.
*/
class RendererBase {
public:
    /**
    * @brief Initializes the renderer.
    */
    virtual void initialize() = 0;

    /**
    * @brief Draws the scene.
    * @return True if drawing was successful, false otherwise.
    */
    virtual bool draw() = 0;

    /**
    * @brief Cleans up the renderer.
    */
    virtual void clean() = 0;

    /**
    * @brief Resizes the rendering viewport.
    * @param width New width of the viewport.
    * @param height New height of the viewport.
    * @param pixelRatio Pixel ratio for high-DPI displays.
    */
    virtual void resize(int width, int height, int pixelRatio = 1) = 0;

    /**
    * @brief Changes the background color of the renderer.
    * @param red Red component of the background color.
    * @param green Green component of the background color.
    * @param blue Blue component of the background color.
    */
    virtual void changeBackgroundColor(float red, float green, float blue) = 0;

    /**
  * @brief Adds an actor to the renderer.
  * @param vertexInputInfo Vertex input state information.
  * @param visibility Initial visibility of the actor.
  * @return Pointer to the added actor.
  */
    Actor* addActor(const VertexInputStateInfo& vertexInputInfo,
                    bool visibility = true, bool useColor = false);

    /**
    * @brief Removes an actor from the renderer.
    * @param index Index of the actor in the list.
    */
    void removeActor(int index);

    /**
    * @brief Adds a point set to a specified actor.
    * @param actorIndex Index of the actor in the list.
    * @param pointInputInfo Point input state information.
    * @return Index of the added point set within the actor.
    */
    int addPointSet(int actorIndex, PointInputStateInfo pointInputInfo);

    /**
    * @brief Adds a line set to a specified actor.
    * @param actorIndex Index of the actor in the list.
    * @param lineInputInfo Line input state information.
    * @return Index of the added line set within the actor.
    */
    int addLineSet(int actorIndex, LineInputStateInfo lineInputInfo);

    /**
    * @brief Adds a triangle set to a specified actor.
    * @param actorIndex Index of the actor in the list.
    * @param triangleInputInfo Triangle input state information.
    * @return Index of the added triangle set within the actor.
    */
    int addTriangleSet(int actorIndex,
                       TriangleInputStateInfo triangleInputInfo);

    /**
    * @brief Removes a point set from a specified actor.
    * @param actorIndex Index of the actor in the list.
    * @param pointSetIndex Index of the point set within the actor.
    * @return Status code indicating success or failure of the operation.
    */
    bool removePointSet(int actorIndex, int pointSetIndex);

    /**
    * @brief Removes a line set from a specified actor.
    * @param actorIndex Index of the actor in the list.
    * @param lineSetIndex Index of the line set within the actor.
    * @return Status code indicating success or failure of the operation.
    */
    bool removeLineSet(int actorIndex, int lineSetIndex);

    /**
    * @brief Removes a triangle set from a specified actor.
    * @param actorIndex Index of the actor in the list.
    * @param triangleSetIndex Index of the triangle set within the actor.
    * @return Status code indicating success or failure of the operation.
    */
    bool removeTriangleSet(int actorIndex, int triangleSetIndex);

    /**
    * @brief Updates the data of an existing actor.
    * @param index Index of the actor in the list.
    * @param vertexInputInfo New vertex input state information.
    */
    void updateActorData(int index,
                         const VertexInputStateInfo& vertexInputInfo);

    /**
    * @brief Changes the visibility of an actor.
    * @param index Index of the actor in the list.
    * @param visibility New visibility status.
    */
    void changeActorVisible(int index, bool visibility);

    /**
    * @brief Changes the draw mode of an actor.
    * @param index Index of the actor in the list.
    * @param drawMode New draw mode.
    */
    void changeActorDrawMode(int index, uint32_t drawMode);

    /**
    * @brief Changes the color mode of an actor.
    * @param index Index of the actor in the list.
    * @param useColor New color mode.
    */
    void changeActorColorMode(int index, bool useColor);

    /**
    * @brief Adds an axes actor to the renderer.
    * @param x X-coordinate of the actor's center.
    * @param y Y-coordinate of the actor's center.
    * @param visibility Initial visibility of the actor.
    * @return Pointer to the added axes actor.
    */
    AxesActor* addAxesActor(int x, int y, bool visibility = true);

    /**
    * @brief Changes the visibility of an axes actor.
    * @param idx Index of the axes actor in the list.
    * @param visibility New visibility status.
    */
    void changeAxesActorVisible(int idx, bool visibility);

    /**
    * @brief Removes an axes actor from the renderer.
    * @param index Index of the axes actor in the list.
    */
    void removeAxesActor(int index);

    /**
* @brief Adds an axes actor to the renderer.
* @param x X-coordinate of the actor's center.
* @param y Y-coordinate of the actor's center.
* @param visibility Initial visibility of the actor.
* @return Pointer to the added axes actor.
*/
    billboardTextActor* addBillboardTextActor(int x, int y,
                                              bool visibility = true);

    /**
    * @brief Changes the visibility of an axes actor.
    * @param idx Index of the axes actor in the list.
    * @param visibility New visibility status.
    */
    void changeBillboardTextActorVisible(int idx, bool visibility);

    /**
    * @brief Removes an axes actor from the renderer.
    * @param index Index of the axes actor in the list.
    */
    void removeBillboardTextActor(int index);


    /**
    * @brief Adjusts the camera to look along the positive X-axis.
    */
    void lookAtPositiveX();

    /**
    * @brief Adjusts the camera to look along the negative X-axis.
    */
    void lookAtNegativeX();

    /**
    * @brief Adjusts the camera to look along the positive Y-axis.
    */
    void lookAtPositiveY();

    /**
    * @brief Adjusts the camera to look along the negative Y-axis.
    */
    void lookAtNegativeY();

    /**
    * @brief Adjusts the camera to look along the positive Z-axis.
    */
    void lookAtPositiveZ();

    /**
    * @brief Adjusts the camera to look along the negative Z-axis.
    */
    void lookAtNegativeZ();

    /**
    * @brief Rotates the view by 90 degrees clockwise.
    */
    void rotateNinetyClockwise();

    /**
    * @brief Rotates the view by 90 degrees counterclockwise.
    */
    void rotateNinetyCounterClockwise();

    /**
    * @brief Processes mouse press events.
    * @param _eventX The x-coordinate of the mouse event.
    * @param _eventY The y-coordinate of the mouse event.
    * @param _mouseMode The mouse button that was pressed.
    */
    void processMousePress(int _eventX, int _eventY,
                           iGameRenderer::MouseButton _mouseMode);

    /**
    * @brief Processes mouse movement events.
    * @param _eventX The current x-coordinate of the mouse.
    * @param _eventY The current y-coordinate of the mouse.
    */
    void processMouseMovement(int _eventX, int _eventY);

    /**
    * @brief Processes mouse release events.
    * @param _eventX The x-coordinate of the mouse event.
    * @param _eventY The y-coordinate of the mouse event.
    */
    void processMouseRelease(int _eventX, int _eventY);

    /**
    * @brief Processes mouse scroll events.
    * @param delta The amount the mouse wheel has scrolled.
    */
    void processMouseScroll(double delta);

    /**
    * @brief Gets the interactor for handling interactions.
    * @return Pointer to the interactor.
    */
    iGameRenderer::Interactor* getInterActor() { return &this->interactor; }
    /**
    * @brief Set the draw mode of all actors
    * @param drawMode The draw mode to set
    */
    void setDrawMode(uint32_t drawMode);
    /**
    * @brief Set the draw mode of the selected actor
    * @param actorIndex The index of the selected actor
    * @param drawMode The draw mode to set
    */
    void setDrawMode(int actorIndex, uint32_t drawMode);

protected:
    /**
    * @brief Protected constructor to prevent instantiation of base class.
    */
    RendererBase();

    int SCR_WIDTH = 800;       ///< Default screen width.
    int SCR_HEIGHT = 600;      ///< Default screen height.
    int SCR_PIXELRATIO = 1.0f; ///< Default screen pixel ratio.

    uint32_t visibleActorCount = 0; ///< Count of currently visible actors.

    /**
    * @brief Resets the camera movement speed based on the specified actor.
    * @param act Pointer to the actor.
    */
    void resetCameraMoveSpeed(const iGameRenderer::Actor* act);

    /**
    * @brief Resets the camera position based on the specified actor.
    * @param act Pointer to the actor.
    */
    void resetCameraPosition(const iGameRenderer::Actor* act);
    
protected:
    iGameRenderer::Camera camera{
            igm::vec3{0.0f, 0.0f, 1.0f}};    ///< Camera object.
    iGameRenderer::Interactor interactor;    ///< Interactor object.
    igm::mat4 modelRotate = igm::mat4(1.0f); ///< Model rotation matrix.
    MVPMatrix mvp;                           ///< Model-View-Projection matrix.
    UniformBufferObject ubo;                 ///< Uniform buffer object.
    igm::vec3 backgroundColor = {0.8, 0.8, 0.8}; ///< Background color.
    std::vector<std::unique_ptr<iGameRenderer::Actor>>
            renderActors; ///< List of render actors.
    std::vector<std::unique_ptr<iGameRenderer::AxesActor>>
            axesActors; ///< List of axes actors.
    std::vector<std::unique_ptr<iGameRenderer::billboardTextActor>>
            billboardTextActors; ///< List of axes actors.
};

} // namespace iGameRenderer

#endif // OPENIGAME_IGAMERENDERERBASE_H
