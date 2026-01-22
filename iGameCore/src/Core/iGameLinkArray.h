/**
 * @class   iGameLinkArray
 * @brief   存储邻接关系
 *
 * 使用方法
 * 1. SetNumberOfLinks(igIndex), 如构建顶点的邻接边，那么传入的参数应该
 *    是顶点的数量。
 * 2. SetCellArray(), 传入需要构建的Cell数组，如构建顶点的邻接边，那么传
 *    入Edges，构建顶点的邻接面，那么传入Faces。
 * 3. BuildLink()
 */
#ifndef iGameLinkArray_h
#define iGameLinkArray_h

#include "iGameAbstractLinkArray.h"
#include "iGameIdArray.h"
#include <list>

IGAME_NAMESPACE_BEGIN
class iGameLinkArray : public iGameAbstractLinkArray {
	iGameDefineNewObjectMacro(iGameLinkArray, iGameAbstractLinkArray);
public:
	static iGameLinkArray* New() { return new iGameLinkArray; }
	~iGameLinkArray();

	struct Link {
		uint8_t Capcity;
		uint8_t Size;
		igIndex* Array;

		Link() : Size(0), Capcity(0), Array(nullptr) {}
		Link& operator=(const Link& o) {
			this->Size = o.Size;
			this->Capcity = o.Capcity;
			this->Array = o.Array;
			return *this;
		}

		void Resize(uint8_t newSize) {
			igIndex i;
			igIndex* newArray;
			if ((newArray = new igIndex[newSize]) == nullptr)
			{
				return;
			}

			for (i = 0; i < this->Capcity && i < newSize; i++)
			{
				newArray[i] = this->Array[i];
			}

			if (this->Array)
			{
				delete[] this->Array;
			}
			this->Capcity = newSize;
			this->Array = newArray;
		}

		void AddId(igIndex id) {
			if (this->Size >= this->Capcity)
			{
				this->Resize(std::max(this->Size + 1, this->Capcity * 2));
			}
			this->Array[this->Size++] = id;
		}
	};

	void AddCell(igIndex* cell, igIndex ncell)
	{
		igIndex cellId = this->NumberOfCells;
		for (igIndex i = 0; i < ncell; i++)
		{
			this->Array[cell[i]].AddId(cellId);
		}
		this->NumberOfCells++;
	}

	void AddLink(igIndex idx, igIndex cellId)
	{
		this->Array[idx].AddId(cellId);
	}
	void InitNumberOfLinks()
	{
		this->Resize(this->NumberOfLinks);
	}

	// 开始构建
	void BuildLink() override;
	// 初始化
	void Initialize() override;

	void Squeeze() override;

	void Reset() override;

	void AddEmptyLink() override
	{
		if (this->NumberOfLinks >= this->Size) {
			this->Resize(std::max(this->NumberOfLinks + 1, igIndex(this->Size * 1.5)));
		}
		this->NumberOfLinks++;
	}

	const igIndex* GetLinkCells(igIndex idx, igIndex& n) const override {
		n = this->Array[idx].Size;
		return this->Array[idx].Array;
	}

protected:
	iGameLinkArray();

	void Resize(igIndex newSize);

	Link* Array;
	igIndex Size;
};

template<class ValueType, int BLOCK_SIZE>
class MemoryPool {
public:
	MemoryPool() { }
	~MemoryPool() { }

	int Allocate() {
		if (this->NumberOfAllocatedBlocks >= this->NumberOfBlocks) {
			this->Growth(std::max(this->NumberOfBlocks + 1, this->NumberOfBlocks * 2));
		}

		// Find a free block
		auto it = this->FreeBlocks.begin();
		assert(it != this->FreeBlocks.end());
		assert(it->Length >= 1);

		int beginIndex = it->BeginIndex;
		it->BeginIndex++;
		it->Length--;
		if (it->Length == 0) {
			this->FreeBlocks.erase(it);
		}
		this->NumberOfAllocatedBlocks++;
		return beginIndex;
	}

	void Deallocate(int blockId) {
		int index = blockId;
		if (index >= this->NumberOfBlocks || index < 0) {
			return;
		}
		auto it = this->FreeBlocks.begin();
		while (it != this->FreeBlocks.end()) {
			if (it->BeginIndex + it->Length == index) {
				it->Length++;
				if (std::next(it) != this->FreeBlocks.end() && std::next(it)->BeginIndex == it->BeginIndex + it->Length) {
					it->Length += std::next(it)->Length;
					this->FreeBlocks.erase(std::next(it));
				}
				return;
			}
			else if (index + 1 == it->BeginIndex) {
				it->BeginIndex = index;
				it->Length++;
				return;
			}
			else if (index < it->BeginIndex) {
				this->FreeBlocks.insert(it, { index, 1 });
				return;
			}
			++it;
		}
		this->FreeBlocks.push_back({ index, 1 });
	}

	ValueType* GetBlock(int blockId) {
		int index = blockId;
		return &Memptr[index * this->BlockSize];
	}

private:
	void Growth(int newSize) {
		Memptr.resize(newSize * BLOCK_SIZE, 0);
		this->FreeBlocks.push_back({ this->NumberOfBlocks, newSize - this->NumberOfBlocks });
		this->NumberOfBlocks = newSize;
	}

	struct FreeNode {
		int BeginIndex;
		int Length;
	};

	std::vector<ValueType> Memptr;
	std::list<FreeNode> FreeBlocks;

	int NumberOfAllocatedBlocks{ 0 };
	int NumberOfBlocks{ 0 };
};

class iGameNewLinkArray {
public:
	static constexpr int BLOCK_SIZE = 8;

	//void BuildLink() {
	//	this->LinkedListHeads.resize(this->NumberOfLinks);
	//	uint8_t* ncells = new uint8_t[this->NumberOfLinks]();

	//	igIndex i, j;
	//	igIndex* cell;
	//	igIndex ncell;
	//	size_t total_ncells = 0;

	//	for (i = 0; i < this->NumberOfCells; i++)
	//	{
	//		igIndex begin = GetBeginOffset(i);
	//		igIndex end = GetEndOffset(i);
	//		ncell = end - begin;
	//		cell = this->CellArray + begin;
	//		for (j = 0; j < ncell; j++)
	//		{
	//			ncells[cell[j]]++;
	//		}
	//	}

	//	for (i = 0; i < this->NumberOfLinks; i++)
	//	{
	//		if (ncells[i])
	//		{
	//			int blockId = MP.Allocate();
	//			this->BlockNodes.emplace_back(BlockNode(blockId, -1));

	//			LinkedListHead& Head = this->LinkedListHeads[i];
	//			Head.headId = this->BlockNodes.size() - 1;
	//			Head.rearId = Head.headId;
	//			Head.blockNum = ncells[i] / BLOCK_SIZE + 1;
	//			Head.size = 0;

	//			for (j = 1; j < Head.blockNum; j++) {
	//				int blockId = MP.Allocate();
	//				this->BlockNodes[Head.rearId].nextNodeId = this->BlockNodes.size();
	//				Head.rearId = this->BlockNodes.size();
	//				this->BlockNodes.emplace_back(BlockNode(blockId, -1));
	//			}
	//		}
	//	}

	//	for (i = 0; i < this->NumberOfCells; i++)
	//	{
	//		igIndex begin = GetBeginOffset(i);
	//		igIndex end = GetEndOffset(i);
	//		ncell = end - begin;
	//		cell = this->CellArray + begin;
	//		for (j = 0; j < ncell; j++)
	//		{
	//			LinkedListHead& Head = this->LinkedListHeads[cell[j]];
	//			igIndex* Data = MP.GetBlock(this->BlockNodes[Head.rearId].BlockId)
	//			Data[Head.Size % BLOCK_SIZE] = this->NumberOfEdges;
	//			Head.Size++;
	//		}
	//	}
	//}

private:

	igIndex GetBeginOffset(igIndex cellId) const {
		if (IdentityMapping) return CellDim * cellId;
		return this->CellOffset[cellId];
	}

	igIndex GetEndOffset(igIndex cellId) const {
		if (IdentityMapping) return CellDim * (cellId + 1);
		return this->CellOffset[cellId + 1];
	}

	igIndex GetCellSize(igIndex cellId) const {
		return this->GetEndOffset(cellId) - this->GetBeginOffset(cellId);
	}

	struct BlockNode {
		int blockId{ -1 }, nextNodeId{ -1 };
	};
	struct LinkedListHead {
		int headId{ -1 }, rearId{ -1 };
		uint8_t blockNum{ 0 }, size{ 0 };
	};

	std::vector<BlockNode> BlockNodes;
	std::vector<LinkedListHead> LinkedListHeads;

	MemoryPool<igIndex, 8> MP;

	igIndex NumberOfLinks;

	igIndex NumberOfCells;
	igIndex* CellArray;
	igIndex* CellOffset;
	igIndex CellDim;
	bool IdentityMapping;

};
IGAME_NAMESPACE_END
#endif