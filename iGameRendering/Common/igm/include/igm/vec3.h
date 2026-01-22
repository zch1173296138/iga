/**
 * @file
 * @brief    Related basic data structures for three-dimensional vectors.
 * @author   Sumzeek
 * @date     4/12/2024
 * @version  v1.0.0
 * @par      Copyright(c): Hangzhou Dianzi University iGame Laboratory
 * @par      History:
 *	       v1.0.0: Sumzeek, 4/12/2024, first create this file\n
 */

#ifndef OPENIGAME_IGM_VEC3_H
#define OPENIGAME_IGM_VEC3_H

#include "common.h"
#include "vec2.h"

namespace igm
{

/**
 * A 3D vector class that supports various vector operations.
 */
class vec3 {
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

    /**
     * Default constructor. Initializes the vector to (0, 0, 0).
     */
    vec3() : x(0.0f), y(0.0f), z(0.0f) {}

    /**
     * Copy constructor.
     * @param other The vector to copy from.
     */
    vec3(const vec3& other) : x(other.x), y(other.y), z(other.z) {}

    /**
     * Constructor that initializes all components to the same value.
     * @param s The value to initialize all components with.
     */
    explicit vec3(float s) : x(s), y(s), z(s) {}

    /**
     * Constructor that initializes the vector with specified x, y, and z values.
     * @param x The x component.
     * @param y The y component.
     * @param z The z component.
     */
    vec3(float x, float y, float z) : x(x), y(y), z(z) {}

    /**
     * Constructor that initializes the vector with a vec2 and a z value.
     * @param xy The vec2 to initialize the x and y components.
     * @param z The z component.
     */
    vec3(const vec2& xy, float z) : x(xy.x), y(xy.y), z(z) {}

    /**
     * Constructor that initializes the vector with an x value and a vec2.
     * @param x The x component.
     * @param yz The vec2 to initialize the y and z components.
     */
    vec3(float x, const vec2& yz) : x(x), y(yz.x), z(yz.y) {}

    /**
     * Stream insertion operator for easy output of the vector.
     * @param os The output stream.
     * @param v The vector to output.
     * @return The output stream.
     */
    friend std::ostream& operator<<(std::ostream& os, const vec3& v) {
        os << "(" << v[0] << ", " << v[1] << ", " << v[2] << ")";
        return os;
    }

    /**
     * Assignment operator.
     * @param other The vector to assign from.
     * @return The assigned vector.
     */
    vec3& operator=(const vec3& other) {
        if (this != &other) {
            x = other.x;
            y = other.y;
            z = other.z;
        }
        return *this;
    }

    /**
     * Equality operator.
     * @param other The vector to compare with.
     * @return True if the vectors are equal, false otherwise.
     */
    bool operator==(const vec3& other) const {
        return x == other.x && y == other.y && z == other.z;
    }

    /**
     * Inequality operator.
     * @param other The vector to compare with.
     * @return True if the vectors are not equal, false otherwise.
     */
    bool operator!=(const vec3& other) const {
        return x != other.x || y != other.y || z != other.z;
    }

    /**
     * Addition operator.
     * @param other The vector to add.
     * @return A new vector that is the sum of the two vectors.
     */
    vec3 operator+(const vec3& other) const {
        return {x + other.x, y + other.y, z + other.z};
    }

    /**
     * Addition assignment operator.
     * @param other The vector to add.
     * @return The updated vector.
     */
    vec3& operator+=(const vec3& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    /**
     * Subtraction operator.
     * @param other The vector to subtract.
     * @return A new vector that is the difference of the two vectors.
     */
    vec3 operator-(const vec3& other) const {
        return {x - other.x, y - other.y, z - other.z};
    }

    /**
     * Subtraction assignment operator.
     * @param other The vector to subtract.
     * @return The updated vector.
     */
    vec3& operator-=(const vec3& other) {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }

    /**
     * Scalar multiplication operator.
     * @param scalar The scalar to multiply by.
     * @return A new vector that is the product of the vector and the scalar.
     */
    vec3 operator*(const float& scalar) const {
        return {x * scalar, y * scalar, z * scalar};
    }

    /**
     * Scalar multiplication assignment operator.
     * @param scalar The scalar to multiply by.
     * @return The updated vector.
     */
    vec3& operator*=(const float& scalar) {
        x *= scalar;
        y *= scalar;
        z *= scalar;
        return *this;
    }

    /**
     * Scalar division operator.
     * @param scalar The scalar to divide by.
     * @return A new vector that is the quotient of the vector and the scalar.
     */
    vec3 operator/(const float& scalar) const {
        return {x / scalar, y / scalar, z / scalar};
    }

    /**
     * Scalar division assignment operator.
     * @param scalar The scalar to divide by.
     * @return The updated vector.
     */
    vec3& operator/=(const float& scalar) {
        x /= scalar;
        y /= scalar;
        z /= scalar;
        return *this;
    }

    /**
     * Component-wise multiplication operator.
     * @param other The vector to multiply by.
     * @return A new vector that is the component-wise product of the two vectors.
     */
    vec3 operator*(const vec3& other) const {
        return {x * other.x, y * other.y, z * other.z};
    }

    /**
     * Component-wise multiplication assignment operator.
     * @param other The vector to multiply by.
     * @return The updated vector.
     */
    vec3& operator*=(const vec3& other) {
        x *= other.x;
        y *= other.y;
        z *= other.z;
        return *this;
    }

    /**
     * Negation operator.
     * @return A new vector that is the negation of the original vector.
     */
    vec3 operator-() const { return {-x, -y, -z}; }

    /**
     * Subscript operator for non-const access.
     * @param index The index of the component (0 for x, 1 for y, 2 for z).
     * @return A reference to the component.
     */
    float& operator[](int index) {
        assert(index >= 0 && index < 3);
        switch (index) {
            default:
            case 0:
                return x;
            case 1:
                return y;
            case 2:
                return z;
        }
    }

    /**
     * Subscript operator for const access.
     * @param index The index of the component (0 for x, 1 for y, 2 for z).
     * @return A const reference to the component.
     */
    const float& operator[](int index) const {
        assert(index >= 0 && index < 3);
        switch (index) {
            default:
            case 0:
                return x;
            case 1:
                return y;
            case 2:
                return z;
        }
    }

public:
    /**
     * Returns a pointer to the underlying data.
     * @return A pointer to the first element of the vector.
     */
    float const* data() { return &x; }

    /**
     * Computes the length (magnitude) of the vector.
     * @return The length of the vector.
     */
    [[nodiscard]] float length() const {
        return std::sqrt(x * x + y * y + z * z);
    }

    /**
     * Normalizes the vector in place.
     * @return A reference to the normalized vector.
     */
    vec3 normalize() {
        float length = this->length();
        x /= length;
        y /= length;
        z /= length;
        return *this;
    }

    /**
     * Returns a normalized copy of the vector.
     * @return A new vector that is the normalized version of the original vector.
     */
    [[nodiscard]] vec3 normalized() const {
        float length = this->length();
        return {x / length, y / length, z / length};
    }

    /**
     * Computes the dot product with another vector.
     * @param other The vector to compute the dot product with.
     * @return The dot product.
     */
    [[nodiscard]] float dot(const vec3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }

    /**
     * Computes the cross product with another vector.
     * @param other The vector to compute the cross product with.
     * @return A new vector that is the cross product of the two vectors.
     */
    [[nodiscard]] vec3 cross(const vec3& other) {
        float newX = y * other.z - z * other.y;
        float newY = z * other.x - x * other.z;
        float newZ = x * other.y - y * other.x;
        return {newX, newY, newZ};
    }
};

/**
 * Returns the component-wise minimum of two vectors.
 * @param v1 The first vector.
 * @param v2 The second vector.
 * @return A vector containing the minimum components of the input vectors.
 */
vec3 min(const vec3& v1, const vec3& v2);

/**
 * Returns the component-wise maximum of two vectors.
 * @param v1 The first vector.
 * @param v2 The second vector.
 * @return A vector containing the maximum components of the input vectors.
 */
vec3 max(const vec3& v1, const vec3& v2);

/**
 * Computes the dot product of two vectors.
 * @param v1 The first vector.
 * @param v2 The second vector.
 * @return The dot product.
 */
float dot(const vec3& v1, const vec3& v2);

/**
 * Computes the cross product of two vectors.
 * @param v1 The first vector.
 * @param v2 The second vector.
 * @return A new vector that is the cross product of the two vectors.
 */
vec3 cross(const vec3& v1, const vec3& v2);

} // namespace igm

namespace std
{

/**
 * Hash function specialization for the vec3 class, allowing it to be used in
 * unordered containers.
 */
template<>
struct hash<igm::vec3> {
    /**
   * Computes the hash value for a vec3.
   * @param v The vector to hash.
   * @return The hash value.
   */
    size_t operator()(const igm::vec3& v) const {
        size_t h1 = std::hash<float>()(v.x);
        size_t h2 = std::hash<float>()(v.y);
        size_t h3 = std::hash<float>()(v.z);
        return ((h1 ^ (h2 << 1)) >> 1) ^ (h3 << 1);
    }
};

} // namespace std

#endif // OPENIGAME_IGM_VEC3_H