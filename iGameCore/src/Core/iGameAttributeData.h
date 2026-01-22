/**
 * @class   iGameAttributeData
 * @brief
 */
#ifndef iGameAttributeData_h
#define iGameAttributeData_h

#include "iGameDataArray.h"

IGAME_NAMESPACE_BEGIN
class iGameAttributeData : public iGameObject {
    iGameDefineNewObjectMacro(iGameAttributeData, iGameObject);
    typedef int DataType;
public:
    static iGameAttributeData* New() {
        return new iGameAttributeData;
    }

    enum AttributeType
    {
        NONE = -1,
        SCALAR = 0, // 标量
        VECTOR = 1, // 矢量
        NORMAL = 2, // 法线
        TCOORD = 3, // 纹理坐标
        TENSOR = 4, // 张量
        NUM_ATTRIBUTES
    };

    struct Attribute {
        iGameDataArray* Array;
        AttributeType Type;
        bool Active;
        Attribute() {
            this->Array = nullptr;
            this->Type = NONE;
            this->Active = true;
        }
    };

    int AddScalars(iGameDataArray* attr)
    {
        return this->AddAttribute(SCALAR, attr);
    }
    // 获取标量数组，如果没有，会返回nullptr
    iGameDataArray* GetScalars(int index) 
    {
        return this->GetAttribute(SCALAR, index);
    }
    iGameDataArray* GetScalars()
    {
        return this->GetAttribute(SCALAR, 0);
    }
    iGameDataArray* GetScalars(const std::string& name)
    {
        return this->GetAttribute(SCALAR, name);
    }
    int RemoveScalars(int index)
    {
        return this->RemoveAttribute(SCALAR, index);
    }
    const std::vector<Attribute>& GetAllScalars()
    {
        return this->AttributeIndices[SCALAR];
    }


    int AddVectors(iGameDataArray* attr)
    {
        return this->AddAttribute(VECTOR, attr);
    }
    iGameDataArray* GetVectors(int index)
    {
        return this->GetAttribute(VECTOR, index);
    }
    iGameDataArray* GetVectors()
    {
        return this->GetAttribute(VECTOR, 0);
    }
    iGameDataArray* GetVectors(const std::string& name)
    {
        return this->GetAttribute(VECTOR, name);
    }
    int RemoveVectors(int index)
    {
        return this->RemoveAttribute(VECTOR, index);
    }
    const std::vector<Attribute>& GetAllVectors()
    {
        return this->AttributeIndices[VECTOR];
    }


    int AddNormals(iGameDataArray* attr)
    {
        return this->AddAttribute(NORMAL, attr);
    }
    iGameDataArray* GetNormals(int index)
    {
        return this->GetAttribute(NORMAL, index);
    }
    iGameDataArray* GetNormals()
    {
        return this->GetAttribute(NORMAL, 0);
    }
    iGameDataArray* GetNormals(const std::string& name)
    {
        return this->GetAttribute(NORMAL, name);
    }
    int RemoveNormals(int index)
    {
        return this->RemoveAttribute(NORMAL, index);
    }
    const std::vector<Attribute>& GetAllNormals()
    {
        return this->AttributeIndices[NORMAL];
    }


    int AddTcoords(iGameDataArray* attr)
    {
        return this->AddAttribute(TCOORD, attr);
    }
    iGameDataArray* GetTcoords(int index)
    {
        return this->GetAttribute(TCOORD, index);
    }
    iGameDataArray* GetTcoords()
    {
        return this->GetAttribute(TCOORD, 0);
    }
    iGameDataArray* GetTcoords(const std::string& name)
    {
        return this->GetAttribute(TCOORD, name);
    }
    int RemoveTcoords(int index)
    {
        return this->RemoveAttribute(TCOORD, index);
    }
    const std::vector<Attribute>& GetAllTcoords()
    {
        return this->AttributeIndices[TCOORD];
    }


    int AddTensors(iGameDataArray* attr)
    {
        return this->AddAttribute(TENSOR, attr);
    }
    iGameDataArray* GetTensors(int index)
    {
        return this->GetAttribute(TENSOR, index);
    }
    iGameDataArray* GetTensors()
    {
        return this->GetAttribute(TENSOR, 0);
    }
    iGameDataArray* GetTensors(const std::string& name)
    {
        return this->GetAttribute(TENSOR, name);
    }
    int RemoveTensors(int index)
    {
        return this->RemoveAttribute(TENSOR, index);
    }
    const std::vector<Attribute>& GetAllTensors()
    {
        return this->AttributeIndices[TENSOR];
    }

    int AddAttribute(AttributeType Type, iGameDataArray* attr)
    {
        if (!attr)
        {
            return -1;
        }

        Attribute att;
        att.Array = attr;
        att.Type = Type;
        att.Active = true;
        AttributeIndices[Type].push_back(att);
        return AttributeIndices[Type].size() - 1;
    }

    iGameDataArray* GetAttribute(AttributeType Type, const std::string& name)
    {
        iGameDataArray* res;
        for (int i = 0; i < this->AttributeIndices[Type].size(); i++)
        {
            res = GetAttribute(Type, i);
            if (res && res->GetName() == name)
            {
                return res;
            }
        }
        return nullptr;
    }

    iGameDataArray* GetAttribute(AttributeType Type, int i)
    {
        if (i < 0 || i >= this->AttributeIndices[Type].size() || this->AttributeIndices[Type][i].Active == false)
        {
            return nullptr;
        }
        return this->AttributeIndices[Type][i].Array;
    }

    const std::string& GetAttributeName(AttributeType Type, int i)
    {
        iGameDataArray* att = this->GetAttribute(Type, i);
        return att ? att->GetName() : "";
    }

    int RemoveAttribute(AttributeType Type, int i)
    {
        if (i < 0 || i >= this->AttributeIndices[Type].size())
        {
            return 0;
        }
        this->AttributeIndices[Type][i].Active = false;
        this->AttributeIndices[Type][i].Array = nullptr;
        return 1;
    }

protected:
    iGameAttributeData() {
    }
    std::array<std::vector<Attribute>, NUM_ATTRIBUTES> AttributeIndices;
};



class iGamePointData : public iGameAttributeData {
    iGameDefineNewObjectMacro(iGamePointData, iGameAttributeData);
public:
    static iGamePointData* New() {
        return new iGamePointData;
    }
};

class iGameCellData : public iGameAttributeData {
    iGameDefineNewObjectMacro(iGameCellData, iGameAttributeData);
public:
    static iGameCellData* New() {
        return new iGameCellData;
    }
};

IGAME_NAMESPACE_END
#endif