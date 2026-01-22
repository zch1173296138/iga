#ifndef iGameQuad_h
#define iGameQuad_h

#include "iGameFace.h"

IGAME_NAMESPACE_BEGIN
class iGameQuad : public iGameFace {
	iGameDefineNewObjectMacro(iGameQuad, iGameFace);
public:
	static constexpr int CELL_TYPE = IG_QUAD;
	static constexpr int VERT_NUM = 4;
	static constexpr int EDGE_NUM = 4;

	int GetVertNum() const override { return 4; }
	int GetCellType() const override { return IG_QUAD; }

	igIndex& v0() { return this->Ids[0]; }
	igIndex& v1() { return this->Ids[1]; }
	igIndex& v2() { return this->Ids[2]; }
	igIndex& v3() { return this->Ids[3]; }
	const igIndex& v0() const { return this->Ids[0]; }
	const igIndex& v1() const { return this->Ids[1]; }
	const igIndex& v2() const { return this->Ids[2]; }
	const igIndex& v3() const { return this->Ids[3]; }

	igIndex& e0() { return this->EdgeIds[0]; }
	igIndex& e1() { return this->EdgeIds[1]; }
	igIndex& e2() { return this->EdgeIds[2]; }
	igIndex& e3() { return this->EdgeIds[3]; }
	const igIndex& e0() const { return this->EdgeIds[0]; }
	const igIndex& e1() const { return this->EdgeIds[1]; }
	const igIndex& e2() const { return this->EdgeIds[2]; }
	const igIndex& e3() const { return this->EdgeIds[3]; }

	iGameQuad(const iGameQuad& o) : iGameFace(o) {}
	iGameQuad& operator=(const iGameQuad& o) { this->SuperClass::operator=(o); }
protected:
	iGameQuad() : iGameFace() { this->VertNum = 4; this->FaceType = IG_QUAD; }
	iGameQuad(igIndex* Ids) : iGameFace(Ids) { this->VertNum = 4; this->FaceType = IG_QUAD; }

	template<class CellType>
	friend class iGameCellArray;
};
IGAME_NAMESPACE_END
#endif