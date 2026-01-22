#ifndef iGameCell3D_h
#define iGameCell3D_h

#include "iGameCell.h"

IGAME_NAMESPACE_BEGIN
class iGameCell3D : public iGameCell {
	iGameDefineNewObjectMacro(iGameCell3D, iGameCell);
public:
	static constexpr int CELL_TYPE = IG_EMPTY_CELL;
	
	iGameCell3D(const iGameCell3D& o) : iGameCell(o) {}
	iGameCell3D& operator=(const iGameCell3D& o) { this->SuperClass::operator=(o); }
protected:
	iGameCell3D() : iGameCell() {}
	iGameCell3D(igIndex* Ids) : iGameCell(Ids) {}
	iGameCell3D(igIndex* Ids, int Dim) : iGameCell(Ids, Dim) {}

	template<class CellType>
	friend class iGameCellArray;
};
IGAME_NAMESPACE_END
#endif