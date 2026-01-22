#ifndef iGamePoints_h
#define iGamePoints_h

#include "iGameObject.h"
#include "iGameVectorD.h"
#include "iGameDataBuffer.h"
#include <unordered_map>

IGAME_NAMESPACE_BEGIN

typedef Vector3d Point;
class iGamePoints : public iGameObject {
	iGameDefineNewObjectMacro(iGamePoints, iGameObject);
public:
	static iGamePoints* New() { return new iGamePoints; }
	~iGamePoints() {
		if (this->Buffer->Size)
		{
			igDebug("Delete Points [size: " << FormatByte(this->Buffer->GetBytes()) << "]");
		}
		delete this->Buffer;
		this->Buffer = nullptr;
	}

	void Resize(size_t numPoints)
	{
		size_t newSize = numPoints * 3;
		this->Buffer->Resize(newSize);
		if (this->NumberOfPoints > numPoints) {
			this->NumberOfPoints = numPoints;
		}
	}
	void Reserve(size_t numPoints)
	{
		size_t newSize = numPoints * 3;
		this->Buffer->Resize(newSize);
		this->NumberOfPoints = 0;
	}
	void SetNumberOfPoints(size_t numPoints)
	{
		this->Resize(numPoints);
		this->NumberOfPoints = numPoints;
	}

	size_t GetNumberOfPoints() { return this->NumberOfPoints; }

	void AddPoint(const Point& p) {
		if ((this->NumberOfPoints + 1) * 3 > this->Buffer->Size) {
			size_t newSize = std::max(this->NumberOfPoints + 1, (this->NumberOfPoints + 1) * 2);
			this->Resize(newSize);
		}
		double* Data = this->Buffer->Pointer + this->NumberOfPoints * 3;
		for (int i = 0; i < 3; i++) {
			Data[i] = p[i];
		}
		this->NumberOfPoints++;
	}

	void AddPoint(double p[3]) {
		if ((this->NumberOfPoints + 1) * 3 > this->Buffer->Size) {
			size_t newSize = std::max(this->NumberOfPoints + 1, (this->NumberOfPoints + 1) * 2);
			this->Resize(newSize);
		}
		double* Data = this->Buffer->Pointer + this->NumberOfPoints * 3;
		for (int i = 0; i < 3; i++) {
			Data[i] = p[i];
		}
		this->NumberOfPoints++;
	}

	void AddPoint(double x, double y, double z) {
		if ((this->NumberOfPoints + 1) * 3 > this->Buffer->Size) {
			size_t newSize = std::max(this->NumberOfPoints + 1, (this->NumberOfPoints + 1) * 2);
			this->Resize(newSize);
		}
		double* Data = this->Buffer->Pointer + this->NumberOfPoints * 3;
		Data[0] = x;
		Data[1] = y;
		Data[2] = z;
		this->NumberOfPoints++;
	}

	void GetPoint(igIndex pointIdx, Vector3d& p) {
		double* ptr = this->Buffer->Pointer + pointIdx * 3;
		for (int i = 0; i < 3; i++) {
			p[i] = ptr[i];
		}
	}

	Point& GetPoint(igIndex pointIdx) {
		double* ptr = this->Buffer->Pointer + pointIdx * 3;
		Point* p = reinterpret_cast<Point*>(ptr);
		return *p;
	}

	const Point& GetPoint(igIndex pointIdx) const {
		double* ptr = this->Buffer->Pointer + pointIdx * 3;
		const Point* p = reinterpret_cast<const Point*>(ptr);
		return *p;
	}

	void SetPoint(igIndex pointIdx, double p[3]) {
		double* Data = this->Buffer->Pointer + pointIdx * 3;
		for (int i = 0; i < 3; i++)
		{
			Data[i] = p[i];
		}
	}

	void SetPoint(igIndex pointIdx, const Point& p) {
		double* Data = this->Buffer->Pointer + pointIdx * 3;
		for (int i = 0; i < 3; i++)
		{
			Data[i] = p[i];
		}
	}

	double* GetRawPointer() {
		return this->Buffer->Pointer;
	}
	void SetPoints(double* ps, int pNum) {
		Buffer->Copy(ps, pNum * 3);
		this->NumberOfPoints = pNum;
	}
protected:
	iGamePoints() {
		this->Buffer = new DataBuffer<double>;
		this->NumberOfPoints = 0;
	}

	//class Storage {
	//public:
	//	union ArraySwitch {
	//		ArraySwitch() = default;
	//		~ArraySwitch() = default;
	//		double* Float;
	//		double* Double;
	//	};
	//	Storage() {
	//		this->Buffer->Pointers = new ArraySwitch;
	//		this->Buffer->Pointers->Float = nullptr;
	//		this->StorageIsFloat = true;
	//	}
	//	~Storage() {
	//		if (this->StorageIsFloat && this->Buffer->Pointers->Float)
	//		{
	//			delete[] this->Buffer->Pointers->Float;
	//		}
	//		else if(this->Buffer->Pointers->Double)
	//		{
	//			delete[] this->Buffer->Pointers->Double;
	//		}
	//		delete this->Buffer->Pointers;
	//	}
	//	bool IsFloat() {
	//		return this->StorageIsFloat;
	//	}
	//private:
	//	ArraySwitch* Arrays;
	//	size_t Size;
	//	bool StorageIsFloat;
	//};
	//Storage Storage;

	DataBuffer<double>* Buffer;
	size_t NumberOfPoints;
};

IGAME_NAMESPACE_END

/*======================特化V3f的哈希映射============================*/
//冲突时会调用相等函数
namespace std
{
	template<> struct std::hash<iGame::Point>
	{
		size_t operator()(const iGame::Point& v)const
		{
			size_t seed = 0;
			// 使用std::hash组合x、y、z的哈希值  0x9e3779b9是Robert Jenkins的哈希算法得出的一个常数
			seed ^= std::hash<double>()(v[0]) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
			seed ^= std::hash<double>()(v[1]) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
			seed ^= std::hash<double>()(v[2]) + 0x9e3779b9 + (seed << 6) + (seed >> 2);

			return seed;
		}
	};
}

#endif