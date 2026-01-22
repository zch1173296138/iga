/**
 * @class   iGameDataArrayTemplate
 * @brief
 */
#ifndef iGameDataArrayTemplate_h
#define iGameDataArrayTemplate_h

#include "iGameDataArray.h"
#include "iGameDataBuffer.h"

IGAME_NAMESPACE_BEGIN
template <class ValueTypeT>
class iGameDataArrayTemplate : public iGameDataArray {
	typedef iGameDataArrayTemplate<ValueTypeT> SelfType;
	iGameDefineNewTemplateObjectMacro(SelfType, iGameDataArray);
	typedef ValueTypeT ValueType;
public:
	~iGameDataArrayTemplate();

	bool Resize(const igIndex numTuples) override;
	bool Squeeze() override;

	bool Copy(iGameDataArray* other) override;
	bool Copy(iGameDataArrayTemplate<ValueType>* other);

	ValueType GetValue(igIndex valueIdx) const;
	void SetValue(igIndex valueIdx, ValueType value);
	void AddValue(ValueType value);

	ValueType GetComponent(igIndex tupleIdx, int compIdx) const;
	void SetComponent(igIndex tupleIdx, ValueType value, int compIdx);

	void GetTuple(igIndex tupleIdx, ValueType* values) const;
	void SetTuple(igIndex tupleIdx, ValueType* values);
	igIndex AddTuple(ValueType* values);

	igIndex AddTuple2(ValueType val0, ValueType val1)
		{ ValueType tuple[2]{ val0,val1 }; return this->AddTuple(tuple); }
	igIndex AddTuple3(ValueType val0, ValueType val1, ValueType val2)
		{ ValueType tuple[3]{ val0,val1,val2 }; return this->AddTuple(tuple); }
	igIndex AddTuple4(ValueType val0, ValueType val1, ValueType val2,
		ValueType val3) { ValueType tuple[4]{ val0,val1,val2,val3 }; return this->AddTuple(tuple); }
	igIndex AddTuple6(ValueType val0, ValueType val1, ValueType val2,
		ValueType val3, ValueType val4, ValueType val5) 
		{ ValueType tuple[6]{ val0,val1,val2,val3,val4,val5 }; return this->AddTuple(tuple); }
	igIndex AddTuple9(ValueType val0, ValueType val1, ValueType val2,
		ValueType val3, ValueType val4, ValueType val5, 
		ValueType val6, ValueType val7, ValueType val8) 
		{ ValueType tuple[9]{ val0,val1,val2,val3,val4,val5,val6,val7,val8 }; return this->AddTuple(tuple); }

	float GetValueF(igIndex valueIdx) override;
	double GetValueD(igIndex valueIdx) override;

	void GetTupleF(igIndex tupleIdx, float* values) override;
	void GetTupleD(igIndex tupleIdx, double* values) override;

	void SetValueF(igIndex valueIdx, float value) override;
	void SetValueD(igIndex valueIdx, double value) override;

	void SetTupleF(igIndex tupleIdx, float* value) override;
	void SetTupleD(igIndex tupleIdx, double* value) override;

	ValueType* GetRawPointer() { return this->Buffer->GetPointer(); }

protected:
	iGameDataArrayTemplate();

	DataBuffer<ValueType>* Buffer;
};

#define iGameNewDataArrayMacro(ClassName, DataType, DataTypeAsString)       \
class ClassName : public iGameDataArrayTemplate<DataType> {                 \
	iGameDefineNewObjectMacro(ClassName, iGameDataArrayTemplate<DataType>); \
public:                                                                     \
	~ClassName() = default;                                                 \
	static ClassName* New() { return new ClassName; }                       \
	int GetDataType() const override { return DataTypeAsString; }           \
protected:																	\
	ClassName() = default;                                                  \
};

template <class ValueTypeT>
inline iGameDataArrayTemplate<ValueTypeT>::iGameDataArrayTemplate() {
	this->Buffer = new DataBuffer<ValueType>;
}

template <class ValueTypeT>
inline iGameDataArrayTemplate<ValueTypeT>::~iGameDataArrayTemplate() {
	if (this->Buffer->Size)
	{
		igDebug("Delete DataArray [size: " << FormatByte(this->Buffer->GetBytes()) << "]");
	}
	delete this->Buffer;
	this->Buffer = nullptr;
}

template <class ValueTypeT>
inline bool iGameDataArrayTemplate<ValueTypeT>::Resize(const igIndex numTuples)
{
	igIndex newSize = std::max(numTuples, 0) * this->NumberOfComponents;
	if (newSize == 0)
	{
		delete this->Buffer;
		this->Buffer = new DataBuffer<ValueType>;
		this->Size = 0;
	}
	else if (newSize != this->Size)
	{
		// 无论number是否小于数组容量，数组容量都会被重新设置
		// 除非等于数组容量
		this->Buffer->Resize(newSize);
		this->Size = newSize;
	}
	return true;
};

template <class ValueType>
inline bool iGameDataArrayTemplate<ValueType>::Squeeze()
{
	return this->Resize(this->GetNumberOfTuples());
}

template <class ValueType>
inline bool iGameDataArrayTemplate<ValueType>::Copy(iGameDataArray* other)
{
	if (other == nullptr)
	{
		return false;
	}

	ThisClass* o = ThisClass::SafeDownCast(other);
	if (o == nullptr)
	{
		return false;
	}

	return this->Copy(o);
}

template <class ValueType>
inline bool iGameDataArrayTemplate<ValueType>::Copy(iGameDataArrayTemplate<ValueType>* other) {
	if (other == nullptr)
	{
		return false;
	}
	if (this != other)
	{
		this->NumberOfComponents = other->NumberOfComponents;
		this->NumberOfValues = other->NumberOfValues;
		this->Size = other->Size;
		this->Buffer->Resize(this->Size);

		for (int i = 0; i < this->Size; i++) {
			this->Buffer[i] = other->Buffer[i];
		}
		return true;
	}
	return false;
}

template <class ValueType>
inline ValueType iGameDataArrayTemplate<ValueType>::GetValue(igIndex valueIdx) const
{
	assert(0 <= valueIdx && valueIdx < this->GetNumberOfValues());
	return this->Buffer->GetPointer()[valueIdx];
}
template <class ValueType>
inline void iGameDataArrayTemplate<ValueType>::SetValue(igIndex valueIdx, ValueType value)
{
	assert(0 <= valueIdx && valueIdx < this->GetNumberOfValues());
	this->Buffer->GetPointer()[valueIdx] = value;
}
template <class ValueType>
inline void iGameDataArrayTemplate<ValueType>::AddValue(ValueType value) {
	if (this->NumberOfValues + 1 > this->Size)
	{
		igIndex numTuples = this->GetNumberOfTuples();
		this->Resize(std::max(numTuples + 1, igIndex(numTuples * 1.5)));
	}
	this->Buffer->GetPointer()[this->NumberOfValues] = static_cast<ValueType>(value);
	this->NumberOfValues++;
}

template <class ValueType>
inline ValueType iGameDataArrayTemplate<ValueType>::GetComponent(igIndex tupleIdx, int compIdx) const 
{
	const size_t pos = static_cast<size_t>(tupleIdx) * this->NumberOfComponents + compIdx;
	return this->GetValue(pos);
}

template <class ValueType>
inline void iGameDataArrayTemplate<ValueType>::SetComponent(igIndex tupleIdx, ValueType value, int compIdx)
{
	const size_t pos = static_cast<size_t>(tupleIdx) * this->NumberOfComponents + compIdx;
	this->SetValue(pos, value);
}

template <class ValueType>
inline void iGameDataArrayTemplate<ValueType>::GetTuple(igIndex tupleIdx, ValueType* values) const 
{
	assert(0 <= tupleIdx && tupleIdx < this->GetNumberOfTuples());
	const igIndex valueIdx = tupleIdx * this->NumberOfComponents;
	ValueType* data = this->Buffer->GetPointer() + valueIdx;
	for (int i = 0; i < this->NumberOfComponents; ++i) {
		values[i] = data[i];
	}
}
template <class ValueType>
inline void iGameDataArrayTemplate<ValueType>::SetTuple(igIndex tupleIdx, ValueType* values) 
{
	assert(0 <= tupleIdx && tupleIdx < this->GetNumberOfTuples());
	const igIndex valueIdx = tupleIdx * this->NumberOfComponents;
	ValueType* data = this->Buffer->GetPointer() + valueIdx;
	for (int i = 0; i < this->NumberOfComponents; ++i) {
		data[i] = values[i];
	}
}
template <class ValueType>
inline igIndex iGameDataArrayTemplate<ValueType>::AddTuple(ValueType* values)
{
	igIndex numTuples = this->GetNumberOfTuples();
	igIndex numValues = (numTuples + 1) * this->NumberOfComponents;
	if (numValues > this->Size)
	{
		this->Resize(std::max(numTuples + 1, igIndex(numTuples * 2)));
	}

	ValueType* data = this->Buffer->GetPointer() + numValues - this->NumberOfComponents;
	for (int i = 0; i < this->NumberOfComponents; ++i) {
		data[i] = values[i];
	}
	this->NumberOfValues = numValues;
	return numTuples;
}

template <class ValueType>
inline float iGameDataArrayTemplate<ValueType>::GetValueF(igIndex valueIdx)
{
	assert(0 <= valueIdx && valueIdx < this->GetNumberOfValues());
	return static_cast<float>(this->Buffer->GetPointer()[valueIdx]);
}
template <class ValueType>
inline double iGameDataArrayTemplate<ValueType>::GetValueD(igIndex valueIdx)
{
	assert(0 <= valueIdx && valueIdx < this->GetNumberOfValues());
	return static_cast<double>(this->Buffer->GetPointer()[valueIdx]);
}
template <class ValueType>
inline void iGameDataArrayTemplate<ValueType>::GetTupleF(igIndex tupleIdx, float* values)
{
	assert(0 <= tupleIdx && tupleIdx < this->GetNumberOfTuples());
	const igIndex valueIdx = tupleIdx * this->NumberOfComponents;
	ValueType* data = this->Buffer->GetPointer() + valueIdx;
	for (int i = 0; i < this->NumberOfComponents; ++i) {
		values[i] = static_cast<float>(data[i]);
	}
}
template <class ValueType>
inline void iGameDataArrayTemplate<ValueType>::GetTupleD(igIndex tupleIdx, double* values)
{
	assert(0 <= tupleIdx && tupleIdx < this->GetNumberOfTuples());
	const igIndex valueIdx = tupleIdx * this->NumberOfComponents;
	ValueType* data = this->Buffer->GetPointer() + valueIdx;
	for (int i = 0; i < this->NumberOfComponents; ++i) {
		values[i] = static_cast<double>(data[i]);
	}
}

template <class ValueType>
inline void iGameDataArrayTemplate<ValueType>::SetValueF(igIndex valueIdx, float value) 
{
	assert(0 <= valueIdx && valueIdx < this->GetNumberOfValues());
	this->Buffer->GetPointer()[valueIdx] = static_cast<ValueType>(value);
}

template <class ValueType>
inline void iGameDataArrayTemplate<ValueType>::SetValueD(igIndex valueIdx, double value)
{
	assert(0 <= valueIdx && valueIdx < this->GetNumberOfValues());
	this->Buffer->GetPointer()[valueIdx] = static_cast<ValueType>(value);
}


template <class ValueType>
inline void iGameDataArrayTemplate<ValueType>::SetTupleF(igIndex tupleIdx, float* value)
{
	assert(0 <= tupleIdx && tupleIdx < this->GetNumberOfTuples());
	const igIndex valueIdx = tupleIdx * this->NumberOfComponents;
	ValueType* data = this->Buffer->GetPointer() + valueIdx;
	for (int i = 0; i < this->NumberOfComponents; ++i) {
		data[i] = static_cast<ValueType>(value[i]);
	}
}

template <class ValueType>
inline void iGameDataArrayTemplate<ValueType>::SetTupleD(igIndex tupleIdx, double* value)
{
	assert(0 <= tupleIdx && tupleIdx < this->GetNumberOfTuples());
	const igIndex valueIdx = tupleIdx * this->NumberOfComponents;
	ValueType* data = this->Buffer->GetPointer() + valueIdx;
	for (int i = 0; i < this->NumberOfComponents; ++i) {
		data[i] = static_cast<ValueType>(value[i]);
	}
}

iGameNewDataArrayMacro(iGameFloatArray, float, IG_FLOAT)
iGameNewDataArrayMacro(iGameDoubleArray, double, IG_DOUBLE)

iGameNewDataArrayMacro(iGameIntArray, int, IG_INT)
iGameNewDataArrayMacro(iGameUnsignedIntArray, unsigned int, IG_UNSIGNED_INT)

iGameNewDataArrayMacro(iGameCharArray, char, IG_CHAR)
iGameNewDataArrayMacro(iGameUnsignedCharArray, unsigned char, IG_UNSIGNED_CHAR)

iGameNewDataArrayMacro(iGameShortArray, short, IG_SHORT)
iGameNewDataArrayMacro(iGameUnsignedShortArray, unsigned short, IG_UNSIGNED_SHORT)

iGameNewDataArrayMacro(iGameLongLongArray, long long, IG_LONG_LONG)
iGameNewDataArrayMacro(iGameUnsignedLongLongArray, unsigned long long, IG_UNSIGNED_LONG_LONG)

IGAME_NAMESPACE_END
#endif