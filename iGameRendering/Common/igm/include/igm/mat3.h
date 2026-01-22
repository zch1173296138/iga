/**
 * @file
 * @brief    Related basic data structures for 3×3 matrix.
 * @author   Sumzeek
 * @date     4/12/2024
 * @version  v1.0.0
 * @par      Copyright(c): Hangzhou Dianzi University iGame Laboratory
 * @par      History:
 *	       v1.0.0: Sumzeek, 4/12/2024, first create this file\n
 */

#ifndef OPENIGAME_IGM_MAT3_H
#define OPENIGAME_IGM_MAT3_H

#include "common.h"
#include "vec3.h"

namespace igm
{

/**
 * @brief 3×3 matrix class that supports basic matrix operations.
 */
class mat3 {
public:
    vec3 value[3]; /**< Array to hold the column vectors of the matrix. */

    /**
     * @brief Default constructor. Initializes matrix to identity matrix.
     */
    mat3() : value{} { setToIdentity(); }

    /**
     * @brief Constructor that initializes matrix with specified values.
     * @param x0 First column, first row value.
     * @param y0 First column, second row value.
     * @param z0 First column, third row value.
     * @param x1 Second column, first row value.
     * @param y1 Second column, second row value.
     * @param z1 Second column, third row value.
     * @param x2 Third column, first row value.
     * @param y2 Third column, second row value.
     * @param z2 Third column, third row value.
     */
    mat3(const float& x0, const float& y0, const float& z0, const float& x1,
         const float& y1, const float& z1, const float& x2, const float& y2,
         const float& z2)
        : value{vec3(x0, y0, z0), vec3(x1, y1, z1), vec3(x2, y2, z2)} {}

    /**
     * @brief Constructor that initializes matrix with given column vectors.
     * @param v0 First column vector.
     * @param v1 Second column vector.
     * @param v2 Third column vector.
     */
    mat3(const vec3& v0, const vec3& v1, const vec3& v2) : value{} {
        this->value[0] = v0;
        this->value[1] = v1;
        this->value[2] = v2;
    }

    /**
     * @brief Constructor that initializes matrix as a diagonal matrix.
     * @param diagonal The value to set on the diagonal.
     */
    explicit mat3(const float& diagonal) : value{} {
        this->value[0] = vec3(diagonal, 0, 0);
        this->value[1] = vec3(0, diagonal, 0);
        this->value[2] = vec3(0, 0, diagonal);
    }

    /**
     * @brief Copy constructor.
     * @param other The matrix to copy from.
     */
    mat3(const mat3& other) : value{} {
        this->value[0] = other.value[0];
        this->value[1] = other.value[1];
        this->value[2] = other.value[2];
    }

    /**
     * @brief Stream insertion operator for mat3.
     * @param os The output stream.
     * @param m The mat3 object to output.
     * @return Reference to the output stream.
     */
    friend std::ostream& operator<<(std::ostream& os, const mat3& m) {
        os << "[" << m[0][0] << ", " << m[1][0] << ", " << m[2][0] << ", " << "\n";
        os << " " << m[0][1] << ", " << m[1][1] << ", " << m[2][1] << ", " << "\n";
        os << " " << m[0][2] << ", " << m[1][2] << ", " << m[2][2] << ", " << "]\n";
        return os;
    }

    /**
     * @brief Assignment operator.
     * @param other The mat3 object to assign from.
     * @return Reference to the assigned mat3 object.
     */
    mat3& operator=(const mat3& other) {
        if (this != &other) {
            this->value[0] = other[0];
            this->value[1] = other[1];
            this->value[2] = other[2];
        }
        return *this;
    }

    /**
     * @brief Addition operator for mat3.
     * @param other The mat3 object to add.
     * @return Resultant mat3 object after addition.
     */
    mat3 operator+(const mat3& other) const {
        mat3 result;
        result[0] = this->value[0] + other[0];
        result[1] = this->value[1] + other[1];
        result[2] = this->value[2] + other[2];
        return result;
    }

    /**
     * @brief Addition assignment operator for mat3.
     * @param other The mat3 object to add.
     * @return Reference to the updated mat3 object.
     */
    mat3& operator+=(const mat3& other) {
        this->value[0] += other[0];
        this->value[1] += other[1];
        this->value[2] += other[2];
        return *this;
    }

    /**
     * @brief Subtraction operator for mat3.
     * @param other The mat3 object to subtract.
     * @return Resultant mat3 object after subtraction.
     */
    mat3 operator-(const mat3& other) const {
        mat3 result;
        result[0] = this->value[0] - other[0];
        result[1] = this->value[1] - other[1];
        result[2] = this->value[2] - other[2];
        return result;
    }

    /**
     * @brief Subtraction assignment operator for mat3.
     * @param other The mat3 object to subtract.
     * @return Reference to the updated mat3 object.
     */
    mat3& operator-=(const mat3& other) {
        this->value[0] -= other[0];
        this->value[1] -= other[1];
        this->value[2] -= other[2];
        return *this;
    }

    /**
     * @brief Scalar multiplication operator for mat3.
     * @param scalar The scalar value to multiply.
     * @return Resultant mat3 object after scalar multiplication.
     */
    mat3 operator*(float scalar) const {
        mat3 result;
        result[0] = this->value[0] * scalar;
        result[1] = this->value[0] * scalar;
        result[2] = this->value[0] * scalar;
        return result;
    }

    /**
     * @brief Scalar multiplication assignment operator for mat3.
     * @param scalar The scalar value to multiply.
     * @return Reference to the updated mat3 object.
     */
    mat3& operator*=(const float& scalar) {
        this->value[0] *= scalar;
        this->value[1] *= scalar;
        this->value[2] *= scalar;
        return *this;
    }

    /**
     * @brief Matrix multiplication operator for mat3.
     * @param other The mat3 object to multiply.
     * @return Resultant mat3 object after matrix multiplication.
     */
    mat3 operator*(const mat3& other) const {
        mat3 result;
        for (int c = 0; c < 3; ++c) {
            for (int r = 0; r < 3; ++r) {
                result.value[c][r] = value[0][r] * other.value[c][0] +
                                     value[1][r] * other.value[c][1] +
                                     value[2][r] * other.value[c][2];
            }
        }
        return result;
    }

    /**
     * @brief Matrix multiplication assignment operator for mat3.
     * @param other The mat3 object to multiply.
     * @return Reference to the updated mat3 object.
     */
    mat3& operator*=(const mat3& other) {
        mat3 result;
        for (int c = 0; c < 3; ++c) {
            for (int r = 0; r < 3; ++r) {
                result.value[c][r] = value[0][r] * other.value[c][0] +
                                     value[1][r] * other.value[c][1] +
                                     value[2][r] * other.value[c][2];
            }
        }
        *this = result;
        return *this;
    }

    /**
     * @brief Subscript operator to access columns of the mat3.
     * @param index The column index (0-2).
     * @return Reference to the column vector at the specified index.
     * @throw std::out_of_range if index is out of range.
     */
    vec3& operator[](int index) {
        if (index >= 0 && index < 3)
            return value[index];
        else
            throw std::out_of_range("igm Error: mat3 index out of range");
    }

    /**
     * @brief Const subscript operator to access columns of the mat3.
     * @param index The column index (0-2).
     * @return Const reference to the column vector at the specified index.
     * @throw std::out_of_range if index is out of range.
     */
    const vec3& operator[](int index) const {
        if (index >= 0 && index < 3)
            return value[index];
        else
            throw std::out_of_range("igm Error: mat3 index out of range");
    }

    /**
     * @brief Accessor function to retrieve the underlying data array.
     * @return Pointer to the data array storing column vectors.
     */
    float const* data() { return &value[0].x; }

    /**
     * @brief Sets the matrix to an identity matrix.
     */
    void setToIdentity();

    /**
     * @brief Calculates the determinant of the matrix.
     * @return Determinant of the matrix.
     */
    [[nodiscard]] float determinant() const;

    /**
     * @brief Calculates the adjugate (adjoint) of the matrix.
     * @return Adjugate of the matrix.
     * @note This method does not change the data of the matrix.
     */
    [[nodiscard]] mat3 adjoint() const;

    /**
     * @brief Calculates the inverse of the matrix.
     * @return Inverse of the matrix.
     * @note This method does not change the data of the matrix.
     */
    [[nodiscard]] mat3 invert() const;

    /**
     * @brief Calculates the transpose of the matrix.
     * @return Transpose of the matrix.
     * @note This method does not change the data of the matrix.
     */
    [[nodiscard]] mat3 transpose() const;
};

/**
 * @brief Calculates the determinant of a mat3.
 * @param m The mat3 object.
 * @return Determinant of the matrix.
 */
float determinant(const mat3& m);

/**
 * @brief Calculates the adjugate (adjoint) of a mat3.
 * @param m The mat3 object.
 * @return Adjugate of the matrix.
 */
mat3 adjoint(mat3& m);

/**
 * @brief Calculates the inverse of a mat3.
 * @param m The mat3 object.
 * @return Inverse of the matrix.
 */
mat3 invert(mat3& m);

/**
 * @brief Calculates the transpose of a mat3.
 * @param m The mat3 object.
 * @return Transpose of the matrix.
 */
mat3 transpose(mat3& m);

} // namespace igm

#endif // OPENIGAME_IGM_MAT3_H