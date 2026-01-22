#pragma once

#include "igm/common.h"

namespace igm
{
float radians(float degrees) {
    static_assert(std::numeric_limits<float>::is_iec559,
                  "'radians' only accept floating-point input");

    return degrees * static_cast<float>(0.01745329251994329576923690768489);
}

// column main order
/*
     | a  c |
     | b  d |
*/
float determinant2x2(float a, float b, float c, float d) {
    return a * d - b * c;
}

// column main order
/*
     | a1  b1 c1 |
     | a2  b2 c2 |
     | a3  b3 c3 |
*/
float determinant3x3(float a1, float a2, float a3, float b1, float b2, float b3,
                     float c1, float c2, float c3) {
    return (a1 * determinant2x2(b2, b3, c2, c3) -
            b1 * determinant2x2(a2, a3, c2, c3) +
            c1 * determinant2x2(a2, a3, b2, b3));
}
} // namespace igm