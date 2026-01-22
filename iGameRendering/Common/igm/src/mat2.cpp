//
// Created by Sumzeek on 4/19/2024.
//

#include "igm/mat2.h"

namespace igm
{
// mat2 function
void mat2::setToIdentity() {
    value[0][0] = 1.0f;
    value[0][1] = 0.0f;
    value[1][0] = 0.0f;
    value[1][1] = 1.0f;
}

float mat2::determinant() const {
    float a1, a2, b1, b2;

    a1 = this->value[0][0];
    a2 = this->value[0][1];

    b1 = this->value[1][0];
    b2 = this->value[1][1];

    return determinant2x2(a1, a2, b1, b2);
}

mat2 mat2::adjoint() const {
    mat2 adj;
    float a1, a2, b1, b2;

    a1 = this->value[0][0];
    a2 = this->value[0][1];

    b1 = this->value[1][0];
    b2 = this->value[1][1];

    adj[0][0] = b2;
    adj[0][1] = -a2;

    adj[1][0] = -b1;
    adj[1][1] = a1;

    return adj;
}

mat2 mat2::invert() const {
    float det = determinant();
    if (det == 0) {
        std::cout << "igm Error: mat2-matrix is not invertible" << std::endl;
        throw std::runtime_error("igm Error: mat2-matrix is not invertible");
    }

    mat2 adj = adjoint();

    mat2 inv;
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 2; ++j)
            inv[i][j] = adj[i][j] / det;
    return inv;
}

mat2 mat2::transpose() const {
    mat2 trans;
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            trans.value[i][j] = value[j][i];
        }
    }
    return trans;
}

// global function
float determinant(const mat2& m) { return m.determinant(); }

mat2 adjoint(mat2& m) {
    mat2 adj = m.adjoint();
    m = adj;
    return adj;
}

mat2 invert(mat2& m) {
    mat2 inv = m.invert();
    m = inv;
    return inv;
}

mat2 transpose(mat2& m) {
    mat2 trans = m.transpose();
    m = trans;
    return trans;
}
} // namespace igm