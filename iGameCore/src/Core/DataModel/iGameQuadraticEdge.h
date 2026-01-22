#ifndef iGameEdge_h
#define iGameEdge_h

#include "iGameCell.h"

IGAME_NAMESPACE_BEGIN
class iGameQuadraticEdge : public iGameCell {
	iGameDefineNewObjectMacro(iGameQuadraticEdge, iGameCell);
public:
	static constexpr int CELL_TYPE = IG_QUADRATIC_EDGE;
	static constexpr int VERT_NUM = 3;

	int GetVertNum() const override { return 3; }
	int GetCellType() const override { return IG_QUADRATIC_EDGE; }

	igIndex& v0() { return this->Ids[0]; }
	igIndex& v1() { return this->Ids[1]; }
	igIndex& v2() { return this->Ids[1]; }
	const igIndex& v0() const { return this->Ids[0]; }
	const igIndex& v1() const { return this->Ids[1]; }
	const igIndex& v2() const { return this->Ids[1]; }

	iGameQuadraticEdge(const iGameQuadraticEdge& o) : iGameCell(o) {}
	iGameQuadraticEdge& operator=(const iGameQuadraticEdge& o) { this->SuperClass::operator=(o); }
protected:
	iGameQuadraticEdge() : iGameCell() {}
	iGameQuadraticEdge(igIndex* Ids) : iGameCell(Ids) {}
	iGameQuadraticEdge(igIndex* Ids, int Dim) : iGameCell(Ids, Dim) {}

	template<class CellType>
	friend class iGameCellArray;
};

IGAME_NAMESPACE_END
#endif