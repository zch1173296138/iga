#ifndef iGameQuadraticTriangle_h
#define iGameQuadraticTriangle_h

#include "iGameFace.h"

IGAME_NAMESPACE_BEGIN
class iGameQuadraticTriangle : public iGameFace {
	iGameDefineNewObjectMacro(iGameQuadraticTriangle, iGameFace);
public:
	static constexpr int CELL_TYPE = IG_QUADRATIC_TRIANGLE;
	static constexpr int VERT_NUM = 6;
	static constexpr int EDGE_NUM = 3;

	int GetVertNum() const override { return VERT_NUM; }
	int GetCellType() const override { return IG_QUADRATIC_TRIANGLE; }

	igIndex& v0() { return this->Ids[0]; }
	igIndex& v1() { return this->Ids[1]; }
	igIndex& v2() { return this->Ids[2]; }
	igIndex& v3() { return this->Ids[2]; }
	igIndex& v4() { return this->Ids[2]; }
	igIndex& v5() { return this->Ids[2]; }


	const igIndex& v0() const { return this->Ids[0]; }
	const igIndex& v1() const { return this->Ids[1]; }
	const igIndex& v2() const { return this->Ids[2]; }
	const igIndex& v3() const { return this->Ids[2]; }
	const igIndex& v4() const { return this->Ids[2]; }
	const igIndex& v5() const { return this->Ids[2]; }

	igIndex& e0() { return this->EdgeIds[0]; }
	igIndex& e1() { return this->EdgeIds[1]; }
	igIndex& e2() { return this->EdgeIds[2]; }
	const igIndex& e0() const { return this->EdgeIds[0]; }
	const igIndex& e1() const { return this->EdgeIds[1]; }
	const igIndex& e2() const { return this->EdgeIds[2]; }

	iGameQuadraticTriangle(const iGameQuadraticTriangle& o) : iGameFace(o) {}
	iGameQuadraticTriangle& operator=(const iGameQuadraticTriangle& o) { this->SuperClass::operator=(o); }
protected:
	iGameQuadraticTriangle() : iGameFace() {}
	iGameQuadraticTriangle(igIndex* Ids) : iGameFace(Ids) { }
	iGameQuadraticTriangle(igIndex* Ids, int Dim) : iGameFace(Ids, Dim) {}
	iGameQuadraticTriangle(igIndex* Ids, igIndex* EdgeIds) : iGameFace(Ids, EdgeIds) {}


	template<class CellType>
	friend class iGameCellArray;
};
IGAME_NAMESPACE_END
#endif