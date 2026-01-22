#ifndef iGameTetra_h
#define iGameTetra_h

#include "iGameVolume.h"

IGAME_NAMESPACE_BEGIN
class iGameTetra : public iGameVolume {
	iGameDefineNewObjectMacro(iGameTetra, iGameVolume);
public:
	static constexpr int CELL_TYPE = IG_TETRA;
	static constexpr int FACE_TYPE = IG_TRIANGLE;
	static constexpr int VERT_NUM = 4;
	static constexpr int EDGE_NUM = 6;
	static constexpr int FACE_NUM = 4;
	inline static int FACE_INDEX_ARRAY[4][3] = {
		{0,1,3},{1,2,3},{2,0,3},{0,2,1}
	};
	inline static int FACE_INDEX_COUNT[4] = {
	    3,3,3,3
	};

	int GetVertNum() const override { return VERT_NUM; }
	int GetFaceNum() const override { return FACE_NUM; }
	int GetCellType() const override { return IG_TETRA; }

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

	iGameTetra(const iGameTetra& o) : iGameVolume(o) {}
	iGameTetra& operator=(const iGameTetra& o) { this->SuperClass::operator=(o); }
protected:
	iGameTetra(igIndex* Ids) : iGameVolume(Ids) { SetVertNum(VERT_NUM); }

	template<class CellType>
	friend class iGameCellArray;
};
IGAME_NAMESPACE_END
#endif