/**
 * @class   iGameType
 * @brief   定义数据类型
 */
#ifndef iGameType_h
#define iGameType_h

#include <stdint.h>
#include <iGameAbi.h>
#define IGAME_SIZEOF_CHAR KWIML_ABI_SIZEOF_CHAR
#define IGAME_SIZEOF_SHORT KWIML_ABI_SIZEOF_SHORT
#define IGAME_SIZEOF_INT KWIML_ABI_SIZEOF_INT
#define IGAME_SIZEOF_LONG KWIML_ABI_SIZEOF_LONG
#define IGAME_SIZEOF_LONG_LONG KWIML_ABI_SIZEOF_LONG_LONG
#define IGAME_SIZEOF_FLOAT KWIML_ABI_SIZEOF_FLOAT
#define IGAME_SIZEOF_DOUBLE KWIML_ABI_SIZEOF_DOUBLE
#define IGAME_SIZEOF_VOID_P KWIML_ABI_SIZEOF_DATA_PTR

inline constexpr int IG_VOID = 0;
inline constexpr int IG_CHAR = 1;
inline constexpr int IG_UNSIGNED_CHAR = 2;
inline constexpr int IG_SHORT = 3;
inline constexpr int IG_UNSIGNED_SHORT = 4;
inline constexpr int IG_INT = 5;
inline constexpr int IG_UNSIGNED_INT = 6;
inline constexpr int IG_LONG_LONG = 7;
inline constexpr int IG_UNSIGNED_LONG_LONG = 8;
inline constexpr int IG_FLOAT = 9;
inline constexpr int IG_DOUBLE = 10;

// 与上面的等效，只是命名规则不一样
inline constexpr int IG_INT8 = 1;
inline constexpr int IG_UINT8 = 2;
inline constexpr int IG_INT16 = 3;
inline constexpr int IG_UINT16 = 4;
inline constexpr int IG_INT32 = 5;
inline constexpr int IG_UINT32 = 6;
inline constexpr int IG_INT64 = 7;
inline constexpr int IG_UINT64 = 8;

// Index命名
typedef int igIndex;
typedef unsigned int iguIndex;
typedef long long igIndex64;
typedef unsigned long long iguIndex64;
typedef short igIndex16;
typedef unsigned short iguIndex16;

#endif