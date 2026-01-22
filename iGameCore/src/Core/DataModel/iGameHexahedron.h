#ifndef iGameHexahedron_h
#define iGameHexahedron_h

#include "iGameVolume.h"

IGAME_NAMESPACE_BEGIN
class iGameHexahedron : public iGameVolume {
	iGameDefineNewObjectMacro(iGameHexahedron, iGameVolume);
public:
	static constexpr int CELL_TYPE = IG_HEXAHEDRON;
	static constexpr int FACE_TYPE = IG_QUAD;
	static constexpr int VERT_NUM = 8;
	static constexpr int EDGE_NUM = 12;
	static constexpr int FACE_NUM = 6;
	inline static int FACE_INDEX_ARRAY[6][4] = {
		{0,3,2,1},{0,4,7,3},{0,1,5,4},{4,5,6,7},{1,2,6,5},{2,3,7,6}
	};
	inline static int FACE_INDEX_COUNT[6] = {
		4,4,4,4,4,4
	};

	int GetVertNum() const override { return VERT_NUM; }
	int GetFaceNum() const override { return FACE_NUM; }
	int GetCellType() const override { return IG_HEXAHEDRON; }

	igIndex& v0() { return this->Ids[0]; }
	igIndex& v1() { return this->Ids[1]; }
	igIndex& v2() { return this->Ids[2]; }
	igIndex& v3() { return this->Ids[3]; }
	igIndex& v4() { return this->Ids[4]; }
	igIndex& v5() { return this->Ids[5]; }
	igIndex& v6() { return this->Ids[6]; }
	igIndex& v7() { return this->Ids[7]; }
	const igIndex& v0() const { return this->Ids[0]; }
	const igIndex& v1() const { return this->Ids[1]; }
	const igIndex& v2() const { return this->Ids[2]; }
	const igIndex& v3() const { return this->Ids[3]; }
	const igIndex& v4() const { return this->Ids[4]; }
	const igIndex& v5() const { return this->Ids[5]; }
	const igIndex& v6() const { return this->Ids[6]; }
	const igIndex& v7() const { return this->Ids[7]; }
	igIndex& f0() { return this->FaceIds[0]; }
	igIndex& f1() { return this->FaceIds[1]; }
	igIndex& f2() { return this->FaceIds[2]; }
	igIndex& f3() { return this->FaceIds[3]; }
	igIndex& f4() { return this->FaceIds[4]; }
	igIndex& f5() { return this->FaceIds[5]; }
	const igIndex& f0() const { return this->FaceIds[0]; }
	const igIndex& f1() const { return this->FaceIds[1]; }
	const igIndex& f2() const { return this->FaceIds[2]; }
	const igIndex& f3() const { return this->FaceIds[3]; }
	const igIndex& f4() const { return this->FaceIds[4]; }
	const igIndex& f5() const { return this->FaceIds[5]; }

	iGameHexahedron(const iGameHexahedron& o) : iGameVolume(o) {}
	iGameHexahedron& operator=(const iGameHexahedron& o) { this->SuperClass::operator=(o); }
protected:
	iGameHexahedron(igIndex* Ids) : iGameVolume(Ids) { SetVertNum(VERT_NUM); }

	template<class CellType>
	friend class iGameCellArray;
};


IGAME_NAMESPACE_END
#endif