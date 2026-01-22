#ifndef iGameLinkTable_h
#define iGameLinkTable_h

#include "iGameObject.h"
IGAME_NAMESPACE_BEGIN
static constexpr int MAX_LINK_SIZE = 1024;

class Links {
public:
	int& operator [] (int i) {
		return this->Array[i];
	}

	int Get(int i) const {
		return this->Array[i];
	}

	void Insert(int id) {
		this->Array[this->Size++] = id;
	}

	void Print() {
		std::cout << "Size: " << Size << "[";
		for (int i = 0; i < Size; i++) {
			std::cout << Array[i];
			if(i < Size - 1) std::cout << ' ';
		}
		std::cout << "]\n";
	}

	int Size{ 0 };
	int Array[MAX_LINK_SIZE];
};

// 2.8G/3.2G/3.6G/4.5G
class iGameLinkTable : public iGameObject {
	iGameDefineNewObjectMacro(iGameLinkTable, iGameObject)
public:
	static iGameLinkTable* New() { return new iGameLinkTable; }
	void Initialize(int* linkAdjNumArray, int numberOfLinks)
	{
		int index = 0;
		this->HeadArray.resize(numberOfLinks);
		for (int i = 0; i < numberOfLinks; i++)
		{
			this->HeadArray[i].begin = index;
			this->HeadArray[i].length = linkAdjNumArray[i];
			index += linkAdjNumArray[i];
		}
		this->NumberOfLinks = numberOfLinks;
		this->Values.resize(index);
		this->TempCurSize.resize(numberOfLinks, 0);
	}
	void Initialize(uint8_t* linkAdjNumArray, int numberOfLinks)
	{
		int index = 0;
		this->HeadArray.resize(numberOfLinks);
		for (int i = 0; i < numberOfLinks; i++)
		{
			this->HeadArray[i].begin = index;
			this->HeadArray[i].length = linkAdjNumArray[i];
			index += linkAdjNumArray[i];
		}
		this->NumberOfLinks = numberOfLinks;
		this->Values.resize(index);
		this->TempCurSize.resize(numberOfLinks, 0);
	}

	void Initialize(std::vector<int>& linkAdjNumArray) {
		this->Initialize(linkAdjNumArray.data(), linkAdjNumArray.size());
	}
	void Initialize(std::vector<uint8_t>& linkAdjNumArray) {
		this->Initialize(linkAdjNumArray.data(), linkAdjNumArray.size());
	}

	void NewLinks() {
		if (!this->Status)
		{
			return;
		}
		this->StatusHeadArray.emplace_back();
		this->NumberOfLinks++;
	}

	void InsertLink(int link_id, int cell_id)
	{
		if (link_id >= this->NumberOfLinks)
		{
			return;
		}
		if (!this->IsBuild)
		{
			int idx = this->HeadArray[link_id].begin + this->TempCurSize[link_id];
			this->Values[idx] = cell_id;
			this->TempCurSize[link_id]++;
		}
		else if (this->Status)
		{
			auto& head = this->StatusHeadArray[link_id];
			this->StatusNexts.push_back(head.begin);
			head.begin = this->StatusValues.size();
			this->StatusValues.push_back(cell_id);
			head.size++;
		}
	}

	void Build()
	{
		if (this->IsBuild) {
			return;
		}

		this->TempCurSize.~vector();
		this->IsBuild = true;
	}

	void RequestStatus() {
		if (this->Status) {
			return;
		}
		this->Status = true;
		this->StatusHeadArray.resize(this->NumberOfLinks);
		for (int i = 0; i < this->NumberOfLinks; i++) {
			this->StatusHeadArray[i].size = this->HeadArray[i].length;
		}
	}

	Links GetLinks(int link_id) {
		Links l;
		if (link_id < this->HeadArray.size()) {
			for (int i = 0; i < this->HeadArray[link_id].length; i++) {
				int idx = this->HeadArray[link_id].begin + i;
				l.Insert(this->Values[idx]);
			}
		}
		if (this->Status && link_id < this->StatusHeadArray.size()) {
			int next = this->StatusHeadArray[link_id].begin;
			while (next != -1) {
				l.Insert(this->StatusValues[next]);
				next = this->StatusNexts[next];
			}
		}
		return l;
	}
private:

	struct HeadNode {
		int begin{ -1 };
		uint8_t length{ 0 };
	};

	struct StatusHeadNode {
		int begin{ -1 };
		uint8_t size{ 0 };
	};

	std::vector<int> Values;
	std::vector<HeadNode> HeadArray;

	std::vector<StatusHeadNode> StatusHeadArray;
	std::vector<int> StatusValues;
	std::vector<int> StatusNexts;

	int NumberOfLinks{ 0 };

	std::vector<int> TempCurSize;

	bool Status{ false };
	bool IsBuild{ false };
};

IGAME_NAMESPACE_END
#endif