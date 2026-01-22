/**
* @file
* @brief    Expose renderer interaction methods.
* @details  iGameRendering module.
* @version  v1.0.0
* @date     5/6/2024
* @author   m_ky
* @par Copyright(c): Hangzhou Dianzi University iGame Laboratory
* @par History:
*    v1.0.0: m_ky, 5/6/2024, first create this file\n
*/

#ifndef OPENIGAME_IGAMERENDERERINTERACTOR_H
#define OPENIGAME_IGAMERENDERERINTERACTOR_H

#include "iGameRendererCommon.h"

namespace iGameRenderer
{

/**
* @class Interactor
* @brief Handles interaction events and manages the camera and model
* transformations.
*/
class Interactor {
public:
    int* width;            ///< Pointer to the width of the rendering window.
    int* height;           ///< Pointer to the height of the rendering window.
    int* devicePixelRatio; ///< Pointer to the device pixel ratio.
    iGameRenderer::Camera* camera; ///< Pointer to the camera object.
    igm::mat4* modelRotate;        ///< Pointer to the model rotation matrix.
    const iGameRenderer::MVPMatrix* mvp; ///< Pointer to the MVP matrix.

private:
    iGameRenderer::MouseButton mouseMode; ///< Current mouse button mode.
    iGameRenderer::EditMode editMode =
            MODELVIEW;    ///< Current edit mode, default is MODELVIEW.
    igm::vec2 oldPoint2D; ///< Previous 2D point for mouse events.
    igm::vec2 newPoint2D; ///< Current 2D point for mouse events.

    float firstActorRadius = 0.0f; ///< Radius of the first actor.
    igm::vec3 firstActorCenter =
            igm::vec3(0.0f);       ///< Center of the first actor.
    float cameraScaleSpeed = 0.1f; ///< Camera scaling speed.
    float cameraMoveSpeed = 1.0f;  ///< Camera movement speed.
    igm::vec4 plane[6];            ///< Array of clipping planes.
    int planeSize = 0;             ///< Number of clipping planes.
    bool isFramePick = false;
    igm::vec3 rayStartPoint;
    igm::vec3 rayDir;

public:
    /**
    * @brief Default constructor.
    */
    Interactor();

    /**
    * @brief Handles mouse press events.
    * @param _eventX X coordinate of the mouse event.
    * @param _eventY Y coordinate of the mouse event.
    * @param mouseMode The mouse button mode.
    */
    void mousePressEvent(int _eventX, int _eventY,
                         iGameRenderer::MouseButton mouseMode);

    /**
    * @brief Handles mouse move events.
    * @param _eventX X coordinate of the mouse event.
    * @param _eventY Y coordinate of the mouse event.
    */
    void mouseMoveEvent(int _eventX, int _eventY);

    /**
    * @brief Handles mouse release events.
    * @param _eventX X coordinate of the mouse event.
    * @param _eventY Y coordinate of the mouse event.
    */
    void mouseReleaseEvent(int _eventX, int _eventY);

    /**
    * @brief Handles mouse wheel events.
    * @param delta The wheel scroll amount.
    */
    void wheelEvent(double delta);

    /**
    * @brief Resets the camera movement speed based on the actor's center and
    * radius.
    * @param center Center of the actor.
    * @param radius Radius of the actor.
    */
    void resetCameraMoveSpeed(const igm::vec3& center, const float& radius);

    /**
    * @brief Sets the first actor's center and radius.
    * @param center Center of the actor.
    * @param radius Radius of the actor.
    */
    void setFirstActor(const igm::vec3& center, const float& radius);

    /**
    * @brief Computes the clipping planes for a given frame.
    * @param x1 X coordinate of the first point.
    * @param y1 Y coordinate of the first point.
    * @param x2 X coordinate of the second point.
    * @param y2 Y coordinate of the second point.
    */
    void getFramePlane(float x1, float y1, float x2, float y2);

    /**
    * @brief Converts a 4D world coordinate to a 3D point.
    * @param point 4D world coordinate.
    * @return 3D point.
    */
    igm::vec3 get3DPointFromWorldAxes(igm::vec4 point);

    void updatePickRay(float x, float y);

    /**
    * @brief Returns the current edit mode.
    * @return Current edit mode.
    */
    iGameRenderer::EditMode getEditMode() { return this->editMode; }

    /**
    * @brief Sets the edit mode.
    * @param m The new edit mode.
    */
    void setEditMode(EditMode m) { this->editMode = m; }

    /**
    * @brief Returns the clipping planes.
    * @return Pointer to the array of clipping planes.
    */
    igm::vec4* getPlane() { return this->plane; }

    /**
    * @brief Returns the number of clipping planes.
    * @return Number of clipping planes.
    */
    int getPlaneSize() { return this->planeSize; }

    /**
    * @brief Sets the number of clipping planes.
    * @param n The new number of clipping planes.
    */
    void setPlaneSize(int n) { this->planeSize = n; }
    bool getIsFramePick() { return this->isFramePick; }
    igm::vec3 getRayStartPoint() { return this->rayStartPoint; }
    igm::vec3 getRayDir() { return this->rayDir; }

    /**
    * @brief Returns the radius of the first actor.
    * @return Radius of the first actor.
    */
    [[nodiscard]] inline float getFirstActorRadius() {
        return firstActorRadius;
    }

    /**
    * @brief Returns the center of the first actor.
    * @return Center of the first actor.
    */
    [[nodiscard]] inline igm::vec3 getFirstActorCenter() {
        return firstActorCenter;
    }

    /**
    * @brief Sets the camera scale speed.
    * @param speed New camera scale speed.
    */
    inline void setCameraScaleSpeed(float speed) { cameraScaleSpeed = speed; }

    /**
    * @brief Sets the camera move speed.
    * @param speed New camera move speed.
    */
    inline void setCameraMoveSpeed(float speed) { cameraMoveSpeed = speed; }

private:
    /**
    * @brief Performs model rotation.
    */
    void modelRotation();

    /**
    * @brief Performs view translation.
    */
    void viewTranslation();

    /**
    * @brief Maps 2D screen coordinates to a 3D sphere.
    * @param old_v3D Previous 3D vector.
    * @param new_v3D New 3D vector.
    */
    void MapToSphere(igm::vec3& old_v3D, igm::vec3& new_v3D);

    /**
    * @brief Updates the camera movement speed based on the actor's center and
    * radius.
    * @param center Center of the actor.
    * @param radius Radius of the actor.
    */
    void updateCameraMoveSpeed(const igm::vec3& center, const float& radius);
};

} // namespace iGameRenderer

#endif // OPENIGAME_IGAMERENDERERINTERACTOR_H
