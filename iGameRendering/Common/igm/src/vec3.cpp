//
// Created by Sumzeek on 4/12/2024.
//

#include "igm/vec3.h"

namespace igm
{
vec3 min(const vec3& v1, const vec3& v2) {
    return {std::min(v1.x, v2.x), std::min(v1.y, v2.y), std::min(v1.z, v2.z)};
}

vec3 max(const vec3& v1, const vec3& v2) {
    return {std::max(v1.x, v2.x), std::max(v1.y, v2.y), std::max(v1.z, v2.z)};
}

float dot(const vec3& v1, const vec3& v2) { return v1.dot(v2); }

vec3 cross(const vec3& v1, const vec3& v2) {
    return {v1.y * v2.z - v1.z * v2.y, v1.z * v2.x - v1.x * v2.z,
            v1.x * v2.y - v1.y * v2.x};
}
} // namespace igm