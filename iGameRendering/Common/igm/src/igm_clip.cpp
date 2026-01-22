//
// Created by Sumzeek on 4/12/2024.
//

#include "igm/igm_clip.h"

namespace igm
{
mat4 translate(mat4 const& m, vec3 const& v) {
    mat4 result(m);
    result[3] = m[0] * v[0] + m[1] * v[1] + m[2] * v[2] + m[3];
    return result;
}

mat4 rotate(mat4 const& m, float angle, vec3 const& v) {
    float const a = angle;
    float const c = cos(a);
    float const s = sin(a);

    vec3 axis(v.normalized());
    vec3 temp(axis * (1.0f - c));

    mat4 Rotate;
    Rotate[0][0] = c + temp[0] * axis[0];
    Rotate[0][1] = temp[0] * axis[1] + s * axis[2];
    Rotate[0][2] = temp[0] * axis[2] - s * axis[1];

    Rotate[1][0] = temp[1] * axis[0] - s * axis[2];
    Rotate[1][1] = c + temp[1] * axis[1];
    Rotate[1][2] = temp[1] * axis[2] + s * axis[0];

    Rotate[2][0] = temp[2] * axis[0] + s * axis[1];
    Rotate[2][1] = temp[2] * axis[1] - s * axis[0];
    Rotate[2][2] = c + temp[2] * axis[2];

    mat4 Result;
    Result[0] = m[0] * Rotate[0][0] + m[1] * Rotate[0][1] + m[2] * Rotate[0][2];
    Result[1] = m[0] * Rotate[1][0] + m[1] * Rotate[1][1] + m[2] * Rotate[1][2];
    Result[2] = m[0] * Rotate[2][0] + m[1] * Rotate[2][1] + m[2] * Rotate[2][2];
    Result[3] = m[3];
    return Result;
}

mat4 lookAtRH(const vec3& eye, const vec3& center, const vec3& up) {
    vec3 const f((center - eye).normalized());
    vec3 const s((cross(f, up)).normalized());
    vec3 const u(cross(s, f));

    mat4 Result(1.0f);
    Result[0][0] = s.x;
    Result[1][0] = s.y;
    Result[2][0] = s.z;
    Result[0][1] = u.x;
    Result[1][1] = u.y;
    Result[2][1] = u.z;
    Result[0][2] = -f.x;
    Result[1][2] = -f.y;
    Result[2][2] = -f.z;
    Result[3][0] = -dot(s, eye);
    Result[3][1] = -dot(u, eye);
    Result[3][2] = dot(f, eye);
    return Result;
}

mat4 lookAtLH(const vec3& eye, const vec3& center, const vec3& up) {
    vec3 const f((center - eye).normalized());
    vec3 const s((cross(f, up)).normalized());
    vec3 const u(cross(f, s));

    mat4 Result(1.0f);
    Result[0][0] = s.x;
    Result[1][0] = s.y;
    Result[2][0] = s.z;
    Result[0][1] = u.x;
    Result[1][1] = u.y;
    Result[2][1] = u.z;
    Result[0][2] = -f.x;
    Result[1][2] = -f.y;
    Result[2][2] = -f.z;
    Result[3][0] = -dot(s, eye);
    Result[3][1] = -dot(u, eye);
    Result[3][2] = dot(f, eye);
    return Result;
}

mat4 lookAt(const vec3& eye, const vec3& center, const vec3& up) {
    return lookAtRH(eye, center, up);
}

mat4 perspectiveRH_ZO(float fovy, float aspect, float zNear, float zFar) {
    assert(abs(aspect - std::numeric_limits<float>::epsilon()) >
           static_cast<float>(0));

    float const tanHalfFovy = std::tan(fovy / static_cast<float>(2));

    mat4 Result(0.0f);
    Result[0][0] = 1.0f / (aspect * tanHalfFovy);
    Result[1][1] = 1.0f / (tanHalfFovy);
    Result[2][2] = zFar / (zNear - zFar);
    Result[2][3] = -1.0f;
    Result[3][2] = -(zFar * zNear) / (zFar - zNear);
    //        Result(0, 0) = 1.0f / (aspect * tanHalfFovy);
    //        Result(1, 1) = 1.0f / (tanHalfFovy);
    //        Result(2, 2) = zFar / (zNear - zFar);
    //        Result(2, 3) = - 1.0f;
    //        Result(3, 2) = -(zFar * zNear) / (zFar - zNear);
    return Result;
}

mat4 perspective(float fovy, float aspect, float zNear, float zFar) {
    return perspectiveRH_ZO(fovy, aspect, zNear, zFar);
}

mat4 orthoRH_NO(float left, float right, float bottom, float top, float zNear,
                float zFar) {
    mat4 Result(1.0f);
    Result[0][0] = static_cast<float>(2) / (right - left);
    Result[1][1] = static_cast<float>(2) / (top - bottom);
    Result[2][2] = -static_cast<float>(2) / (zFar - zNear);
    Result[3][0] = -(right + left) / (right - left);
    Result[3][1] = -(top + bottom) / (top - bottom);
    Result[3][2] = -(zFar + zNear) / (zFar - zNear);
    return Result;
}
mat4 ortho(float left, float right, float bottom, float top, float zNear,
           float zFar) {
    return orthoRH_NO(left, right, bottom, top, zNear, zFar);
}
} // namespace igm