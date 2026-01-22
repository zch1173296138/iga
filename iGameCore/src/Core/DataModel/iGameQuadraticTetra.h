#ifndef iGameQuadraticTetra_h
#define iGameQuadraticTetra_h

#include "iGameVolume.h"

IGAME_NAMESPACE_BEGIN
class iGameQuadraticTetra : public iGameVolume {
	iGameDefineNewObjectMacro(iGameQuadraticTetra, iGameVolume);
public:
	static constexpr int CELL_TYPE = IG_QUADRATIC_TETRA;
	static constexpr int FACE_TYPE = IG_QUADRATIC_TRIANGLE;
	static constexpr int VERT_NUM = 10;
	static constexpr int FACE_NUM = 4;
	static int FACE_INDEX_ARRAY[4][3];
	static int FACE_INDEX_COUNT[4];

	int GetVertNum() const override { return VERT_NUM; }
	int GetFaceNum() const override { return FACE_NUM; }
	int GetCellType() const override { return IG_QUADRATIC_TETRA; }

	igIndex& v0() { return this->Ids[0]; }
	igIndex& v1() { return this->Ids[1]; }
	igIndex& v2() { return this->Ids[2]; }
	igIndex& v3() { return this->Ids[3]; }
	const igIndex& v0() const { return this->Ids[0]; }
	const igIndex& v1() const { return this->Ids[1]; }
	const igIndex& v2() const { return this->Ids[2]; }
	const igIndex& v3() const { return this->Ids[3]; }
	igIndex& f0() { return this->FaceIds[0]; }
	igIndex& f1() { return this->FaceIds[1]; }
	igIndex& f2() { return this->FaceIds[2]; }
	igIndex& f3() { return this->FaceIds[3]; }
	const igIndex& f0() const { return this->FaceIds[0]; }
	const igIndex& f1() const { return this->FaceIds[1]; }
	const igIndex& f2() const { return this->FaceIds[2]; }
	const igIndex& f3() const { return this->FaceIds[3]; }

	iGameQuadraticTetra(const iGameQuadraticTetra& o) : iGameVolume(o) {}
	iGameQuadraticTetra& operator=(const iGameQuadraticTetra& o) { this->SuperClass::operator=(o); }
protected:
	iGameQuadraticTetra() : iGameVolume() {}
	iGameQuadraticTetra(igIndex* Ids) : iGameVolume(Ids) {}
	iGameQuadraticTetra(igIndex* Ids, int Dim) : iGameVolume(Ids, Dim) {}

	template<class CellType>
	friend class iGameCellArray;
};

inline int iGameQuadraticTetra::FACE_INDEX_ARRAY[4][3] = {
  {0,1,3},{1,2,3},{2,0,3},{0,2,1}
};
inline int iGameQuadraticTetra::FACE_INDEX_COUNT[4] = {
  3,3,3,3
};
IGAME_NAMESPACE_END
#endif