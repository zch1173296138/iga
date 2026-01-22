/**
* @file
* @brief    Camera operations for rendering scenes.
* @details  iGameRendering module.
* @version  v1.0.0
* @date     4/13/2024
* @author   Sumzeek
* @par Copyright(c): Hangzhou Dianzi University iGame Laboratory
* @par History:
*    v1.0.0: Sumzeek, 4/13/2024, first create this file\n
*/

#ifndef OPENIGAME_IGAMERENDERERCAMERA_H
#define OPENIGAME_IGAMERENDERERCAMERA_H

#include "igm/igm.h"
#include "igm/igm_clip.h"

namespace iGameRenderer
{

/**
* @class Camera
* @brief Handles camera operations for rendering scenes, including position,
* orientation, and input processing.
*/
class Camera {
private:
    /**
    * @enum Camera_Movement
    * @brief Defines several possible options for camera movement. Used as
    * abstraction to stay away from window-system specific input methods.
    */
    enum Camera_Movement { FORWARD, BACKWARD, LEFT, RIGHT, UP, DOWN };

    // Default camera values
    const float YAW = -90.0f;       ///< Default yaw angle.   localRotationY
    const float PITCH = 0.0f;       ///< Default pitch angle. localRotationX
    const float SPEED = 2.5f;       ///< Default movement speed.
    const float SENSITIVITY = 0.1f; ///< Default mouse sensitivity.
    const float ZOOM = 45.0f;       ///< Default zoom level.

private:
    // Camera attributes
    igm::vec3 Position; ///< Position of the camera.
    igm::vec3 Front;    ///< Front vector of the camera.
    igm::vec3 Up;       ///< Up vector of the camera.
    igm::vec3 Right;    ///< Right vector of the camera.
    igm::vec3 WorldUp;  ///< World up vector.

    // Euler angles
    float Yaw;   ///< Yaw angle.
    float Pitch; ///< Pitch angle.

    // Camera options
    float MovementSpeed;    ///< Movement speed.
    float MouseSensitivity; ///< Mouse sensitivity.
    float Zoom;             ///< Zoom level.

    // View matrix
    igm::mat4 viewMatrix = igm::mat4(1.0f); ///< View matrix.

public:
    /**
    * @brief Constructor with vectors, initializes with default right-hand
    * (OpenGL) coordinate system.
    * @param position Initial position of the camera.
    * @param up Initial up vector of the camera.
    */
    explicit Camera(igm::vec3 position = igm::vec3(0.0f, 0.0f, 0.0f),
                    igm::vec3 up = igm::vec3(0.0f, 1.0f, 0.0f))
        : Front(igm::vec3(0.0f, 0.0f, -1.0f)), MovementSpeed(SPEED),
          MouseSensitivity(SENSITIVITY), Zoom(ZOOM) {
        Position = position;
        WorldUp = up;
        Yaw = YAW;
        Pitch = PITCH;
        updateCameraVectors();
    }

    /**
    * @brief Constructor with scalar values.
    * @param posX X coordinate of the initial position.
    * @param posY Y coordinate of the initial position.
    * @param posZ Z coordinate of the initial position.
    * @param upX X coordinate of the up vector.
    * @param upY Y coordinate of the up vector.
    * @param upZ Z coordinate of the up vector.
    * @param yaw Initial yaw angle.
    * @param pitch Initial pitch angle.
    */
    Camera(float posX, float posY, float posZ, float upX, float upY, float upZ,
           float yaw, float pitch)
        : Front(igm::vec3(0.0f, 0.0f, -1.0f)), MovementSpeed(SPEED),
          MouseSensitivity(SENSITIVITY), Zoom(ZOOM) {
        Position = igm::vec3(posX, posY, posZ);
        WorldUp = igm::vec3(upX, upY, upZ);
        Yaw = yaw;
        Pitch = pitch;
        updateCameraVectors();
    }

    /**
    * @brief Sets the camera position.
    * @param pos New position of the camera.
    */
    void SetCamaraPos(igm::vec3 pos) {
        Position = pos;
        updateCameraVectors();
    }

    /**
    * @brief Sets the camera position using scalar values.
    * @param x X coordinate of the new position.
    * @param y Y coordinate of the new position.
    * @param z Z coordinate of the new position.
    */
    void SetCamaraPos(float x, float y, float z) {
        Position = {x, y, z};
        updateCameraVectors();
    }

    /**
    * @brief Returns the camera position.
    * @return Current position of the camera.
    */
    igm::vec3 GetCamaraPos() const { return Position; }

    /**
    * @brief Returns the camera up vector.
    * @return Current up vector of the camera.
    */
    igm::vec3 GetCamaraUp() const { return Up; }

    /**
    * @brief Returns the view matrix calculated using Euler Angles and the LookAt
    * Matrix.
    * @return Current view matrix.
    */
    igm::mat4 GetViewMatrix() { return viewMatrix; }

    /**
    * @brief Processes input received from any keyboard-like input system.
    * @param direction Direction of the camera movement.
    * @param deltaTime Time elapsed since the last frame.
    */
    void ProcessKeyboard(Camera_Movement direction, float deltaTime) {
        float velocity = MovementSpeed * deltaTime;
        float origin_y = Position.y;
        if (direction == FORWARD) {
            Position += Front * velocity;
            Position.y = origin_y;
        }
        if (direction == BACKWARD) {
            Position -= Front * velocity;
            Position.y = origin_y;
        }
        if (direction == LEFT) Position -= Right * velocity;
        if (direction == RIGHT) Position += Right * velocity;
        if (direction == UP) Position.y += velocity;
        if (direction == DOWN) Position.y -= velocity;
    }

    /**
    * @brief Processes input received from a mouse input system.
    * @param xoffset Offset in the x direction.
    * @param yoffset Offset in the y direction.
    * @param constrainPitch Whether to constrain the pitch angle.
    */
    void ProcessMouseMovement(float xoffset, float yoffset,
                              bool constrainPitch = true) {
        xoffset *= MouseSensitivity;
        yoffset *= MouseSensitivity;

        Yaw += xoffset;
        Pitch += yoffset;

        // Make sure that when pitch is out of bounds, screen doesn't get flipped
        if (constrainPitch) {
            if (Pitch > 89.0f) Pitch = 89.0f;
            if (Pitch < -89.0f) Pitch = -89.0f;
        }

        // Update Front, Right and Up Vectors using the updated Euler angles
        updateCameraVectors();
    }

    /**
    * @brief Processes input received from a mouse scroll-wheel event.
    * @param yoffset Offset in the vertical wheel-axis.
    */
    void ProcessMouseScroll(float yoffset) {
        Zoom -= (float) yoffset;
        if (Zoom < 1.0f) Zoom = 1.0f;
        if (Zoom > 45.0f) Zoom = 45.0f;
    }

    /**
    * @brief Moves the camera along the XY plane.
    * @param offsetX Offset in the x direction.
    * @param offsetY Offset in the y direction.
    */
    void moveXY(float offsetX, float offsetY) {
        Position += igm::vec3{offsetX, offsetY, 0.0f};
        updateCameraVectors();
    }

    /**
    * @brief Moves the camera along the Z axis.
    * @param offsetZ Offset in the z direction.
    */
    void moveZ(float offsetZ) {
        Position.z += offsetZ;
        updateCameraVectors();
    }

    void SetViewMatrix(igm::mat4& _viewMatrix) {
        this->viewMatrix = _viewMatrix;
        igm::mat4 inv_view = _viewMatrix.invert();
        Position = igm::vec3(inv_view[0][3], inv_view[1][3], inv_view[2][3]);
        updateCameraVectors();
    }

private:
    /**
    * @brief Calculates the front vector from the Camera's (updated) Euler
    * Angles.
    */
    void updateCameraVectors() {
        // Calculate the new Front vector
        igm::vec3 front;
        front.x = cos(igm::radians(Yaw)) * cos(igm::radians(Pitch));
        front.y = sin(igm::radians(Pitch));
        front.z = sin(igm::radians(Yaw)) * cos(igm::radians(Pitch));
        Front = front.normalize();
        // Also re-calculate the Right and Up vector
        Right = (igm::cross(Front, WorldUp))
                        .normalized(); // Normalize the vectors, because their length
        // gets closer to 0 the more you look up or down
        // which results in slower movement.
        Up = (igm::cross(Right, Front)).normalized();

        viewMatrix = igm::lookAt(Position, Position + Front, Up);
    }
};

} // namespace iGameRenderer

#endif // OPENIGAME_IGAMERENDERERCAMERA_H
