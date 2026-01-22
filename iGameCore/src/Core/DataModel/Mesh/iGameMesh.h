#ifndef iGameMesh_h
#define iGameMesh_h

#include "iGameDataSet.h"

IGAME_NAMESPACE_BEGIN

class DeletedMap {
public:
	DeletedMap() {};
	~DeletedMap() {};

	struct Tagged {
		std::vector<uint8_t> Map;
		size_t Size{ 0 };

		void Init(int taggedSize) {
			int size = (taggedSize + 7) / 8;
			this->Map.resize(size, 0);
			this->Size = taggedSize;
		}

		void Reset() {
			this->Size = 0;
			this->Map.clear();
		}

		void AddTag() {
			if (this->Size % 8 == 0)
			{
				this->Map.emplace_back(0);
			}
			this->Size++;
		}

		void MarkDeleted(int idx) noexcept {
			this->Map[idx / 8] |= (1 << (idx % 8));
		}

		bool IsDeleted(int idx) const noexcept {
			return (this->Map[idx / 8] >> (idx % 8)) & 1;
		}
	};

	void Init(int elementSize = 1) {
		this->Map.resize(elementSize);
	}

	void Reset() {
		int size = this->Map.size();
		this->Map.clear();
		this->Map.resize(size);
	}

	Tagged* GetTag(int idx) { return &this->Map[idx]; }
	Tagged* operator[] (int idx) { return &this->Map[idx]; }

private:
	std::vector<Tagged> Map;
};

static constexpr IGCellType TypeTable[] = {
	IG_EMPTY_CELL,
	IG_VERTEX,
	IG_EDGE,
	IG_FACE,
	IG_TRIANGLE,
	IG_QUAD,
	IG_POLYGON,
	IG_VOLUME,
	IG_TETRA,
	IG_HEXAHEDRON,
	IG_POLYHEDRON,
	IG_PYRAMID,
	IG_PRISM
};

struct Tagged {
	static constexpr uint8_t DELETE_MASK = 0x80;
	static constexpr uint8_t CELL_TYPE_MASK = 0x7f;

	static uint8_t Encode(IGCellType type) noexcept
	{
		const uint8_t typeIndex = static_cast<uint8_t>(type);
		return (typeIndex & CELL_TYPE_MASK);
	}

	Tagged(IGCellType cellType) noexcept
		: Value(Encode(cellType))
	{
	}

	uint8_t GetTypeIndex() const noexcept { return (this->Value & CELL_TYPE_MASK); }

	IGCellType GetCellType() const noexcept { return TypeTable[this->GetTypeIndex()]; }

	void MarkDeleted() noexcept { this->Value |= DELETE_MASK; }

	bool IsDeleted() const noexcept { return (this->Value & DELETE_MASK) >> 7 == 1; }

	uint8_t Value;
};

class CellMap {
public:
	CellMap() {};
	~CellMap() {};

	void AddCell(IGCellType cellType) { this->Map.emplace_back(cellType); }

	Tagged& GetTag(igIndex cellId) { return this->Map[cellId]; }
	const Tagged& GetTag(igIndex cellId) const { return this->Map[cellId]; }

protected:
	std::vector<Tagged> Map;
};

struct MappingData {
	igIndex* Tris{ nullptr };
	int NumTris{ 0 };
	igIndex* Quads{ nullptr };
	int NumQuads{ 0 };

	void SetTriData(igIndex* ptr, int size) {
		this->Tris = ptr;
		this->NumTris = size;
	}

	void SetQuadData(igIndex* ptr, int size) {
		this->Quads = ptr;
		this->NumQuads = size;
	}
};

class iGameMesh : public iGameObject {
	iGameDefineNewObjectMacro(iGameMesh, iGameObject);
	static constexpr int VERT = 0;
	static constexpr int EDGE = 1;
	static constexpr int FACE = 2;
	static constexpr int VOLUME = 3;

public:
	~iGameMesh() { };

	virtual void InitElements(iGameDataSet* DataSet)
	{
		this->DataSet = DataSet;
		this->Points = DataSet->GetPoints();
		this->PointData = DataSet->GetPointData();
		assert(this->Points != nullptr);
	}

	virtual void Mapping() = 0;
	MappingData* GetMappingData() { return this->RenderData; }

	void SetPoint(igIndex pid, const Point& p) { this->Points->SetPoint(pid, p); }
	Point& GetPoint(igIndex pid) { return this->Points->GetPoint(pid); }
	const Point& GetPoint(igIndex pid) const { return this->Points->GetPoint(pid); }

	iGamePoints* GetPoints() { return this->Points; }
	iGamePointData* GetPointData() { return this->PointData; }
	size_t GetNumberOfPoints() const { return this->Points->GetNumberOfPoints(); }
	iGameDataSet* GetDataSet() const { return this->DataSet; }
protected:
	iGameMesh() { this->RenderData = new MappingData; };

	iGameDataSet* DataSet{ nullptr };

	iGamePoints* Points{ nullptr };
	iGamePointData* PointData{ nullptr };
	MappingData* RenderData{ nullptr };
	iGameIntArray* tmpTris{ nullptr };
	iGameIntArray* tmpQuads{ nullptr };
};
IGAME_NAMESPACE_END
#endif