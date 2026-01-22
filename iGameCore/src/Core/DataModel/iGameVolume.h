#ifndef iGameVolume_h
#define iGameVolume_h

#include "iGameCell3D.h"

IGAME_NAMESPACE_BEGIN
class iGameVolume : public iGameCell3D {
	iGameDefineNewObjectMacro(iGameVolume, iGameCell3D);
public:
	static constexpr int CELL_TYPE = IG_VOLUME;
	static constexpr int FACE_TYPE = IG_FACE;

	virtual int GetFaceNum() const { return this->FaceNum; }
	virtual int GetEdgeNum() const { return this->EdgeNum; }
	int GetCellType() const override { return IG_VOLUME; }
	int GetVolumeType() const { return this->VolumeType; }

	igIndex& f(int i) { return this->FaceIds[i]; }
	const igIndex& f(int i) const { return this->FaceIds[i]; }
	void SetFaces(igIndex* ids, int n) { this->FaceIds = ids; this->FaceNum = n; }

	igIndex& e(int i) { return this->EdgeIds[i]; }
	const igIndex& e(int i) const { return this->EdgeIds[i]; }
	void SetEdges(igIndex* ids, int n) { this->EdgeIds = ids; this->EdgeNum = n; }

	void SetVolumeType(int type) { this->VolumeType = type; }
	void SetPolyhedron() { this->VolumeType = this->Ids[this->VertNum - 1]; this->VertNum--; }

	iGameVolume(const iGameVolume& o) : iGameCell3D(o) 
	{ SetFaces(o.FaceIds, o.FaceNum); SetEdges(o.EdgeIds, o.EdgeNum); }
	iGameVolume& operator=(const iGameVolume& o) 
	{ this->SuperClass::operator=(o); SetFaces(o.FaceIds, o.FaceNum); SetEdges(o.EdgeIds, o.EdgeNum);}
protected:
	iGameVolume() : iGameCell3D() {}
	iGameVolume(igIndex* Ids) : iGameCell3D(Ids) {}
	iGameVolume(igIndex* Ids, int VertNum) : iGameCell3D(Ids, VertNum) {}

	igIndex* FaceIds{ nullptr };
	int FaceNum{ 0 };

	igIndex* EdgeIds{ nullptr };
	int EdgeNum{ 0 };

	int VolumeType{ -1 };

	template<class CellType>
	friend class iGameCellArray;
};
IGAME_NAMESPACE_END
#endif