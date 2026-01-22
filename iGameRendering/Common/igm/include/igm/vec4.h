/**
 * @file
 * @brief    Related basic data structures for four-dimensional vectors.
 * @author   Sumzeek
 * @date     4/12/2024
 * @version  v1.0.0
 * @par      Copyright(c): Hangzhou Dianzi University iGame Laboratory
 * @par      History:
 *	       v1.0.0: Sumzeek, 4/12/2024, first create this file\n
 */

#ifndef OPENIGAME_IGM_VEC4_H
#define OPENIGAME_IGM_VEC4_H

#include "common.h"
#include "vec2.h"
#include "vec3.h"

namespace igm
{

/**
 * A 4D vector class that supports various vector operations.
 */
class vec4 {
public:
    // Union allows the same memory location to be accessed using different member
    // names.
    union {
        float x, r, s; // Represents the first component of the vector.
    };
    union {
        float y, g, t; // Represents the second component of the vector.
    };
    union {
        float z, b, p; // Represents the third component of the vector.
    };
    union {
        float w, a, q; // Represents the fourth component of the vector.
    };

    /**
     * Default constructor. Initializes the vector to (0, 0, 0, 0).
     */
    vec4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}

    /**
     * Copy constructor.
     * @param other The vector to copy from.
     */
    vec4(const vec4& other) : x(other.x), y(other.y), z(other.z), w(other.w) {}

    /**
     * Constructor that initializes all components to the same value.
     * @param s The value to initialize all components with.
     */
    explicit vec4(float s) : x(s), y(s), z(s), w(s) {}

    /**
     * Constructor that initializes the vector with specified x, y, z, and w
     * values.
     * @param x The x component.
     * @param y The y component.
     * @param z The z component.
     * @param w The w component.
     */
    vec4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}

    /**
     * Constructor that initializes the vector with a vec2 and z, w values.
     * @param xy The vec2 to initialize the x and y components.
     * @param z The z component.
     * @param w The w component.
     */
    vec4(const vec2& xy, float z, float w) : x(xy.x), y(xy.y), z(z), w(w) {}

    /**
     * Constructor that initializes the vector with x value, a vec2, and w value.
     * @param x The x component.
     * @param yz The vec2 to initialize the y and z components.
     * @param w The w component.
     */
    vec4(float x, const vec2& yz, float w) : x(x), y(yz.x), z(yz.y), w(w) {}

    /**
     * Constructor that initializes the vector with x, y values, and a vec2.
     * @param x The x component.
     * @param y The y component.
     * @param zw The vec2 to initialize the z and w components.
     */
    vec4(float x, float y, const vec2& zw) : x(x), y(y), z(zw.x), w(zw.y) {}

    /**
     * Constructor that initializes the vector with a vec3 and w value.
     * @param xyz The vec3 to initialize the x, y, and z components.
     * @param w The w component.
     */
    vec4(const vec3& xyz, float w) : x(xyz.x), y(xyz.y), z(xyz.z), w(w) {}

    /**
     * Constructor that initializes the vector with x value and a vec3.
     * @param x The x component.
     * @param yzw The vec3 to initialize the y, z, and w components.
     */
    vec4(float x, const vec3& yzw) : x(x), y(yzw.x), z(yzw.y), w(yzw.z) {}

    /**
     * Stream insertion operator for easy output of the vector.
     * @param os The output stream.
     * @param v The vector to output.
     * @return The output stream.
     */
    friend std::ostream& operator<<(std::ostream& os, const vec4& v) {
        os << "(" << v[0] << ", " << v[1] << ", " << v[2] << ", " << v[3] << ")";
        return os;
    }

    /**
     * Assignment operator.
     * @param other The vector to assign from.
     * @return The assigned vector.
     */
    vec4& operator=(const vec4& other) {
        if (this != &other) {
            x = other.x;
            y = other.y;
            z = other.z;
            w = other.w;
        }
        return *this;
    }

    /**
     * Equality operator.
     * @param other The vector to compare with.
     * @return True if the vectors are equal, false otherwise.
     */
    bool operator==(const vec4& other) const {
        return x == other.x && y == other.y && z == other.z && w == other.w;
    }

    /**
     * Inequality operator.
     * @param other The vector to compare with.
     * @return True if the vectors are not equal, false otherwise.
     */
    bool operator!=(const vec4& other) const {
        return x != other.x || y != other.y || z != other.z || w != other.w;
    }

    /**
     * Addition operator.
     * @param other The vector to add.
     * @return A new vector that is the sum of the two vectors.
     */
    vec4 operator+(const vec4& other) const {
        return {x + other.x, y + other.y, z + other.z, w + other.w};
    }

    /**
   * Addition assignment operator.
   * @param other The vector to add.
   * @return The updated vector.
   */
    vec4& operator+=(const vec4& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        w += other.w;
        return *this;
    }

    /**
     * Subtraction operator.
     * @param other The vector to subtract.
     * @return A new vector that is the difference of the two vectors.
     */
    vec4 operator-(const vec4& other) const {
        return {x - other.x, y - other.y, z - other.z, w - other.w};
    }

    /**
     * Subtraction assignment operator.
     * @param other The vector to subtract.
     * @return The updated vector.
     */
    vec4& operator-=(const vec4& other) {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        w -= other.w;
        return *this;
    }

    /**
     * Scalar multiplication operator.
     * @param scalar The scalar to multiply by.
     * @return A new vector that is the product of the vector and the scalar.
     */
    vec4 operator*(const float& scalar) const {
        return {x * scalar, y * scalar, z * scalar, w * scalar};
    }

    /**
     * Scalar multiplication assignment operator.
     * @param scalar The scalar to multiply by.
     * @return The updated vector.
     */
    vec4& operator*=(const float& scalar) {
        x *= scalar;
        y *= scalar;
        z *= scalar;
        w *= scalar;
        return *this;
    }

    /**
     * Scalar division operator.
     * @param scalar The scalar to divide by.
     * @return A new vector that is the quotient of the vector and the scalar.
     */
    vec4 operator/(const float& scalar) const {
        return {x / scalar, y / scalar, z / scalar, w / scalar};
    }

    /**
     * Scalar division assignment operator.
     * @param scalar The scalar to divide by.
     * @return The updated vector.
     */
    vec4& operator/=(const float& scalar) {
        x /= scalar;
        y /= scalar;
        z /= scalar;
        w /= scalar;
        return *this;
    }

    /**
     * Component-wise multiplication operator.
     * @param other The vector to multiply by.
     * @return A new vector that is the component-wise product of the two vectors.
     */
    vec4 operator*(const vec4& other) const {
        return {x * other.x, y * other.y, z * other.z, w * other.w};
    }

    /**
     * Component-wise multiplication assignment operator.
     * @param other The vector to multiply by.
     * @return The updated vector.
     */
    vec4& operator*=(const vec4& other) {
        x *= other.x;
        y *= other.y;
        z *= other.z;
        w *= other.w;
        return *this;
    }

    /**
     * Negation operator.
     * @return A new vector that is the negation of the original vector.
     */
    vec4 operator-() const { return {-x, -y, -z, -w}; }

    /**
     * Subscript operator for non-const access.
     * @param index The index of the component (0 for x, 1 for y, 2 for z, 3 for
     * w).
     * @return A reference to the component.
     */
    float& operator[](int index) {
        assert(index >= 0 && index < 4);
        switch (index) {
            default:
            case 0:
                return x;
            case 1:
                return y;
            case 2:
                return z;
            case 3:
                return w;
        }
    }

    /**
     * Subscript operator for const access.
     * @param index The index of the component (0 for x, 1 for y, 2 for z, 3 for
     * w).
     * @return A const reference to the component.
     */
    const float& operator[](int index) const {
        assert(index >= 0 && index < 4);
        switch (index) {
            default:
            case 0:
                return x;
            case 1:
                return y;
            case 2:
                return z;
            case 3:
                return w;
        }
    }

public:
    /**
     * Returns a pointer to the data array of the vector.
     * @return A pointer to the first component.
     */
    float const* data() { return &x; }

    /**
     * Computes the length (magnitude) of the vector.
     * @return The length of the vector.
     */
    [[nodiscard]] float length() const {
        return std::sqrt(x * x + y * y + z * z + w * w);
    }

    /**
     * Normalizes the vector (makes it unit length).
     * @return The normalized vector.
     */
    vec4 normalize() {
        float length = this->length();
        x /= length;
        y /= length;
        z /= length;
        w /= length;
        return {this->x, this->y, this->z, this->w};
    }

    /**
     * Returns a normalized copy of the vector.
     * @return A new vector that is the normalized version of the original vector.
     */
    [[nodiscard]] vec4 normalized() const {
        float length = this->length();
        return {x / length, y / length, z / length, w / length};
    }
};

/**
 * Returns the component-wise minimum of two vectors.
 * @param v1 The first vector.
 * @param v2 The second vector.
 * @return A vector containing the minimum components of the input vectors.
 */
vec4 min(const vec4& v1, const vec4& v2);

/**
 * Returns the component-wise maximum of two vectors.
 * @param v1 The first vector.
 * @param v2 The second vector.
 * @return A vector containing the maximum components of the input vectors.
 */
vec4 max(const vec4& v1, const vec4& v2);

} // namespace igm

#endif // OPENIGAME_IGM_VEC4_H