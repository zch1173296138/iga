/**
 * @class   iGameDataBuffer
 * @brief
 */
#ifndef iGameDataBuffer_h
#define iGameDataBuffer_h

#include "iGameObject.h"

IGAME_NAMESPACE_BEGIN
template<class ValueType>
class DataBuffer {
public:
	DataBuffer() : Pointer(nullptr), Size(0) {}
	~DataBuffer() {
		delete[] this->Pointer;
		this->Pointer = nullptr;
		Size = 0;
	}

	int Resize(size_t newSize)
	{
		ValueType* newPointer;
		size_t oldSize = this->GetSize();

		if (newSize == 0) {
			newPointer = nullptr;
			if (this->Pointer)
			{
				delete[] this->Pointer;
			}
		}
		else {
			if ((newPointer = new ValueType[newSize]) == nullptr)
			{
				return 0;
			}

			if (this->Pointer)
			{
				memcpy(newPointer, this->Pointer,
					std::min(oldSize, newSize) * sizeof(ValueType));
				delete[] this->Pointer;
			}
		}

		this->Size = newSize;
		this->Pointer = newPointer;
		return 1;
	}

	ValueType* GetPointer() { return this->Pointer; }
	void Copy(ValueType* ps, size_t s) {
		delete[] this->Pointer;
		this->Pointer = ps;
		this->Size = s;
	}
	size_t GetSize() const { return this->Size; }
	size_t GetBytes() const { return this->Size * sizeof(ValueType); }

//private:
	ValueType* Pointer;
	size_t Size;
};
IGAME_NAMESPACE_END
#endif