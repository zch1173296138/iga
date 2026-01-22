/**
 * @file
 * @brief    Related basic data structures for 2×2 matrix.
 * @author   Sumzeek
 * @date     4/12/2024
 * @version  v1.0.0
 * @par      Copyright(c): Hangzhou Dianzi University iGame Laboratory
 * @par      History:
 *	       v1.0.0: Sumzeek, 4/12/2024, first create this file\n
 */

#ifndef OPENIGAME_IGM_MAT2_H
#define OPENIGAME_IGM_MAT2_H

#include "common.h"
#include "vec2.h"

namespace igm
{

/**
 * @brief 2×2 matrix class that supports basic matrix operations.
 */
class mat2 {
public:
    vec2 value[2]; /**< Array to hold the column vectors of the matrix. */

    /**
     * @brief Default constructor. Initializes matrix to identity matrix.
     */
    mat2() : value{} { setToIdentity(); }

    /**
     * @brief Constructor that initializes matrix with specified values.
     * @param x0 First column, first row value.
     * @param y0 First column, second row value.
     * @param x1 Second column, first row value.
     * @param y1 Second column, second row value.
     */
    mat2(const float& x0, const float& y0, const float& x1, const float& y1)
        : value{vec2(x0, y0), vec2(x1, y1)} {}

    /**
     * @brief Constructor that initializes matrix with given column vectors.
     * @param v0 First column vector.
     * @param v1 Second column vector.
     */
    mat2(const vec2& v0, const vec2& v1) : value{} {
        this->value[0] = v0;
        this->value[1] = v1;
    }

    /**
     * @brief Constructor that initializes matrix as a diagonal matrix.
     * @param diagonal The value to set on the diagonal.
     */
    explicit mat2(const float& diagonal) : value{} {
        this->value[0] = vec2(diagonal, 0);
        this->value[1] = vec2(0, diagonal);
    }

    /**
     * @brief Copy constructor.
     * @param other The matrix to copy from.
     */
    mat2(const mat2& other) : value{} {
        this->value[0] = other.value[0];
        this->value[1] = other.value[1];
    }

    /**
     * @brief Stream insertion operator for mat2.
     * @param os The output stream.
     * @param m The mat2 object to output.
     * @return Reference to the output stream.
     */
    friend std::ostream& operator<<(std::ostream& os, const mat2& m) {
        os << "[" << m[0][0] << ", " << m[1][0] << ",\n";
        os << " " << m[0][1] << ", " << m[1][1] << "]\n";
        return os;
    }

    /**
     * @brief Assignment operator.
     * @param other The mat2 object to assign from.
     * @return Reference to the assigned mat2 object.
     */
    mat2& operator=(const mat2& other) {
        if (this != &other) {
            this->value[0] = other[0];
            this->value[1] = other[1];
        }
        return *this;
    }

    /**
     * @brief Addition operator for mat2.
     * @param other The mat2 object to add.
     * @return Resultant mat2 object after addition.
     */
    mat2 operator+(const mat2& other) const {
        mat2 result;
        result[0] = this->value[0] + other[0];
        result[1] = this->value[1] + other[1];
        return result;
    }

    /**
     * @brief Addition assignment operator for mat2.
     * @param other The mat2 object to add.
     * @return Reference to the updated mat2 object.
     */
    mat2& operator+=(const mat2& other) {
        this->value[0] += other[0];
        this->value[1] += other[1];
        return *this;
    }

    /**
     * @brief Subtraction operator for mat2.
     * @param other The mat2 object to subtract.
     * @return Resultant mat2 object after subtraction.
     */
    mat2 operator-(const mat2& other) const {
        mat2 result;
        result[0] = this->value[0] - other[0];
        result[1] = this->value[1] - other[1];
        return result;
    }

    /**
     * @brief Subtraction assignment operator for mat2.
     * @param other The mat2 object to subtract.
     * @return Reference to the updated mat2 object.
     */
    mat2& operator-=(const mat2& other) {
        this->value[0] -= other[0];
        this->value[1] -= other[1];
        return *this;
    }

    /**
     * @brief Scalar multiplication operator for mat2.
     * @param scalar The scalar value to multiply.
     * @return Resultant mat2 object after scalar multiplication.
     */
    mat2 operator*(float scalar) const {
        mat2 result;
        result[0] = this->value[0] * scalar;
        result[1] = this->value[1] * scalar;
        return result;
    }

    /**
     * @brief Scalar multiplication assignment operator for mat2.
     * @param scalar The scalar value to multiply.
     * @return Reference to the updated mat2 object.
     */
    mat2& operator*=(const float& scalar) {
        this->value[0] *= scalar;
        this->value[1] *= scalar;
        return *this;
    }

    /**
     * @brief Matrix multiplication operator for mat2.
     * @param other The mat2 object to multiply.
     * @return Resultant mat2 object after matrix multiplication.
     */
    mat2 operator*(const mat2& other) const {
        mat2 result;
        for (int c = 0; c < 2; ++c) {
            for (int r = 0; r < 2; ++r) {
                result.value[c][r] =
                        value[0][r] * other.value[c][0] + value[1][r] * other.value[c][1];
            }
        }
        return result;
    }

    /**
     * @brief Matrix multiplication assignment operator for mat2.
     * @param other The mat2 object to multiply.
     * @return Reference to the updated mat2 object.
     */
    mat2& operator*=(const mat2& other) {
        mat2 result;
        for (int c = 0; c < 2; ++c) {
            for (int r = 0; r < 2; ++r) {
                result.value[c][r] =
                        value[0][r] * other.value[c][0] + value[1][r] * other.value[c][1];
            }
        }
        *this = result;
        return *this;
    }

    /**
     * @brief Subscript operator for accessing columns of the matrix.
     * @param index The index of the column (0 or 1).
     * @return Reference to the column vector.
     * @throws std::out_of_range if index is out of valid range.
     */
    vec2& operator[](int index) {
        if (index >= 0 && index < 2)
            return value[index];
        else
            throw std::out_of_range("igm Error: mat2 index out of range");
    }

    /**
     * @brief Subscript operator for accessing columns of the matrix (const
     * version).
     * @param index The index of the column (0 or 1).
     * @return Const reference to the column vector.
     * @throws std::out_of_range if index is out of valid range.
     */
    const vec2& operator[](int index) const {
        if (index >= 0 && index < 2)
            return value[index];
        else
            throw std::out_of_range("igm Error: mat2 index out of range");
    }

public:
    /**
     * @brief Get pointer to the underlying data of the matrix.
     * @return Pointer to the first element of the matrix.
     */
    float const* data() { return &value[0].x; }

    /**
     * @brief Set the matrix to be an identity matrix.
     */
    void setToIdentity();

    /**
     * @brief Compute the determinant of the matrix.
     * @return Determinant value.
     */
    [[nodiscard]] float determinant() const;

    /**
     * @brief Compute the adjoint (adjugate) of the matrix.
     * @return Adjoint matrix.
     * @note This method does not change the data of the matrix.
     */
    [[nodiscard]] mat2 adjoint() const;

    /**
     * @brief Compute the inverse of the matrix.
     * @return Inverse matrix.
     * @note This method does not change the data of the matrix.
     */
    [[nodiscard]] mat2 invert() const;

    /**
     * @brief Compute the transpose of the matrix.
     * @return Transposed matrix.
     * @note This method does not change the data of the matrix.
     */
    [[nodiscard]] mat2 transpose() const;
};

/**
 * @brief Calculates the determinant of a mat2.
 * @param m The mat2 object.
 * @return Determinant of the matrix.
 */
float determinant(const mat2& m);

/**
 * @brief Calculates the adjugate (adjoint) of a mat2.
 * @param m The mat2 object.
 * @return Adjugate of the matrix.
 */
mat2 adjoint(mat2& m);

/**
 * @brief Calculates the inverse of a mat2.
 * @param m The mat2 object.
 * @return Inverse of the matrix.
 */
mat2 invert(mat2& m);

/**
 * @brief Calculates the transpose of a mat2.
 * @param m The mat2 object.
 * @return Transpose of the matrix.
 */
mat2 transpose(mat2& m);
} // namespace igm

#endif // OPENIGAME_IGM_MAT2_H