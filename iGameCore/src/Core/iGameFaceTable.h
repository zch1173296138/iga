/**
 * @class   iGameFaceTable
 * @brief   
 * 
 * 用于构建面
 */
#ifndef iGameFaceTable_h
#define iGameFaceTable_h

#include "iGameObject.h"
#include "iGameCellArray.h"
#include "iGameIdArray.h"

IGAME_NAMESPACE_BEGIN
template<class FaceType>
class iGameFaceTable : public iGameObject {
    typedef iGameFaceTable<FaceType> SelfType;
    iGameDefineNewTemplateObjectMacro(SelfType, iGameObject);

public:
    static iGameFaceTable* New() {
        return new iGameFaceTable;
    }

    ~iGameFaceTable()
    {
        for (int i = 0; i < this->Size; i++)
        {
            if (this->Array[i])
            {
                delete this->Array[i];
            }
        }
    }

    igIndex IsFace(igIndex* face, int size)
    {
        //InsertionSort(face, this->Interval);
        igIndex i, index = face[0], k = 0, sum = face[0];
        for (i = 1; i < size; i++) // 找到最小的索引作为index，这样能保存很少的邻接关系
        {
            sum += face[i];
            if (face[i] < index)
            {
                index = face[i];
                k = i;
            }
        }

        if (index >= this->Size || !this->Array || this->Array[index] == nullptr)
        {
            return (-1);
        }

        igIndex f[16], j, t;
        for (i = 0; i < this->Array[index]->GetNumberOfIds(); i += 2)
        {
            igIndex idx = this->Array[index]->GetId(i);           // 该面在Faces数组中的索引
            igIndex index_sum = this->Array[index]->GetId(i + 1); // 该面的顶点索引和
            if (sum == index_sum)                                 // 只有当顶点索引和相同时，才进行下一步检查
            {
                this->Faces->GetCell(idx, f);                     // 获取该面

                //j = 0;
                //// 定位到index为起始位置，比如face:[0,1,2,3] f[2,3,0,1], 那么k = 0, j = 2
                //// 假设这里索引是有相同顺序的，如果face:[0,1,2] f[2,1,0]就不行
                //while (f[j++] != index);                          
                //for (t = 0; t < this->Interval; t++)
                //{
                //    // 当有一个索引不相同时，退出循环
                //    if (f[(j++) % this->Interval] != face[(k++) % this->Interval]) 
                //    {
                //        t = this->Interval + 1;
                //        break;
                //    }
                //}
                //// 只有遍历完所有的索引，且 t == this->Interval 时，返回该面的索引
                //if (t == this->Interval)
                //{
                //    return idx;
                //}
                
                // 另一种方式，遍历size次，看有几个索引相同
                int c = 0;
                for (j = 0; j < size; j++)
                {
                    for (t = 0; t < size; t++)
                    {
                        if (face[j] == f[t])
                        {
                            c++;
                            break;
                        }
                    }
                }
                if (c == size) return idx;
            }

        }
        return (-1);
    }

    void InsertFace(igIndex* face, int size)
    {
        igIndex i, index = face[0], sum = face[0];
        for (i = 1; i < size; i++)
        {
            sum += face[i];
            if (face[i] < index)
            {
                index = face[i];
            }
        }

        if (index >= this->Size)
        {
            igIndex newSize = std::max(index + 1, this->Size * 2);
            this->Resize(newSize);
        }

        if (this->Array[index] == nullptr)
        {
            this->Array[index] = iGameIdArray::New();
            this->Array[index]->Resize(12);
        }

        this->Array[index]->AddId(this->NumberOfFaces);
        if (sum < 0) // 这里sum可能超出int范围！！！！！！！！！
        {
            //Error("sum exceeds the maximum int range!")
        }
        this->Array[index]->AddId(sum); 
        this->Faces->AddCell(face, size);
        this->NumberOfFaces++;
    }

    igIndex GetNumberOfFaces() { return this->NumberOfFaces; }
    iGameCellArray<FaceType>* GetOutput() { return this->Faces; }

protected:
    iGameFaceTable() {
        this->Array = nullptr;
        this->Size = 0;
        this->NumberOfFaces = 0;
        this->Faces = iGameCellArray<FaceType>::New();
    }

    void InsertionSort(igIndex* begin, igIndex size) 
    {
        for (igIndex i = 1; i < size; ++i) {
            igIndex key = *(begin + i);
            igIndex j = i - 1;

            while (j >= 0 && *(begin + j) > key) {
                *(begin + j + 1) = *(begin + j);
                j--;
            }
            *(begin + j + 1) = key;
        }
    }

    void Resize(igIndex newSize)
    {
        igIndex i;
        iGameIdArray** newArray;

        newArray = new iGameIdArray * [newSize];
        memcpy(newArray, this->Array, this->Size * sizeof(*newArray));
        for (i = this->Size; i < newSize; i++)
        {
            newArray[i] = nullptr;
        }

        if (this->Array)
        {
            delete[] this->Array;
        }
        this->Size = newSize;
        this->Array = newArray;
    }

    iGameIdArray** Array;
    igIndex Size;

    iGameCellArray<FaceType>* Faces;
    igIndex NumberOfFaces;
};

IGAME_NAMESPACE_END
#endif