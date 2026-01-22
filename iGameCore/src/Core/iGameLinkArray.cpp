#include "iGameLinkArray.h"
IGAME_NAMESPACE_BEGIN

iGameLinkArray::~iGameLinkArray()
{
	this->Reset();
}

void iGameLinkArray::BuildLink()
{
	this->Initialize();

	igIndex i, j;
	igIndex* cell;
	igIndex ncell;

	for (i = 0; i < this->NumberOfCells; i++)
	{
		igIndex begin = GetBeginOffset(i);
		igIndex end = GetEndOffset(i);
		ncell = end - begin;
		cell = this->CellArray + begin;
		for (j = 0; j < ncell; j++)
		{
			this->Array[cell[j]].AddId(i);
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

void iGameLinkArray::Initialize()
{
	this->Reset();
	this->Resize(this->NumberOfLinks);
	uint8_t* ncells = new uint8_t[this->NumberOfLinks]();

	igIndex i, j;
	igIndex* cell;
	igIndex ncell;
	size_t total_ncells = 0;

	for (i = 0; i < this->NumberOfCells; i++)
	{
		igIndex begin = GetBeginOffset(i);
		igIndex end = GetEndOffset(i);
		ncell = end - begin;
		cell = this->CellArray + begin;
		for (j = 0; j < ncell; j++)
		{
			ncells[cell[j]]++;
		}
	}

	for (i = 0; i < this->NumberOfLinks; i++)
	{
		if (ncells[i])
		{
			this->Array[i].Resize(ncells[i]);
		}
	}
}

void iGameLinkArray::Squeeze()
{
	this->Resize(this->NumberOfLinks);
}

void iGameLinkArray::Reset()
{
	if (this->Array)
	{
		delete[] this->Array;
		this->Array = nullptr;
		this->Size = 0;
	}
}

iGameLinkArray::iGameLinkArray()
	: iGameAbstractLinkArray()
{
	this->Array = nullptr;
	this->Size = 0;
}

void iGameLinkArray::Resize(igIndex newSize)
{
	igIndex i;
	Link* newArray;

	newArray = new Link[newSize];
	for (i = 0; i < this->Size && i < newSize; i++)
	{
		newArray[i] = this->Array[i];
	}

	if (this->Array)
	{
		delete[] this->Array;
	}
	this->Size = newSize;
	this->Array = newArray;
}
IGAME_NAMESPACE_END