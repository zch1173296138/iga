#ifndef iGamePolyhedron_h
#define iGamePolyhedron_h

#include "iGameVolume.h"

IGAME_NAMESPACE_BEGIN
class iGamePolyhedron : public iGameVolume {
	iGameDefineNewObjectMacro(iGamePolyhedron, iGameVolume);
public:
	static constexpr int CELL_TYPE = IG_POLYHEDRON;
	static constexpr int FACE_TYPE = IG_POLYGON;
	static constexpr int VERT_NUM = 0;
	static constexpr int EDGE_NUM = 0;
	static constexpr int FACE_NUM = 0;

	int GetCellType() const override { return IG_POLYHEDRON; }

	iGamePolyhedron(const iGamePolyhedron& o) : iGameVolume(o) {}
	iGamePolyhedron& operator=(const iGamePolyhedron& o) { this->SuperClass::operator=(o); }
protected:
	iGamePolyhedron() : iGameVolume() {}
	iGamePolyhedron(igIndex* Ids) : iGameVolume(Ids) {}
	iGamePolyhedron(igIndex* Ids, int VertNum) : iGameVolume(Ids, VertNum) {}

	template<class CellType>
	friend class iGameCellArray;
};
IGAME_NAMESPACE_END
#endif