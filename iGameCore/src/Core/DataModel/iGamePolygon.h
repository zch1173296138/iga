#ifndef iGamePolygon_h
#define iGamePolygon_h

#include "iGameFace.h"

IGAME_NAMESPACE_BEGIN
class iGamePolygon : public iGameFace {
	iGameDefineNewObjectMacro(iGamePolygon, iGameFace);
public:
	static constexpr int CELL_TYPE = IG_POLYGON;
	static constexpr int VERT_NUM = 0;
	static constexpr int EDGE_NUM = 0;

	int GetCellType() const override { return IG_POLYGON; }

	iGamePolygon(const iGamePolygon& o) : iGameFace(o) {}
	iGamePolygon& operator=(const iGamePolygon& o) { this->SuperClass::operator=(o); }
protected:
	iGamePolygon() : iGameFace() { this->FaceType = IG_POLYGON; }
	iGamePolygon(igIndex* Ids) : iGameFace(Ids) { this->FaceType = IG_POLYGON; }
	iGamePolygon(igIndex* Ids, int Dim) : iGameFace(Ids, Dim) { this->FaceType = IG_POLYGON; }

	template<class CellType>
	friend class iGameCellArray;
};
IGAME_NAMESPACE_END
#endif