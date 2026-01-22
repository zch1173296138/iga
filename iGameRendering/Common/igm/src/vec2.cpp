//
// Created by Sumzeek on 4/12/2024.
//

#include "igm/vec2.h"

namespace igm
{
vec2 min(const vec2& v1, const vec2& v2) {
    return {std::min(v1.x, v2.x), std::min(v1.y, v2.y)};
}

vec2 max(const vec2& v1, const vec2& v2) {
    return {std::max(v1.x, v2.x), std::max(v1.y, v2.y)};
}
} // namespace igm