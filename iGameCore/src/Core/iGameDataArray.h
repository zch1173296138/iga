/**
 * @class   iGameDataArray
 * @brief
 */
#ifndef iGameDataArray_h
#define iGameDataArray_h

#include "iGameObject.h"

IGAME_NAMESPACE_BEGIN
class iGameDataArray : public iGameObject {
	iGameDefineNewObjectMacro(iGameDataArray, iGameObject);
	typedef int DataType;
public:
	~iGameDataArray();

	static iGameDataArray* CreateArray(DataType type);

	// NumberOfComponents 不能小于等于0
	bool SetNumberOfComponents(const int numComponents);
	int GetNumberOfComponents() const;

	// 设置Tuples的数量，同时会改变NumberOfValues的值
	bool SetNumberOfTuples(const igIndex numTuples);
	igIndex GetNumberOfTuples() const;

	// 设置Values的数量，同时会改变NumberOfValues的值
	bool SetNumberOfValues(const igIndex numValues);
	igIndex GetNumberOfValues() const;

	// 设置Tuples的数量，不会改变NumberOfValues的值
	virtual bool Resize(const igIndex numTuples) = 0;

	// 重置Valus的数量,清空缓冲池
	virtual bool Clear() {
		return SetNumberOfValues(0);	
	}
	// 预分配空间,同时数据重置为从0开始
	virtual bool Reserve(const igIndex numTuples) {
		this->NumberOfValues = 0;
		return Resize(numTuples);	
	}
	// 释放不必要的空间
	virtual bool Squeeze() = 0;

	// 获取固定类型的Value
	virtual float GetValueF(igIndex valueIdx) = 0;
	virtual double GetValueD(igIndex valueIdx) = 0;

	// 获取固定类型的Tuple
	virtual void GetTupleF(igIndex tupleIdx, float* values) = 0;
	virtual void GetTupleD(igIndex tupleIdx, double* values) = 0;

	virtual void SetValueF(igIndex valueIdx, float value) = 0;
	virtual void SetValueD(igIndex valueIdx, double value) = 0;

	virtual void SetTupleF(igIndex tupleIdx, float* value) = 0;
	virtual void SetTupleD(igIndex tupleIdx, double* value) = 0;

	// 深拷贝数组
	virtual bool Copy(iGameDataArray* other);

	// 获取数据类型
	virtual DataType GetDataType() const = 0;

	// 获取数据类型的字节数
	static int GetDataTypeSize(DataType type);
	virtual int GetDataTypeSize() const;

	// 数组名称
	void SetName(const std::string& name) { this->Name = name; }
	std::string& GetName() { return this->Name; }
	const std::string& GetName() const { return this->Name; }

protected:
	iGameDataArray();

	int NumberOfComponents; // 元组分量个数，就是几维的数组，在数组建立时就确定下来了
	igIndex NumberOfValues; // 元素的个数
	igIndex Size;           // 已经分配的空间大小

	std::string Name;
};

IGAME_NAMESPACE_END
#endif