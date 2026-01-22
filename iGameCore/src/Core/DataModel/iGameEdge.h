#ifndef iGameEdge_h
#define iGameEdge_h

#include "iGameCell.h"

IGAME_NAMESPACE_BEGIN
class iGameEdge : public iGameCell {
	iGameDefineNewObjectMacro(iGameEdge, iGameCell);
public:
	static constexpr int CELL_TYPE = IG_EDGE;
	static constexpr int VERT_NUM = 2;

	int GetVertNum() const override { return 2; }
	int GetCellType() const override { return IG_EDGE; }

	igIndex& v0() { return this->Ids[0]; }
	igIndex& v1() { return this->Ids[1]; }
	const igIndex& v0() const { return this->Ids[0]; }
	const igIndex& v1() const { return this->Ids[1]; }

	iGameEdge(const iGameEdge& o) : iGameCell(o) {}
	iGameEdge& operator=(const iGameEdge& o) { this->SuperClass::operator=(o); }
protected:
	iGameEdge() : iGameCell() {}
	iGameEdge(igIndex* Ids) : iGameCell(Ids) {}
	iGameEdge(igIndex* Ids, int Dim) : iGameCell(Ids, Dim) {}

	template<class CellType>
	friend class iGameCellArray;
};

IGAME_NAMESPACE_END
#endif