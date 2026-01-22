#ifndef iGameIdsArray_h
#define iGameIdsArray_h

#include "iGameIdArray.h"
#include "iGameDataBuffer.h"

IGAME_NAMESPACE_BEGIN
class iGameIdsArray : public iGameObject {
	iGameDefineNewObjectMacro(iGameIdsArray, iGameObject)
public:
	static iGameIdsArray* New() { return new iGameIdsArray; }
	~iGameIdsArray() {
		delete this->Buffer;
		delete this->Offset;
	}

	void SetId(igIndex index, igIndex id) {
		this->Buffer->Pointer[index] = id;
	}

	void SetIds(igIndex index, igIndex* ids, int nids) {
		igIndex* pos = this->Buffer->Pointer + this->GetBeginOffset(index);
		for (int i = 0; i < nids; i++) {
			pos[i] = ids[i];
		}
	}

	int GetIds(igIndex index, igIndex* ids) const {
		igIndex* pos = this->Buffer->Pointer + this->GetBeginOffset(index);
		int dim = this->GetCellSize(index);
		for (int i = 0; i < dim; i++)
		{
			ids[i] = pos[i];
		}
		return dim;
	}

	//int GetIds(igIndex index, const igIndex* ids) const {
	//	ids = this->Buffer->Pointer + this->GetBeginOffset(index);
	//	return this->GetCellSize(index);
	//}

	igIndex* GetIds(igIndex index) const {
		return this->Buffer->Pointer + this->GetBeginOffset(index);
	}

	igIndex* GetIds(igIndex index, int &size) const {
		size = this->GetCellSize(index);
		return this->Buffer->Pointer + this->GetBeginOffset(index);
	}

	void AddIds(igIndex* ids, int nids)
	{
		igIndex beginOffset = this->GetBeginOffset(this->NumberOfIds);
		igIndex endOffset = beginOffset + nids;
		if (endOffset > this->Buffer->Size) {
			igIndex newSize = std::max(endOffset, igIndex(beginOffset * 2));
			this->Buffer->Resize(newSize);
		}

		igIndex* Data = this->Buffer->Pointer + beginOffset;
		for (int i = 0; i < nids; i++) {
			Data[i] = ids[i];
		}
		this->NumberOfIds++;
		if (!this->IdentityOffset)
		{
			this->Offset->AddId(endOffset);
		}
	}

	void AddIds1(igIndex val0) { this->AddIds(&val0, 1); };
	void AddIds2(igIndex val0, igIndex val1) {
		igIndex cell[2]{ val0,val1 };
		this->AddIds(cell, 2);
	}
	void AddIds3(igIndex val0, igIndex val1, igIndex val2) {
		igIndex cell[3]{ val0,val1,val2 };
		this->AddIds(cell, 3);
	}

	void AddIds4(igIndex val0, igIndex val1, igIndex val2, igIndex val3) {
		igIndex cell[4]{ val0,val1,val2,val3 };
		this->AddIds(cell, 4);
	}

	void AddIds5(igIndex val0, igIndex val1, igIndex val2, igIndex val3, igIndex val4) {
		igIndex cell[5]{ val0,val1,val2,val3,val4 };
		this->AddIds(cell, 5);
	}

	void AddIds6(igIndex val0, igIndex val1, igIndex val2, igIndex val3, igIndex val4, igIndex val5) {
		igIndex cell[6]{ val0,val1,val2,val3,val4,val5 };
		this->AddIds(cell, 6);
	}

	void AddIds7(igIndex val0, igIndex val1, igIndex val2, igIndex val3, igIndex val4, igIndex val5, igIndex val6) {
		igIndex cell[7]{ val0,val1,val2,val3,val4,val5,val6 };
		this->AddIds(cell, 7);
	}

	void AddIds8(igIndex val0, igIndex val1, igIndex val2, igIndex val3, igIndex val4, igIndex val5, igIndex val6, igIndex val7) {
		igIndex cell[8]{ val0,val1,val2,val3,val4,val5,val6,val7 };
		this->AddIds(cell, 8);
	}

	void SetNumberOfIds(int number) {
		if (this->IdentityOffset) {
			assert(number * NumberOfOffset <= this->Buffer->Size);
		}
		else {
			assert(number == this->Offset->GetNumberOfIds() - 1);
		}

		this->NumberOfIds = number;
	}
	void SetNumberOfOffset(int Offset) { this->IdentityOffset = true; this->NumberOfOffset = Offset; }
	igIndex* GetRawPointer() { return this->Buffer->Pointer; }
	igIndex* GetOffsetRawPointer() { return this->Offset->GetRawPointer(); }
	DataBuffer<igIndex>* GetBuffer() { return this->Buffer; }
	iGameIdArray* GetOffset() { return this->Offset; }
	igIndex GetNumberOfIds() const { return this->NumberOfIds; }
	int GetMaxSizeOfIds() const { return this->MaxSizeOfIds; }


protected:
	iGameIdsArray() {
		this->Buffer = new DataBuffer<igIndex>;
		this->InitOffset();
	}

	void InitOffset() {
		this->Offset = iGameIdArray::New();
		this->Offset->AddId(0);
	}

	igIndex GetBeginOffset(igIndex cellId) const {
		if (this->IdentityOffset) {
			return this->NumberOfOffset * cellId;
		}
		return this->Offset->GetId(cellId);
	}

	igIndex GetEndOffset(igIndex cellId) const {
		if (this->IdentityOffset) {
			return this->NumberOfOffset * (cellId + 1);
		}
		return this->Offset->GetId(cellId + 1);
	}

	igIndex GetCellSize(igIndex cellId) const {
		if (this->IdentityOffset) {
			return this->NumberOfOffset;
		}
		return this->GetEndOffset(cellId) - this->GetBeginOffset(cellId);
	}

	bool IdentityOffset{ false };
	int NumberOfOffset{ 0 };
	iGameIdArray* Offset{ nullptr };
	DataBuffer<igIndex>* Buffer{ nullptr };
	size_t NumberOfIds{ 0 };
	int MaxSizeOfIds{ 0 };
};
IGAME_NAMESPACE_END
#endif