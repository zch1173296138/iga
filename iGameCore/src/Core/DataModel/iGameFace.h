#ifndef iGameFace_h
#define iGameFace_h

#include "iGameCell.h"
#include "iGameEdge.h"

IGAME_NAMESPACE_BEGIN
class iGameFace : public iGameCell {
	iGameDefineNewObjectMacro(iGameFace, iGameCell);
public:
	static constexpr int CELL_TYPE = IG_FACE;

	int GetCellType() const override { return IG_FACE; }
	int GetFaceType() const { return this->FaceType; }

	igIndex& e(int i) { return this->EdgeIds[i]; }
	const igIndex& e(int i) const { return this->EdgeIds[i]; }

	virtual void ComputeNormal() {}
	virtual void ComputeQuadric() {}
	virtual void ComputeCentroid() {}
	virtual void ComputeArea() {}
	virtual void IsIn() {}
	virtual void Circumcircle() {}

	bool IsTriangle() const { return this->VertNum == 3; }
	bool IsQuad() const { return this->VertNum == 4; }

	void SetEdges(igIndex* ids) { this->EdgeIds = ids; }
	void SetFaceType(int type) { this->FaceType = type; }

	iGameFace(const iGameFace& o) : iGameCell(o) { SetEdges(o.EdgeIds); SetFaceType(o.GetFaceType()); }
	iGameFace& operator=(const iGameFace& o)
	{
		this->SuperClass::operator=(o); SetEdges(o.EdgeIds); SetFaceType(o.GetFaceType());
	}
protected:
	iGameFace() : iGameCell() {}
	iGameFace(igIndex* Ids) : iGameCell(Ids) {}
	iGameFace(igIndex* Ids, int Dim) : iGameCell(Ids, Dim) {}

	igIndex* EdgeIds{ nullptr };
	int FaceType{ -1 };

	template<class CellType>
	friend class iGameCellArray;
};
IGAME_NAMESPACE_END
#endif