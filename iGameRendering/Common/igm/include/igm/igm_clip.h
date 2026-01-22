/**
 * @file
 * @brief    Contains cutting-related usage of iGame Matrix.
 * @author   Sumzeek
 * @date     4/12/2024
 * @version  v1.0.0
 * @par      Copyright(c): Hangzhou Dianzi University iGame Laboratory
 * @par      History:
 *	       v1.0.0: Sumzeek, 4/12/2024, first create this file\n
 */

#ifndef OPENIGAME_IGM_IGMCLIP_H
#define OPENIGAME_IGM_IGMCLIP_H

#include "common.h"
#include "mat4.h"
#include "vec3.h"

namespace igm
{
/**
 * Performs a translation operation on the given 4×4 matrix.
 * @param m The original matrix to be translated.
 * @param v The translation vector.
 * @return A new matrix that represents the original matrix translated by the
 * vector.
 */
mat4 translate(mat4 const& m, vec3 const& v);

/**
 * Performs a rotation operation on the given 4×4 matrix.
 * @param m The original matrix to be rotated.
 * @param angle The angle of rotation in radians.
 * @param v The axis vector around which the rotation occurs.
 * @return A new matrix that represents the original matrix rotated by the given
 * angle around the axis vector.
 */
mat4 rotate(mat4 const& m, float angle, vec3 const& v);

/**
 * Creates a view matrix for a right-handed coordinate system.
 * @param eye The position of the camera.
 * @param center The point to look at.
 * @param up The up direction vector.
 * @return A view matrix for a right-handed coordinate system.
 */
mat4 lookAtRH(const vec3& eye, const vec3& center, const vec3& up);

/**
 * Creates a view matrix for a left-handed coordinate system.
 * @param eye The position of the camera.
 * @param center The point to look at.
 * @param up The up direction vector.
 * @return A view matrix for a left-handed coordinate system.
 */
mat4 lookAtLH(const vec3& eye, const vec3& center, const vec3& up);

/**
 * Creates a view matrix. The handedness of the coordinate system is
 * implementation-defined.
 * @param eye The position of the camera.
 * @param center The point to look at.
 * @param up The up direction vector.
 * @return A view matrix.
 * @note Default right-handed coordinate system
 */
mat4 lookAt(const vec3& eye, const vec3& center, const vec3& up);

/**
 * Creates a perspective projection matrix for a right-handed coordinate system
 * with a zero to one depth range.
 * @param fovy Field of view in the y direction, in radians.
 * @param aspect Aspect ratio, defined as width divided by height.
 * @param zNear The near clipping plane.
 * @param zFar The far clipping plane.
 * @return A perspective projection matrix.
 */
mat4 perspectiveRH_ZO(float fovy, float aspect, float zNear, float zFar);

/**
 * Creates a perspective projection matrix. The handedness of the coordinate
 * system and depth range are implementation-defined.
 * @param fovy Field of view in the y direction, in radians.
 * @param aspect Aspect ratio, defined as width divided by height.
 * @param zNear The near clipping plane.
 * @param zFar The far clipping plane.
 * @return A perspective projection matrix.
 * @note Default right-handed coordinate system
 */
mat4 perspective(float fovy, float aspect, float zNear, float zFar);

/**
 * Creates an orthogonal projection matrix for a right-handed coordinate system
 * with a normalized device coordinate depth range of -1 to 1.
 * @param left The coordinate for the left vertical clipping plane.
 * @param right The coordinate for the right vertical clipping plane.
 * @param bottom The coordinate for the bottom horizontal clipping plane.
 * @param top The coordinate for the top horizontal clipping plane.
 * @param zNear The near depth clipping plane.
 * @param zFar The far depth clipping plane.
 * @return An orthogonal projection matrix.
 */
mat4 orthoRH_NO(float left, float right, float bottom, float top, float zNear,
                float zFar);

/**
 * Computes an orthogonal matrix for given parameters. The handedness of the
 * coordinate system and depth range are implementation-defined.
 * @param left The coordinate for the left vertical clipping plane.
 * @param right The coordinate for the right vertical clipping plane.
 * @param bottom The coordinate for the bottom horizontal clipping plane.
 * @param top The coordinate for the top horizontal clipping plane.
 * @param zNear The near depth clipping plane.
 * @param zFar The far depth clipping plane.
 * @return An orthogonal projection matrix.
 */
mat4 ortho(float left, float right, float bottom, float top, float zNear,
           float zFar);
} // namespace igm

#endif // OPENIGAME_IGM_IGMCLIP_H
