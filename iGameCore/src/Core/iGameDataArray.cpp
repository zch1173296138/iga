#include "iGameDataArray.h"
#include "iGameDataArrayTemplate.h"
IGAME_NAMESPACE_BEGIN

bool iGameDataArray::SetNumberOfComponents(const int numComponents) 
{
	if (numComponents <= 0)
	{
		//Error("NumberOfComponents can not be less than and equal Zero!");
		return false;
	}
	this->NumberOfComponents = numComponents;
	return true;
}
int iGameDataArray::GetNumberOfComponents() const { return this->NumberOfComponents; }

bool iGameDataArray::SetNumberOfTuples(const igIndex numTuples) 
{ 
	return this->SetNumberOfValues(numTuples * this->NumberOfComponents); 
}

igIndex iGameDataArray::GetNumberOfTuples() const 
{ 
	return this->NumberOfValues / this->NumberOfComponents; 
}

bool iGameDataArray::SetNumberOfValues(const igIndex numValues)
{
	igIndex numTuples = numValues / this->NumberOfComponents;
	if (numValues % this->NumberOfComponents > 0)
	{
		++numTuples;
	}
	if (!this->Resize(numTuples))
	{
		return false;
	}
	this->NumberOfValues = numValues;
	return true;
}
igIndex iGameDataArray::GetNumberOfValues() const { return this->NumberOfValues; }

iGameDataArray* iGameDataArray::CreateArray(DataType type)
{
	switch (type)
	{
	case IG_CHAR:
		return iGameCharArray::New();

	case IG_UNSIGNED_CHAR:
		return iGameUnsignedCharArray::New();

	case IG_SHORT:
		return iGameShortArray::New();

	case IG_UNSIGNED_SHORT:
		return iGameUnsignedShortArray::New();

	case IG_INT:
		return iGameIntArray::New();

	case IG_UNSIGNED_INT:
		return iGameUnsignedIntArray::New();

	case IG_LONG_LONG:
		return iGameLongLongArray::New();

	case IG_UNSIGNED_LONG_LONG:
		return iGameUnsignedLongLongArray::New();

	case IG_FLOAT:
		return iGameFloatArray::New();

	case IG_DOUBLE:
		return iGameDoubleArray::New();

	default:
		break;
	}
	return nullptr;
}

bool iGameDataArray::Copy(iGameDataArray* other) {
	this->NumberOfComponents = other->NumberOfComponents;
	this->NumberOfValues = other->NumberOfValues;
	this->Size = other->Size;
	return true;
}

int iGameDataArray::GetDataTypeSize(DataType type)
{
	switch (type)
	{
	case IG_CHAR:
	case IG_UNSIGNED_CHAR:
		return 1;
	case IG_SHORT:
	case IG_UNSIGNED_SHORT:
		return 2;
	case IG_INT:
	case IG_UNSIGNED_INT:
	case IG_FLOAT:
		return 4;
	case IG_LONG_LONG:
	case IG_UNSIGNED_LONG_LONG:
	case IG_DOUBLE:
		return 8;
	default:
		return 0;
	}
}

int iGameDataArray::GetDataTypeSize() const
{
	return GetDataTypeSize(this->GetDataType());
}

iGameDataArray::iGameDataArray() {
	this->NumberOfComponents = 1;
	this->NumberOfValues = 0;
	this->Size = 0;
}

iGameDataArray::~iGameDataArray() = default;

IGAME_NAMESPACE_END