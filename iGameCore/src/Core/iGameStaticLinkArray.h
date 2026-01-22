/**
 * @class   iGameStaticLinkArray
 * @brief   存储邻接关系(静态)
 *
 * 根据一个CellArray来构建Link关系，需要所有的Cell已知，生成的Links不能动态添加或删除
 */
#ifndef iGameStaticLinkArray_h
#define iGameStaticLinkArray_h

#include "iGameAbstractLinkArray.h"

IGAME_NAMESPACE_BEGIN
class iGameStaticLinkArray : public iGameAbstractLinkArray {
	iGameDefineNewObjectMacro(iGameStaticLinkArray, iGameAbstractLinkArray);
public:
	static iGameStaticLinkArray* New() { return new iGameStaticLinkArray; }
	~iGameStaticLinkArray();

	struct Link
	{
		uint8_t size;
		igIndex* cells;
	};

	// 下面这两个函数用于构造面的邻接面
	void SetWorkingMemory(size_t total_ncells, uint8_t* ncells)
	{
		this->Resize(this->NumberOfLinks);
		if (wm)
		{
			delete this->wm;
		}
		wm = new WorkingMemory(total_ncells);
		if (!wm)
		{
			return;
		}

		igIndex* ptr = wm->GetPointer();
		for (igIndex i = 0; i < NumberOfLinks; i++)
		{
			this->Array[i].cells = ptr;
			this->Array[i].size = (igIndex)ncells[i];
			ptr += (igIndex)ncells[i];
		}
		assert(wm->GetPointer() + total_ncells == ptr);
	}
	void SetCellLink(igIndex idx, igIndex ns, igIndex cellId)
	{
		this->Array[idx].cells[ns] = cellId;
	}

	// 开始构建
	void BuildLink() override;
	// 初始化
	void Initialize() override;

	void Squeeze() override;

	void Reset() override;

	void AddEmptyLink() override {

	}

	const igIndex* GetLinkCells(igIndex idx, igIndex& n) const override {
		n = this->Array[idx].size;
		return this->Array[idx].cells;
	}

protected:
	iGameStaticLinkArray();

	class WorkingMemory {
	public:
		explicit WorkingMemory(size_t input_size) {
			mem_ = std::allocator<igIndex>().allocate(input_size);
			this->size_ = input_size;
		}
		~WorkingMemory() {
			std::allocator<igIndex>().deallocate(mem_, size_);
		}

		igIndex* GetPointer() { return this->mem_; }
		size_t GetSize() { return this->size_; }
	private:
		igIndex* mem_;
		size_t size_;
	};

	void Resize(igIndex newSize);

	WorkingMemory* wm;
	Link* Array;
	igIndex Size;
};
IGAME_NAMESPACE_END
#endif