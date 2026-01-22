#ifndef iGameTriangle_h
#define iGameTriangle_h

#include "iGameFace.h"

IGAME_NAMESPACE_BEGIN
class iGameTriangle : public iGameFace {
	iGameDefineNewObjectMacro(iGameTriangle, iGameFace);
public:
	static constexpr int CELL_TYPE = IG_TRIANGLE;
	static constexpr int VERT_NUM = 3;
	static constexpr int EDGE_NUM = 3;

	int GetVertNum() const override { return VERT_NUM; }
	int GetCellType() const override { return IG_TRIANGLE; }

	igIndex& v0() { return this->Ids[0]; }
	igIndex& v1() { return this->Ids[1]; }
	igIndex& v2() { return this->Ids[2]; }
	const igIndex& v0() const { return this->Ids[0]; }
	const igIndex& v1() const { return this->Ids[1]; }
	const igIndex& v2() const { return this->Ids[2]; }
	igIndex& e0() { return this->EdgeIds[0]; }
	igIndex& e1() { return this->EdgeIds[1]; }
	igIndex& e2() { return this->EdgeIds[2]; }
	const igIndex& e0() const { return this->EdgeIds[0]; }
	const igIndex& e1() const { return this->EdgeIds[1]; }
	const igIndex& e2() const { return this->EdgeIds[2]; }

	iGameTriangle(const iGameTriangle& o) : iGameFace(o) {}
	iGameTriangle& operator=(const iGameTriangle& o) { this->SuperClass::operator=(o); }
protected:
	iGameTriangle() : iGameFace() { this->VertNum = 3; this->FaceType = IG_TRIANGLE; }
	iGameTriangle(igIndex* Ids) : iGameFace(Ids) { this->VertNum = 3; this->FaceType = IG_TRIANGLE; }

	template<class CellType>
	friend class iGameCellArray;
};
IGAME_NAMESPACE_END
#endif