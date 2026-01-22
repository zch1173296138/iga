/**
 * @class   iGameMath
 * @brief
 */
#ifndef iGameMath_h
#define iGameMath_h

#include "iGameMacro.h"
#include <math.h>

IGAME_NAMESPACE_BEGIN

template<class _Ty>
inline _Ty SquaredLength(const _Ty v[3]) {
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

template<class _Ty>
inline _Ty Length(const _Ty v[3]) {
    return std::sqrt(SquaredLength(v));
}

template<class _Ty>
inline _Ty DotProduct(const _Ty v1[3], const _Ty v2[3]) {
    return v1[0] * v2[0] + v1[1] * v2[1] + v1[2] * v2[2];
}

template<class _Ty>
inline void CrossProduct(const _Ty v1[3], const _Ty v2[3], _Ty n[3])
{
    n[0] = (v1[1] * v2[2]) - (v1[2] * v2[1]);
    n[1] = (v1[2] * v2[0]) - (v1[0] * v2[2]);
    n[2] = (v1[0] * v2[1]) - (v1[1] * v2[0]);
}

template<class _Ty>
inline void Normal(const _Ty v0[3], const _Ty v1[3], const _Ty v2[3], _Ty normal[3])
{
    _Ty d10[3];
    _Ty d20[3];
    d10[0] = v1[0] - v0[0];
    d10[1] = v1[1] - v0[1];
    d10[2] = v1[2] - v0[2];
    d20[0] = v2[0] - v0[0];
    d20[1] = v2[1] - v0[1];
    d20[2] = v2[2] - v0[2];

    CrossProduct(d10, d20, normal);
}

IGAME_NAMESPACE_END
#endif