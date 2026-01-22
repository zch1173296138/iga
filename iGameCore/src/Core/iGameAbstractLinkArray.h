/**
 * @class   iGameAbstractLinkArray
 * @brief   存储邻接关系
 */
#ifndef iGameAbstractLinkArray_h
#define iGameAbstractLinkArray_h

#include "iGameDataSet.h"

IGAME_NAMESPACE_BEGIN
class iGameAbstractLinkArray : public iGameObject {
	iGameDefineNewObjectMacro(iGameAbstractLinkArray, iGameObject);
public:
	~iGameAbstractLinkArray() {}

	virtual void BuildLink() = 0;

	virtual void Initialize() = 0;

	virtual void Squeeze() = 0;

	virtual void Reset() = 0;

	virtual void AddEmptyLink() = 0;

	virtual const igIndex* GetLinkCells(igIndex idx, igIndex& n) const = 0;

	void SetNumberOfLinks(igIndex n) { this->NumberOfLinks = n; }
	void SetNumberOfCells(igIndex n) { this->NumberOfCells = n; }
	void SetCellDim(igIndex dim) { this->CellDim = dim; this->IdentityMapping = true; }
	void SetCellOffset(igIndex* offset) { this->CellOffset = offset; this->IdentityMapping = false; }
	void SetCellArray(igIndex* Array) { this->CellArray = Array; }

protected:
	iGameAbstractLinkArray() {
		this->NumberOfLinks = 0;
		this->NumberOfCells = 0;
		this->CellDim = 0;
		this->CellArray = nullptr;
		this->CellOffset = nullptr;
		this->IdentityMapping = false;
	}

	igIndex GetBeginOffset(igIndex cellId) const {
		if (IdentityMapping) return CellDim * cellId;
		return this->CellOffset[cellId];
	}

	igIndex GetEndOffset(igIndex cellId) const {
		if (IdentityMapping) return CellDim * (cellId + 1);
		return this->CellOffset[cellId + 1];
	}

	igIndex GetCellSize(igIndex cellId) const {
		return this->GetEndOffset(cellId) - this->GetBeginOffset(cellId);
	}

	igIndex NumberOfLinks;
	igIndex NumberOfCells;

	igIndex* CellArray;
	igIndex* CellOffset;
	igIndex CellDim;
	bool IdentityMapping;

};
IGAME_NAMESPACE_END
#endif