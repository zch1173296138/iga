#ifndef iGameInformationMap_h
#define iGameInformationMap_h

#include <variant>
#include <map>

#include "iGameObject.h"

IGAME_NAMESPACE_BEGIN
using Variant = std::variant<unsigned char, char, unsigned short, short,
    unsigned int, int, unsigned long long, long long, float, double, bool, std::string, iGameObject*>;

inline const char* MESH_KEY() { return "Information_Mesh"; }
inline const char* DATASET_KEY() { return "Information_DataSet"; }

class iGameInformationMap : public iGameObject {
	iGameDefineNewObjectMacro(iGameInformationMap, iGameObject);
public:
	static iGameInformationMap* New() { return new iGameInformationMap; }
	~iGameInformationMap() {};

    void Add(const char* key, unsigned char value) { Data[key] = value; }
    void Add(const char* key, char value) { Data[key] = value; }
    void Add(const char* key, unsigned short value) { Data[key] = value; }
    void Add(const char* key, short value) { Data[key] = value; }
    void Add(const char* key, unsigned int value) { Data[key] = value; }
    void Add(const char* key, int value) { Data[key] = value; }
    void Add(const char* key, unsigned long long value) { Data[key] = value; }
    void Add(const char* key, long long value) { Data[key] = value; }
    void Add(const char* key, float value) { Data[key] = value; }
    void Add(const char* key, double value) { Data[key] = value; }
    void Add(const char* key, bool value) { Data[key] = value; }
    void Add(const char* key, const char* value) { Data[key] = value; }
    void Add(const char* key, iGameObject* value) { Data[key] = value; }

    // 获取数据的方法
    unsigned char GetUnsignedChar(const char* key) const { return GetValue<unsigned char>(key); }
    char GetChar(const char* key) const { return GetValue<char>(key); }
    unsigned short GetUnsignedShort(const char* key) const { return GetValue<unsigned short>(key); }
    short GetShort(const char* key) const { return GetValue<short>(key); }
    unsigned int GetUnsignedInt(const char* key) const { return GetValue<unsigned int>(key); }
    int GetInt(const char* key) const { return GetValue<int>(key); }
    unsigned long long GetUnsignedLongLong(const char* key) const { return GetValue<unsigned long long>(key); }
    long long GetLongLong(const char* key) const { return GetValue<long long>(key); }
    float GetFloat(const char* key) const { return GetValue<float>(key); }
    double GetDouble(const char* key) const { return GetValue<double>(key); }
    inline bool GetBool(const char* key) const { return GetValue<bool>(key); }
    inline std::string GetString(const char* key) const { return GetValue<std::string>(key); }
    inline iGameObject* GetObject(const char* key) const { return GetValue<iGameObject*>(key); }

protected:
	iGameInformationMap() { };

	std::map<const char*, Variant> Data;

    template<typename T>
    T GetValue(const char* key) const {
        auto it = Data.find(key);
        if (it == Data.end()) {
            throw std::runtime_error("Key not found");
        }
        if (!std::holds_alternative<T>(it->second)) {
            throw std::runtime_error("Type mismatch for key");
        }
        return std::get<T>(it->second);
    }
};

IGAME_NAMESPACE_END
#endif