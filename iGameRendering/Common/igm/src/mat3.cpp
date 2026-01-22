//
// Created by Sumzeek on 4/19/2024.
//

#include "igm/mat3.h"

namespace igm
{
// mat3 function
void mat3::setToIdentity() {
    value[0][0] = 1.0f;
    value[0][1] = 0.0f;
    value[0][2] = 0.0f;
    value[1][0] = 0.0f;
    value[1][1] = 1.0f;
    value[1][2] = 0.0f;
    value[2][0] = 0.0f;
    value[2][1] = 0.0f;
    value[2][2] = 1.0f;
}

float mat3::determinant() const {
    float a1, a2, a3, b1, b2, b3, c1, c2, c3;

    a1 = this->value[0][0];
    a2 = this->value[0][1];
    a3 = this->value[0][2];

    b1 = this->value[1][0];
    b2 = this->value[1][1];
    b3 = this->value[1][2];

    c1 = this->value[2][0];
    c2 = this->value[2][1];
    c3 = this->value[2][2];

    return a1 * determinant2x2(b2, b3, c2, c3) -
           b1 * determinant2x2(a2, a3, c2, c3) +
           c1 * determinant2x2(a2, a3, b2, b3);
}

mat3 mat3::adjoint() const {
    mat3 adj;
    float a1, a2, a3, a4, b1, b2, b3, b4, c1, c2, c3, c4, d1, d2, d3, d4;

    a1 = this->value[0][0];
    a2 = this->value[0][1];
    a3 = this->value[0][2];

    b1 = this->value[1][0];
    b2 = this->value[1][1];
    b3 = this->value[1][2];

    c1 = this->value[2][0];
    c2 = this->value[2][1];
    c3 = this->value[2][2];

    adj[0][0] = determinant2x2(b2, b3, c2, c3);
    adj[0][1] = -determinant2x2(a2, a3, c2, c3);
    adj[0][2] = determinant2x2(a2, a3, b2, b3);

    adj[1][0] = -determinant2x2(b1, b3, c1, c3);
    adj[1][1] = determinant2x2(a1, a3, c1, c3);
    adj[1][2] = -determinant2x2(a1, a3, b1, b3);

    adj[2][0] = determinant2x2(b1, b2, c1, c2);
    adj[2][1] = -determinant2x2(a1, a2, c1, c2);
    adj[2][2] = determinant2x2(a1, a2, b1, b2);

    return adj;
}

mat3 mat3::invert() const {
    float det = determinant();
    if (det == 0) {
        std::cout << "igm Error: mat3-matrix is not invertible" << std::endl;
        throw std::runtime_error("igm Error: mat3-matrix is not invertible");
    }

    mat3 adj = adjoint();

    mat3 inv;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            inv[i][j] = adj[i][j] / det;
    return inv;
}

mat3 mat3::transpose() const {
    mat3 trans;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            trans.value[i][j] = value[j][i];
        }
    }
    return trans;
}

// global function
float determinant(const mat3& m) { return m.determinant(); }

mat3 adjoint(mat3& m) {
    mat3 adj = m.adjoint();
    m = adj;
    return adj;
}

mat3 invert(mat3& m) {
    mat3 inv = m.invert();
    m = inv;
    return inv;
}

mat3 transpose(mat3& m) {
    mat3 trans = m.transpose();
    m = trans;
    return trans;
}
} // namespace igm