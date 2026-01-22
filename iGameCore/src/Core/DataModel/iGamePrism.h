#ifndef iGamePrism_h
#define iGamePrism_h

#include "iGameVolume.h"

IGAME_NAMESPACE_BEGIN
class iGamePrism : public iGameVolume {
	iGameDefineNewObjectMacro(iGamePrism, iGameVolume);
public:
	static constexpr int CELL_TYPE = IG_PRISM;
	static constexpr int FACE_TYPE = IG_POLYGON;
	static constexpr int VERT_NUM = 6;
	static constexpr int EDGE_NUM = 9;
	static constexpr int FACE_NUM = 5;
	inline static int FACE_INDEX_ARRAY[5][4] = {
		{0,2,1},{3,4,5},{0,1,4,3},{1,2,5,4},{2,0,3,5}
	};
	inline static int FACE_INDEX_COUNT[5] = {
		3,3,4,4,4
	};

	int GetVertNum() const override { return VERT_NUM; }
	int GetFaceNum() const override { return FACE_NUM; }
	int GetCellType() const override { return IG_PRISM; }

	igIndex& v0() { return this->Ids[0]; }
	igIndex& v1() { return this->Ids[1]; }
	igIndex& v2() { return this->Ids[2]; }
	igIndex& v3() { return this->Ids[3]; }
	igIndex& v4() { return this->Ids[4]; }
	igIndex& v5() { return this->Ids[5]; }
	const igIndex& v0() const { return this->Ids[0]; }
	const igIndex& v1() const { return this->Ids[1]; }
	const igIndex& v2() const { return this->Ids[2]; }
	const igIndex& v3() const { return this->Ids[3]; }
	const igIndex& v4() const { return this->Ids[4]; }
	const igIndex& v5() const { return this->Ids[5]; }
	igIndex& f0() { return this->FaceIds[0]; }
	igIndex& f1() { return this->FaceIds[1]; }
	igIndex& f2() { return this->FaceIds[2]; }
	igIndex& f3() { return this->FaceIds[3]; }
	igIndex& f4() { return this->FaceIds[4]; }
	const igIndex& f0() const { return this->FaceIds[0]; }
	const igIndex& f1() const { return this->FaceIds[1]; }
	const igIndex& f2() const { return this->FaceIds[2]; }
	const igIndex& f3() const { return this->FaceIds[3]; }
	const igIndex& f4() const { return this->FaceIds[4]; }
	iGamePrism(const iGamePrism& o) : iGameVolume(o) {}
	iGamePrism& operator=(const iGamePrism& o) { this->SuperClass::operator=(o); }

protected:
	iGamePrism(igIndex* Ids) : iGameVolume(Ids) { SetVertNum(VERT_NUM); }

	template<class CellType>
	friend class iGameCellArray;
};
IGAME_NAMESPACE_END
#endif