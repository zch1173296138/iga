#ifndef iGameCell_h
#define iGameCell_h

#include "iGameObject.h"
#include "iGamePoints.h"
#include "iGameCellType.h"

IGAME_NAMESPACE_BEGIN
class iGameCell : public iGameObject {
	iGameDefineNewObjectMacro(iGameCell, iGameObject);
public:
	static constexpr int CELL_TYPE = IG_EMPTY_CELL;

	virtual int GetVertNum() const { return this->VertNum; }
	virtual int GetCellType() const { return IG_EMPTY_CELL; }

	virtual igIndex* GetIds() { return this->Ids; }
	virtual const igIndex* GetIds()const { return this->Ids; }

	virtual igIndex& v(int i) { return this->Ids[i]; }
	virtual const igIndex& v(int i) const { return this->Ids[i]; }

	iGameCell(const iGameCell& o) {
		this->Ids = o.Ids;
		this->VertNum = o.VertNum;
	};
	iGameCell& operator=(const iGameCell& o) {
		this->Ids = o.Ids;
		this->VertNum = o.VertNum;
	}
protected:
	iGameCell() { };
	iGameCell(igIndex* Ids) { this->Ids = Ids; }
	iGameCell(igIndex* Ids, int VertNum) {
		this->Ids = Ids;
		this->VertNum = VertNum;
	}

	void SetVertNum(int num) {
		this->VertNum = num;
	}

	igIndex* Ids{ nullptr };
	int VertNum{ 0 };

	template<class CellType>
	friend class iGameCellArray;
};
IGAME_NAMESPACE_END
#endif