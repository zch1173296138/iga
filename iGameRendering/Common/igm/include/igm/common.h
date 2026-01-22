/**
 * @file
 * @brief    Public functions used by iGame Matrix module.
 * @author   Sumzeek
 * @date     4/12/2024
 * @version  v1.0.0
 * @par      Copyright(c): Hangzhou Dianzi University iGame Laboratory
 * @par      History:
 *	       v1.0.0: Sumzeek, 4/12/2024, first create this file\n
 */

#ifndef OPENIGAME_IGM_COMMON_H
#define OPENIGAME_IGM_COMMON_H

#include <cassert>
#include <cmath> // Necessary for std::sqrt
#include <iostream>

/** Pi value used by iGame Matrix */
#define IGM_PI 3.14159265358979323846

namespace igm
{
/**
 * Converts an angle in degrees to radians.
 * @param degrees The angle in degrees.
 * @return The angle in radians.
 */
float radians(float degrees);

/**
 * Calculates the determinant of a 2×2 matrix.
 * @note The matrix is in column-major order.
 * @param a The element at the first row and first column.
 * @param b The element at the second row and first column.
 * @param c The element at the first row and second column.
 * @param d The element at the second row and second column.
 * @return The determinant of the 2×2 matrix.
 */
float determinant2x2(float a, float b, float c, float d);

/**
 * Calculates the determinant of a 3×3 matrix.
 * @note The matrix is in column-major order.
 * @param a1 The element at the first row and first column.
 * @param a2 The element at the second row and first column.
 * @param a3 The element at the third row and first column.
 * @param b1 The element at the first row and second column.
 * @param b2 The element at the second row and second column.
 * @param b3 The element at the third row and second column.
 * @param c1 The element at the first row and third column.
 * @param c2 The element at the second row and third column.
 * @param c3 The element at the third row and third column.
 * @return The determinant of the 3×3 matrix.
 */
float determinant3x3(float a1, float a2, float a3, float b1, float b2, float b3,
                     float c1, float c2, float c3);
} // namespace igm

#endif // OPENIGAME_IGM_COMMON_H