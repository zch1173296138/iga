/**
 * @class   iGameMacro
 * @brief   宏的定义
 */

#ifndef iGameMacro_h
#define iGameMacro_h

#include <sstream>
#include "iGameFileUtils.h"

 // 命名空间的定义
#define IGAME_NAMESPACE iGame
#define IGAME_NAMESPACE_BEGIN namespace iGame {
#define IGAME_NAMESPACE_END }

#define iGameAbstractNewObjectMacro(thisClass, superclass, instanceType, thisClassName)            \
public:                                                                                            \
  typedef thisClass ThisClass;                                                                     \
  typedef superclass SuperClass;                                                                   \
  const char* GetClassName() const override { return thisClassName; }						       \
  static bool IsTypeOf(const char* type)                                                           \
  {                                                                                                \
    if (!strcmp(thisClassName, type))                                                              \
    {                                                                                              \
      return true;                                                                                 \
    }                                                                                              \
    return superclass::IsTypeOf(type);                                                             \
  }                                                                                                \
  bool IsA(const char* type) override { return this->thisClass::IsTypeOf(type); }                  \
  static thisClass* SafeDownCast(iGameObject* o)                                                   \
  {                                                                                                \
    if (o && o->IsA(thisClassName))                                                                \
    {                                                                                              \
      return static_cast<thisClass*>(o);                                                           \
    }                                                                                              \
    return nullptr;                                                                                \
  }                                                                                                \
public:

#define iGameDefineNewObjectMacro(thisClass, superClass) \
iGameAbstractNewObjectMacro(thisClass, superClass, thisClass, #thisClass)

#define iGameDefineNewTemplateObjectMacro(thisClass, superClass) \
iGameAbstractNewObjectMacro(thisClass, superClass, thisClass, typeid(thisClass).name())

// 控制异常输出的定义
//#define GlobalWarningDisplay 1
//
//#if GlobalWarningDisplay
//#define Error(msg) iGameErrorMacro(this, msg)
//#define Warning(msg) iGameWarningMacro(this, msg)
//#else
//#define Error(msg) 
//#endif 


#define igDebug(...) iGameDebugMacro(this, __VA_ARGS__)
#define igError(...) iGameErrorMacro(this, __VA_ARGS__)

#define iGameDebugMacro(self, msg)                                \
do {                                                              \
    std::stringstream _ss;                                        \
    _ss << msg;                                                   \
    std::string const _filename = GetFilenameName(__FILE__);      \
    OutputWindowDisplayDebugText(_filename.c_str(), __LINE__, _ss.str().c_str()); \
} while(0)

#define iGameErrorMacro(self, msg)                                \
do {                                                              \
    std::stringstream _ss;                                        \
    _ss << msg<<" ==>\nPlease enter any key to continue.\n";                                                   \
    std::string const _filename = GetFilenameName(__FILE__);      \
    OutputWindowDisplayErrorText(_filename.c_str(), __LINE__, _ss.str().c_str()); \
    std::cin.get(); \
    exit(0); \
} while (0)

//#define iGameErrorMacro(self, msg)                                  \
// {                                                                  \
//    std::string const _filename = GetFilenameName(__FILE__);        \
//    OutputWindowDisplayErrorText(_filename.c_str(), __LINE__, msg); \
//    exit(0);                                                        \
// };
//
//#define iGameWarningMacro(self, msg)                                \
// {                                                                  \
//    std::string const _filename = GetFilenameName(__FILE__);        \
//    OutputWindowDisplayWarningText(_filename.c_str(), __LINE__, msg);\
// };


#define iGameDefineNewCellMacro_VARIABLE(thisClass, superClass, dim)  \
iGameDefineNewObjectMacro(thisClass, superClass);                \
static constexpr DimType GetDimType() { return VARIABLE; }       \
static constexpr int GetFixedDim() { return 0; }

#define iGameDefineNewCellMacro_FIXED(thisClass, superClass, dim) \
iGameDefineNewObjectMacro(thisClass, superClass);                 \
static_assert(dim > 0, "Fixed dimension must be greater than 0"); \
static constexpr DimType GetDimType() { return FIXED; }           \
static constexpr int GetFixedDim() { return dim; }

#define iGameDefineNewCellMacro(thisClass, superClass, dimType, ...) \
static_assert(dimType == VARIABLE || dimType == FIXED);              \
iGameDefineNewCellMacro_##dimType(thisClass, superClass, ##__VA_ARGS__)


#endif