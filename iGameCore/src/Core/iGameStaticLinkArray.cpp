#include "iGameStaticLinkArray.h"
IGAME_NAMESPACE_BEGIN

iGameStaticLinkArray::~iGameStaticLinkArray()
{
	this->Reset();
}

void iGameStaticLinkArray::BuildLink()
{
	this->Initialize();

	igIndex i, j;
	igIndex* cell;
	igIndex ncell;

	for (i = 0; i < NumberOfCells; i++)
	{
		igIndex begin = GetBeginOffset(i);
		igIndex end = GetEndOffset(i);
		ncell = end - begin;
		cell = this->CellArray + begin;
		for (j = 0; j < ncell; j++)
		{
			uint8_t& size = this->Array[cell[j]].size;
			this->Array[cell[j]].cells[size] = i;
			size++;
		}
	}

	//for (i = 0; i < NumberOfPoints; i++)
	//{
	//	std::cout << (int)this->Array[i].size << " ";
	//	for (j = 0; j < this->Array[i].size; j++) 
	//	{
	//		std::cout << this->Array[i].cells[j] << " ";
	//	}
	//	std::cout << "\n";
	//}
}

void iGameStaticLinkArray::Initialize()
{
	this->Reset();
	this->Resize(this->NumberOfLinks);
	uint8_t* ncells = new uint8_t[this->NumberOfLinks]{ 0 };

	igIndex i, j;
	igIndex* cell;
	igIndex ncell;
	size_t total_ncells = 0;

	for (i = 0; i < NumberOfCells; i++)
	{
		igIndex begin = GetBeginOffset(i);
		igIndex end = GetEndOffset(i);
		ncell = end - begin;
		cell = this->CellArray + begin;
		for (j = 0; j < ncell; j++)
		{
			ncells[cell[j]]++;
		}
		total_ncells += ncell;
	}

	wm = new WorkingMemory(total_ncells);
	if (!wm)
	{
		return;
	}

	igIndex* ptr = wm->GetPointer();
	for (i = 0; i < NumberOfLinks; i++)
	{
		this->Array[i].cells = ptr;
		ptr += (igIndex)ncells[i]++;
	}

	assert(wm->GetPointer() + total_ncells == ptr);
}

void iGameStaticLinkArray::Squeeze()
{
}

void iGameStaticLinkArray::Reset()
{
	if (this->wm)
	{
		delete this->wm;
		this->wm = nullptr;
	}
	if (this->Array)
	{
		delete[] this->Array;
		this->Array = nullptr;
	}
	this->Size = 0;
}

iGameStaticLinkArray::iGameStaticLinkArray()
	: iGameAbstractLinkArray()
{
	this->wm = nullptr;
	this->Array = nullptr;
	this->Size = 0;
}

void iGameStaticLinkArray::Resize(igIndex newSize)
{
	igIndex i;
	Link* newArray;
	Link linkInit = { 0, nullptr };

	newArray = new Link[newSize];

	for (i = 0; i < newSize && i < this->Size; i++)
	{
		newArray[i] = this->Array[i];
	}

	for (i = newSize; i < this->Size; i++)
	{
		delete[] this->Array[i].cells;
	}

	for (i = this->Size; i < newSize; i++)
	{
		newArray[i] = linkInit;
	}

	this->Size = newSize;
	this->NumberOfLinks = newSize;
	if (this->Array)
	{
		delete[] this->Array;
	}

	this->Array = newArray;
}
IGAME_NAMESPACE_END