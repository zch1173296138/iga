/**
 * @class   iGameEdgeTable
 * @brief   边表
 *
 * 用于构建边
 */
#ifndef iGameEdgeTable_h
#define iGameEdgeTable_h

#include "iGameObject.h"
#include "iGameCellArray.h"
#include "iGameIdArray.h"

IGAME_NAMESPACE_BEGIN
//class iGameEdgeTable : public iGameObject {
//    iGameDefineNewObjectMacro(iGameEdgeTable, iGameObject);
//public:
//    static iGameEdgeTable* New() {
//        return new iGameEdgeTable;
//    }
//
//    ~iGameEdgeTable() 
//    {
//        for (int i = 0; i < this->Size; i++)
//        {
//            delete this->Array[i];
//        }
//    }
//
//    igIndex IsEdge(igIndex p1, igIndex p2) 
//    {
//        igIndex index, search;
//
//        if (p1 < p2)
//        {
//            index = p1;
//            search = p2;
//        }
//        else
//        {
//            index = p2;
//            search = p1;
//        }
//
//        if (index >= this->Size || !this->Array || this->Array[index] == nullptr)
//        {
//            return (-1);
//        }
//
//        igIndex i;
//        igIndex e[2];
//        for (i = 0; i < this->Array[index]->GetNumberOfIds(); i++)
//        {
//            igIndex idx = this->Array[index]->GetId(i);
//            this->Edges->GetCell(idx, e);
//            if (index + search == e[0] + e[1]) {
//                return idx;
//            }
//        }
//        return (-1);
//    }
//
//    void InsertEdge(igIndex p1, igIndex p2)
//    {
//        igIndex index, search;
//
//        if (p1 < p2)
//        {
//            index = p1;
//            search = p2;
//        }
//        else
//        {
//            index = p2;
//            search = p1;
//        }
//
//        if (index >= this->Size)
//        {
//            size_t newSize = std::max(index + 1, this->Size * 2);
//            this->Resize(newSize);
//        }
//
//        if (this->Array[index] == nullptr)
//        {
//            this->Array[index] = iGameIdArray::New();
//            this->Array[index]->Resize(8);
//        }
//        
//        this->Array[index]->AddId(this->NumberOfEdges);
//        this->Edges->AddCell2(p1, p2);
//        this->NumberOfEdges++;
//    }
//
//    size_t GetNumberOfEdges() { return this->NumberOfEdges; }
//    iGameCellArray<iGameEdge>* GetOutput() { return this->Edges; }
//
//protected:
//    iGameEdgeTable() {
//        this->Array = nullptr;
//        this->NumberOfEdges = 0;
//        this->Size = 0;
//        this->Edges = iGameCellArray<iGameEdge>::New();
//    }
//
//    void Resize(igIndex newSize) {
//        igIndex i;
//        iGameIdArray** newArray;
//
//        newArray = new iGameIdArray*[newSize];
//        memcpy(newArray, this->Array, this->Size * sizeof(*newArray));
//        for (i = this->Size; i < newSize; i++)
//        {
//            newArray[i] = nullptr;
//        }
//
//        if (this->Array)
//        {
//            delete[] this->Array;
//        }
//        this->Size = newSize;
//        this->Array = newArray;
//    }
//
//    iGameIdArray** Array;
//    igIndex Size;
//
//    iGameCellArray<iGameEdge>* Edges;
//    igIndex NumberOfEdges;
//};

class iGameEdgeTable : public iGameObject {
    iGameDefineNewObjectMacro(iGameEdgeTable, iGameObject);
    static constexpr int BLOCK_SIZE = 8;

public:
    static iGameEdgeTable* New() {
        return new iGameEdgeTable;
    }

    ~iGameEdgeTable()
    {

    }

    void Initialize(int vertices_num) {
        this->NodeHead.resize(vertices_num);
    }

    igIndex IsEdge(igIndex p1, igIndex p2)
    {
        igIndex index, search, sum;
        sum = p1 + p2;
        if (p1 < p2)
        {
            index = p1;
            search = p2;
        }
        else
        {
            index = p2;
            search = p1;
        }

        if (index >= this->NodeHead.size() || GetBlockHead(index).NodeId == -1)
        {
            return (-1);
        }

        igIndex i, j, nodeId, size;
        igIndex e[2];
        BlockHead& Head = GetBlockHead(index);
        nodeId = Head.NodeId;
        for (i = 0; i < Head.BlockNum; i++)
        {
            BlockNode& node = GetBlockNode(nodeId);
            igIndex* Data = GetBlockPointer(node.BlockId);
            for (j = 0; j < (i == Head.BlockNum - 1 ? (Head.Size - 1) % BLOCK_SIZE + 1 : BLOCK_SIZE); j++)
            {
                igIndex idx = Data[j];
                this->Edges->GetCell(idx, e);
                if (sum == e[0] + e[1]) {
                    return idx;
                }
            }
            nodeId = node.NextNodeId;
        }
        return (-1);
    }

    void InsertEdge(igIndex p1, igIndex p2)
    {
        igIndex index, search;

        if (p1 < p2)
        {
            index = p1;
            search = p2;
        }
        else
        {
            index = p2;
            search = p1;
        }

        if (index >= this->NodeHead.size())
        {
            size_t newSize = std::max(index + 1, igIndex(this->NodeHead.size() * 1.5));
            this->NodeHead.resize(newSize);
        }

        BlockHead& Head = GetBlockHead(index);
        if (Head.NodeId == -1) {
            int blockId = Mp.Allocate();
            this->Nodes.emplace_back(BlockNode(blockId, -1));

            BlockHead& Head = GetBlockHead(index);
            Head.NodeId = this->Nodes.size() - 1;
            Head.RearId = Head.NodeId;
            Head.BlockNum = 1;
            Head.Size = 0;
        }

        if (Head.Size == Head.BlockNum * BLOCK_SIZE) {
            int blockId = Mp.Allocate();
            this->Nodes[Head.RearId].NextNodeId = this->Nodes.size();
            Head.RearId = this->Nodes.size();
            Head.BlockNum++;
            this->Nodes.emplace_back(BlockNode(blockId, -1));
        }

        igIndex* Data = GetBlockPointer(Nodes[Head.RearId].BlockId);
        Data[Head.Size % BLOCK_SIZE] = this->NumberOfEdges;
        Head.Size++;

        this->Edges->AddCell2(p1, p2);
        this->NumberOfEdges++;
    }

    size_t GetNumberOfEdges() { return this->NumberOfEdges; }
    iGameCellArray<iGameEdge>* GetOutput() { return this->Edges; }

protected:
    iGameEdgeTable() {
        this->Edges = iGameCellArray<iGameEdge>::New();
        this->NumberOfEdges = 0;
        this->Mp.SetBlockSize(BLOCK_SIZE);
    }

    template<class ValueType>
    class MemoryPool {
    public:
        MemoryPool() {}
        ~MemoryPool() {}

        //struct Block {
        //    int id;
        //    ValueType* address;
        //    Block() : id(0), address(nullptr) {}
        //    Block(int id, char* address) : id(id), address(address) {}
        //};

        void SetBlockSize(int blockSize) {
            this->BlockSize = blockSize;
        }

        int Allocate() {
            if (this->BlockId >= this->NumberOfBlocks) {
                this->Resize(std::max(this->BlockId + 1, this->NumberOfBlocks * 2));
            }
            return this->BlockId++;
        }

        ValueType* GetBlock(int index) {
            //return Block{ index, &Memptr[index * this->BlockSize] };
            return &Memptr[index * this->BlockSize];
        }

    private:
        void Resize(int newSize) {
            Memptr.resize(newSize * this->BlockSize, 0);
            this->NumberOfBlocks = newSize;
        }

        std::vector<ValueType> Memptr;
        int BlockId{ 0 };

        int NumberOfBlocks{ 0 };
        int BlockSize{ 0 };
    };

    struct BlockNode {
        int BlockId{ -1 }, NextNodeId{ -1 };
        BlockNode(int BlockId, int NextNodeId) :BlockId(BlockId), NextNodeId(NextNodeId) {}
    };
    struct BlockHead {
        int NodeId{ -1 }, RearId{ -1 };
        uint8_t BlockNum{ 0 }, Size{ 0 };
    };

    igIndex* GetBlockPointer(int blockId) {
        return Mp.GetBlock(blockId);
    }

    BlockNode& GetBlockNode(int id) {
        return this->Nodes[id];
    }
    BlockHead& GetBlockHead(int id) {
        return this->NodeHead[id];
    }

    MemoryPool<igIndex> Mp;

    std::vector<BlockNode> Nodes;
    std::vector<BlockHead> NodeHead;

    iGameCellArray<iGameEdge>* Edges;
    igIndex NumberOfEdges;
};

IGAME_NAMESPACE_END
#endif