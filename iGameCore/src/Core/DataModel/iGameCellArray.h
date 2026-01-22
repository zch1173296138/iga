#ifndef iGameCellArray_h
#define iGameCellArray_h

#include "iGameObject.h"
#include "iGameIdArray.h"
#include "iGameDataBuffer.h"

#include "iGameTriangle.h"
#include "iGameQuad.h"
#include "iGamePolygon.h"

IGAME_NAMESPACE_BEGIN
template<class CellType>
class iGameCellArray : public iGameObject {
	typedef iGameCellArray<CellType> SelfType;
	iGameDefineNewTemplateObjectMacro(SelfType, iGameObject);
	static constexpr int CELL_TYPE = CellType::CELL_TYPE;
	static constexpr int VERT_NUM = CellType::VERT_NUM;
	static constexpr bool VARIABLE = GetCellTypeIsVariable(CellType::CELL_TYPE);

public:
	static iGameCellArray* New() { return new iGameCellArray; }

	~iGameCellArray()
	{
		//if (this->Buffer->Size)
		//{
		//	igDebug("Delete Cell [type: " << GetIGCellTypeAsString(CELL_TYPE) << ", size: " << FormatByte(this->Buffer->GetBytes()) << "]");
		//}
		delete this->Buffer;
		delete this->Offset;
	}

	void Resize(size_t numCells, int ext = 1)
	{
		if constexpr (VARIABLE)
		{
			size_t newSize = ext;
			this->Buffer->Resize(newSize);
			if (this->NumberOfCells > numCells) {
				this->NumberOfCells = numCells;
			}
			this->Offset->Resize(numCells + 1);
		}
		else /*if(DIM_TYPE == FIXED)*/
		{
			size_t newSize = numCells * CellType::VERT_NUM;
			this->Buffer->Resize(newSize);
			if (this->NumberOfCells > numCells) {
				this->NumberOfCells = numCells;
			}
		}
	}

	int GetCell(igIndex cellId, igIndex* cell) {
		if constexpr (VARIABLE)
		{
			igIndex* pos = this->Buffer->Pointer + this->GetBeginOffset(cellId);
			int dim = this->GetCellSize(cellId);
			for (int i = 0; i < dim; i++)
			{
				cell[i] = pos[i];
			}
			return dim;
		}
		else /*if(DIM_TYPE == FIXED)*/
		{
			igIndex* pos = this->Buffer->Pointer + cellId * CellType::VERT_NUM;
			for (int i = 0; i < CellType::VERT_NUM; i++)
			{
				cell[i] = pos[i];
			}
			return CellType::VERT_NUM;
		}
	}

	CellType GetCell(igIndex cellId)
	{
		assert(0 <= cellId && cellId < this->NumberOfCells);
		if constexpr (VARIABLE)
		{
			igIndex* pos = this->Buffer->Pointer + this->GetBeginOffset(cellId);
			int dim = this->GetCellSize(cellId);
			return CellType(pos, dim);
		}
		else /*if(DIM_TYPE == FIXED)*/
		{
			igIndex* pos = this->Buffer->Pointer + cellId * VERT_NUM;
			return CellType(pos);
		}
	}

	void AddCell(igIndex* cell, int ncell)
	{
		if constexpr (VARIABLE)
		{
			igIndex beginOffset = this->GetBeginOffset(this->NumberOfCells);
			igIndex endOffset = beginOffset + ncell;
			if (endOffset > this->Buffer->Size) {
				igIndex newSize = std::max(endOffset, igIndex(beginOffset * 2));
				this->Buffer->Resize(newSize);
			}

			igIndex* Data = this->Buffer->Pointer + beginOffset;
			for (int i = 0; i < ncell; i++) {
				Data[i] = cell[i];
			}
			this->NumberOfCells++;
			this->Offset->AddId(endOffset);
		}
		else /*if(DIM_TYPE == FIXED)*/
		{
			assert(ncell == CellType::VERT_NUM);
			if (this->NumberOfCells * CellType::VERT_NUM >= this->Buffer->Size) {
				size_t newSize = (std::max(this->NumberOfCells + 1, this->NumberOfCells * 2)) * CellType::VERT_NUM;
				this->Buffer->Resize(newSize);
			}
			igIndex* Data = this->Buffer->Pointer + this->NumberOfCells * CellType::VERT_NUM;
			for (int i = 0; i < ncell; i++) {
				Data[i] = cell[i];
			}
			this->NumberOfCells++;
		}
	}
	void AddCell2(igIndex val0, igIndex val1) {
		igIndex value[2]{ val0,val1 };
		this->AddCell(value, 2);
	}

	void SetBuffer(igIndex* buffer, int size, int cellsize) {
		this->Buffer->Pointer = buffer;
		this->Buffer->Size = size;
		this->NumberOfCells = cellsize;
	}
	void SetBuffer(igIndex* buffer, int size, int cellsize, iGameIdArray* offset) {
		this->Buffer->Pointer = buffer;
		this->Buffer->Size = size;
		this->NumberOfCells = cellsize;
		this->Offset = offset;
	}

	igIndex* GetRawPointer() { return this->Buffer->Pointer; }
	igIndex* GetOffsetRawPointer() { static_assert(VARIABLE); return this->Offset ? this->Offset->GetRawPointer() : nullptr; }
	DataBuffer<igIndex>* GetBuffer() { return this->Buffer; }
	iGameIdArray* GetOffset() { static_assert(VARIABLE); return this->Offset; }
	void SetNumberOfCells(size_t number) {
		if constexpr (VARIABLE)
		{
			assert(number == this->Offset->GetNumberOfIds() - 1);
		}
		else /*if(DIM_TYPE == FIXED)*/
		{
			assert(number * CellType::VERT_NUM <= this->Buffer->Size);
		}
		this->NumberOfCells = number;
	}
	size_t GetNumberOfCells() { return this->NumberOfCells; }

protected:
	iGameCellArray() {
		this->Buffer = new DataBuffer<igIndex>;
		this->NumberOfCells = 0;

		this->Offset = nullptr;
		if constexpr (VARIABLE) {
			InitOffset();
		}
	};

	void InitOffset() {
		this->Offset = iGameIdArray::New();
		this->Offset->AddId(0);
	}

	igIndex GetBeginOffset(igIndex cellId) const {
		return this->Offset->GetId(cellId);
	}

	igIndex GetEndOffset(igIndex cellId) const {
		return this->Offset->GetId(cellId + 1);
	}

	igIndex GetCellSize(igIndex cellId) const {
		return this->GetEndOffset(cellId) - this->GetBeginOffset(cellId);
	}

	DataBuffer<igIndex>* Buffer;
	size_t NumberOfCells;

	iGameIdArray* Offset;
};

IGAME_NAMESPACE_END
#endif