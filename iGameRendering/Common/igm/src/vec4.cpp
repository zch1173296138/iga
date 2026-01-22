//
// Created by Sumzeek on 4/12/2024.
//

#include "igm/vec4.h"

namespace igm
{
vec4 min(const vec4& v1, const vec4& v2) {
    return {std::min(v1.x, v2.x), std::min(v1.y, v2.y), std::min(v1.z, v2.z),
            std::max(v1.w, v2.w)};
}

vec4 max(const vec4& v1, const vec4& v2) {
    return {std::max(v1.x, v2.x), std::max(v1.y, v2.y), std::max(v1.z, v2.z),
            std::max(v1.w, v2.w)};
}
} // namespace igm