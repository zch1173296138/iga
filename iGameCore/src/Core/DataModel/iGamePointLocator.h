#ifndef iGamePointLocator_h
#define iGamePointLocator_h

#include "iGameAbstractPointLocator.h"

IGAME_NAMESPACE_BEGIN

class iGameNeighborPoints
{
public:
	static const int MAX_SIZE = 1000;
	iGameNeighborPoints()
	{
		this->Count = 0;
		this->P = this->InitialBuffer;
		this->MaxSize = MAX_SIZE;
	}
	~iGameNeighborPoints()
	{
		this->Count = 0;
		if (this->P != this->InitialBuffer)
		{
			delete[] this->P;
		}
	}
	int GetNumberOfNeighbors() { return this->Count; }
	void Reset() { this->Count = 0; }

	int* GetPoint(int i) { return (this->Count > i ? (this->P + 3 * i) : nullptr); }
	void GetPoint(int i, Vector3i& pi)
	{ 
		if (this->Count > i) {
			pi[0] = this->P[i * 3];
			pi[1] = this->P[i * 3 + 1];
			pi[2] = this->P[i * 3 + 2];
		}
	}

	int InsertNextPoint(Vector3i x)
	{
		int* tmp;

		// Reallocate if beyond the current max size.
		if (this->Count == this->MaxSize)
		{
			tmp = this->P;

			this->MaxSize += MAX_SIZE;
			this->P = new int[this->MaxSize * 3];

			for (int i = 0; i < 3 * this->Count; i++)
			{
				this->P[i] = tmp[i];
			}
			if (tmp != this->InitialBuffer)
			{
				delete[] tmp;
			}
		}

		this->P[3 * this->Count] = x[0];
		this->P[3 * this->Count + 1] = x[1];
		this->P[3 * this->Count + 2] = x[2];
		this->Count++;
		return this->Count - 1;
	}

protected:
	// Start with an array to avoid memory allocation overhead
	int InitialBuffer[MAX_SIZE * 3];
	int* P;
	int Count;
	int MaxSize;
};

class iGamePointLocator : public iGameAbstractPointLocator {
	iGameDefineNewObjectMacro(iGamePointLocator, iGameAbstractPointLocator)
public:
	static iGamePointLocator* New() { return new iGamePointLocator; };
	
	/**
	 * Given a position x, return the id of the point closest to it.
	 */
	igIndex FindClosestPoint(Vector3d x) override
	{
		this->BuildLocator();
		if (this->HashTable == nullptr)
		{
			return -1;
		}
		int i, j;
		double minDist2;
		double dist2 = std::numeric_limits<double>::max();
		Vector3d p;
		int level;
		igIndex ptId, closest, boxIndex, nids;
		iGameIdArray* ptIds;
		Vector3i ijk, nei;
		iGameNeighborPoints boxes;

		ijk = this->GetBoxIndices(x);

		for (closest = -1, minDist2 = std::numeric_limits<double>::max(), level = 0;
			(closest == -1) && (level < this->Divisions[0] || level < this->Divisions[1] || level < this->Divisions[2]);
			level++)
		{
			this->GetBoxNeighbors(&boxes, ijk, this->Divisions, level);

			for (i = 0; i < boxes.GetNumberOfNeighbors(); i++)
			{
				boxes.GetPoint(i, nei);
				boxIndex = nei[0] + nei[1] * this->XD + nei[2] * this->SliceSize;

				if ((ptIds = this->HashTable[boxIndex]) != nullptr)
				{
					nids = ptIds->GetNumberOfIds();
					for (j = 0; j < nids; j++)
					{
						ptId = ptIds->GetId(j);
						this->Points->GetPoint(ptId, p);
						if ((dist2 = x.Dot(p)) < minDist2)
						{
							closest = ptId;
							minDist2 = dist2;
						}
					}
				}
			}
		}

		// 由于在此box的最近距离点不一定是全局最近的，
		// 所以还需要查找minDist2距离内所有的box
		if (minDist2 > 0.0)
		{
			this->GetOverlappingBoxes(&boxes, x, ijk, sqrt(minDist2), 0);
			for (i = 0; i < boxes.GetNumberOfNeighbors(); i++)
			{
				boxes.GetPoint(i, nei);
				boxIndex = nei[0] + nei[1] * this->XD + nei[2] * this->SliceSize;

				if ((ptIds = this->HashTable[boxIndex]) != nullptr)
				{
					nids = ptIds->GetNumberOfIds();
					for (j = 0; j < nids; j++)
					{
						ptId = ptIds->GetId(j);
						this->Points->GetPoint(ptId, p);
						if ((dist2 = x.Dot(p)) < minDist2)
						{
							closest = ptId;
							minDist2 = dist2;
						}
					}
				}  
			}
		}

		return closest;
	}

	igIndex FindClosestPointWithinRadius(
		double radius, const Vector3d x, double& dist2) override
	{

	}

	/**
	 * Find all points within a specified radius R of position x.
	 */
	void FindPointsWithinRadius(
		double radius, const Vector3d x, iGameIdArray* result) override
	{
		this->BuildLocator();
		if (this->HashTable == nullptr)
		{
			return;
		}
		int i, j;
		double dist2;
		Vector3d p;
		igIndex ptId, nids, boxIndex;
		iGameIdArray* ptIds;
		Vector3i ijk, nei;
		iGameNeighborPoints boxes;
		double R2 = radius * radius;

		ijk = this->GetBoxIndices(x);

		// get all boxes within a distance
		this->GetOverlappingBoxes(&boxes, x, ijk, radius, 0);
		boxes.InsertNextPoint(ijk);

		result->Reset();

		for (i = 0; i < boxes.GetNumberOfNeighbors(); i++)
		{
			boxes.GetPoint(i, nei);
			boxIndex = nei[0] + nei[1] * this->XD + nei[2] * this->SliceSize;

			if ((ptIds = this->HashTable[boxIndex]) != nullptr)
			{
				nids = ptIds->GetNumberOfIds();
				for (j = 0; j < nids; j++)
				{
					ptId = ptIds->GetId(j);
					this->Points->GetPoint(ptId, p);
					dist2 = x.Dot(p);
					if (dist2 <= R2)
					{
						result->InsertNextId(ptId);
					}
				}
			}
		}
	}

	/**
	 * Find all points within a specified box.
	 */
	void FindPointsWithinBox(const Box3d bbox, iGameIdArray* result) override
	{
		this->BuildLocator();
		if (this->HashTable == nullptr)
		{
			return;
		}
		int i, j;
		Vector3d p;
		igIndex ptId, nids, boxIndex;
		iGameIdArray* ptIds;
		Vector3i ijk, nei;
		iGameNeighborPoints boxes;

		// get all boxes within bbox
		this->GetSquaredBoxes(&boxes, bbox, ijk);

		for (i = 0; i < boxes.GetNumberOfNeighbors(); i++)
		{
			boxes.GetPoint(i, nei);
			boxIndex = nei[0] + nei[1] * this->XD + nei[2] * this->SliceSize;

			if ((ptIds = this->HashTable[boxIndex]) != nullptr)
			{
				nids = ptIds->GetNumberOfIds();
				for (j = 0; j < nids; j++)
				{
					ptId = ptIds->GetId(j);
					this->Points->GetPoint(ptId, p);
					if(bbox.IsIn(p))
					{
						result->InsertNextId(ptId);
					}
				}
			}
		}
	}

	void BuildLocator() override
	{
		if (this->HashTable)
		{
			return;
		}
		this->BuildLocatorInternal();
	}

	void FreeSearchStructure() override
	{
		iGameIdArray* ptIds;
		igIndex i;

		if (this->HashTable)
		{
			for (i = 0; i < this->NumberOfBoxes; i++)
			{
				if ((ptIds = this->HashTable[i]))
				{
					delete ptIds;
				}
			}
			delete[] this->HashTable;
			this->HashTable = nullptr;
		}
	}

protected:
	iGamePointLocator() {}
	~iGamePointLocator() {}

	void BuildLocatorInternal() override 
	{
		Vector3i ndivs;
		igIndex idx;
		iGameIdArray* box;
		igIndex numPts;
		Vector3d x;

		if (!this->Points || (numPts = this->DataSet->GetNumberOfPoints()) < 1)
		{
			return;
		}

		this->FreeSearchStructure();

		this->ComputeBounds();
		igIndex numBoxes = igIndex((double)numPts / this->NumberOfPointsPerBox);

		// inflate: make sure non-zero volume
		Vector3d dim = this->Bounds.Dim();
		double max = dim.MaxCoeff();
		if (max <= 0) {
			this->Bounds.min -= 0.5;
			this->Bounds.max += 0.5;
		}
		else {
			double delta = 0.005 * max;
			this->Bounds.min -= delta;
			this->Bounds.max += delta;
		}

		this->Divisions[0] = (this->Divisions[0] < 1 ? 1 : this->Divisions[0]);
		this->Divisions[1] = (this->Divisions[1] < 1 ? 1 : this->Divisions[1]);
		this->Divisions[2] = (this->Divisions[2] < 1 ? 1 : this->Divisions[2]);
		ndivs = this->Divisions;

		this->NumberOfBoxes = numBoxes = static_cast<igIndex>(ndivs[0] * ndivs[1] * ndivs[2]);

		for (int i = 0; i < 3; ++i)
		{
			this->Length[i] = (this->Bounds.max[i] - this->Bounds.min[i]) / static_cast<double>(ndivs[i]);
		}

		this->HashTable = new iGameIdArray * [numBoxes];
		memset(this->HashTable, 0, numBoxes * sizeof(*this->HashTable));

		for (igIndex i = 0; i < numPts; ++i)
		{
			this->Points->GetPoint(i, x);
			idx = this->GetBoxIndex(x);
			box = this->HashTable[idx];
			if (!box)
			{
				box = iGameIdArray::New();
				box->Allocate(this->NumberOfPointsPerBox);
				this->HashTable[idx] = box;
			}
			box->InsertNextId(i);
		}
	};

	void ComputeBounds()
	{
		this->Bounds.Reset();
		for (igIndex i = 0; i < this->Points->GetNumberOfPoints(); i++) 
		{
			const Point& p = this->Points->GetPoint(i);
			this->Bounds.Add(p);
		}
	}

	void ComputePerformanceFactors()
	{
		this->HX = this->Length[0];
		this->HY = this->Length[1];
		this->HZ = this->Length[2];
		this->FX = 1.0 / this->Length[0];
		this->FY = 1.0 / this->Length[1];
		this->FZ = 1.0 / this->Length[2];
		this->BX = this->Bounds.min[0];
		this->BY = this->Bounds.min[2];
		this->BZ = this->Bounds.min[4];
		this->XD = this->Divisions[0];
		this->YD = this->Divisions[1];
		this->ZD = this->Divisions[2];
		this->SliceSize = this->Divisions[0] * this->Divisions[1];
	}

	void GetBoxNeighbors(iGameNeighborPoints* boxes, 
		const Vector3i ijk, const Vector3i ndivs, int level)
	{
		int i, j, k, min, max;
		Vector3i minLevel, maxLevel, nei;

		boxes->Reset();

		// If at this box
		if (level == 0)
		{
			boxes->InsertNextPoint(ijk);
			return;
		}

		// 找level邻域内所有的box
		for (i = 0; i < 3; i++)
		{
			min = ijk[i] - level;
			max = ijk[i] + level;
			minLevel[i] = (min > 0 ? min : 0);
			maxLevel[i] = (max < (ndivs[i] - 1) ? max : (ndivs[i] - 1));
		}

		// 仅找level层的box
		for (i = minLevel[0]; i <= maxLevel[0]; i++)
		{
			for (j = minLevel[1]; j <= maxLevel[1]; j++)
			{
				for (k = minLevel[2]; k <= maxLevel[2]; k++)
				{
					if (i == (ijk[0] + level) || i == (ijk[0] - level) || j == (ijk[1] + level) ||
						j == (ijk[1] - level) || k == (ijk[2] + level) || k == (ijk[2] - level))
					{
						nei[0] = i;
						nei[1] = j;
						nei[2] = k;
						boxes->InsertNextPoint(nei);
					}
				}
			}
		}
	}

	void GetOverlappingBoxes(iGameNeighborPoints* boxes,
		const Vector3d x, const Vector3i ijk, double dist, int level)
	{
		int i, j, k;
		Vector3i nei, minLevel, maxLevel;
		Vector3d xMin, xMax;

		boxes->Reset();

		xMin -= dist;
		xMax += dist;

		minLevel = this->GetBoxIndices(xMin);
		maxLevel = this->GetBoxIndices(xMax);

		for (i = minLevel[0]; i <= maxLevel[0]; i++)
		{
			for (j = minLevel[1]; j <= maxLevel[1]; j++)
			{
				for (k = minLevel[2]; k <= maxLevel[2]; k++)
				{
					if (i < (ijk[0] - level) || i >(ijk[0] + level) || j < (ijk[1] - level) ||
						j >(ijk[1] + level) || k < (ijk[2] - level) || k >(ijk[2] + level))
					{
						nei[0] = i;
						nei[1] = j;
						nei[2] = k;
						boxes->InsertNextPoint(nei);
					}
				}
			}
		}
	}

	void GetSquaredBoxes(iGameNeighborPoints* boxes, const Box3d b, const Vector3i ijk)
	{
		int i, j, k;
		Vector3i nei, minLevel, maxLevel;
		Vector3d xMin, xMax;

		boxes->Reset();

		xMin -= b.min;
		xMax += b.max;

		minLevel = this->GetBoxIndices(xMin);
		maxLevel = this->GetBoxIndices(xMax);

		for (i = minLevel[0]; i <= maxLevel[0]; i++)
		{
			for (j = minLevel[1]; j <= maxLevel[1]; j++)
			{
				for (k = minLevel[2]; k <= maxLevel[2]; k++)
				{
					nei[0] = i;
					nei[1] = j;
					nei[2] = k;
					boxes->InsertNextPoint(nei);
				}
			}
		}
	}

	Vector3i GetBoxIndices(const Vector3d& x) const
	{
		assert(this->Bounds.IsIn(x));
		Vector3i pi;

		// Compute point index. Make sure it lies within range of locator.
		pi[0] = static_cast<int>(((x[0] - this->BX) * this->FX));
		pi[1] = static_cast<int>(((x[1] - this->BY) * this->FY));
		pi[2] = static_cast<int>(((x[2] - this->BZ) * this->FZ));

		pi[0] = pi[0] < 0 ? 0 : (pi[0] >= this->XD ? this->XD - 1 : pi[0]);
		pi[1] = pi[1] < 0 ? 0 : (pi[1] >= this->YD ? this->YD - 1 : pi[1]);
		pi[2] = pi[2] < 0 ? 0 : (pi[2] >= this->ZD ? this->ZD - 1 : pi[2]);

		return pi;
	}

	igIndex GetBoxIndex(const Vector3d& x) const
	{
		Vector3i ijk = this->GetBoxIndices(x);
		return ijk[0] + ijk[1] * this->XD + ijk[2] * this->SliceSize;
	}

	iGamePoints* Points;
	Vector3i Divisions;       // Number of sub-divisions in x-y-z directions
	int NumberOfPointsPerBox; // Used with previous boolean to control subdivide
	iGameIdArray** HashTable; // lists of point ids in boxes
	Vector3d Length;          // length of each box in x-y-z directions

	double HX, HY, HZ;
	double FX, FY, FZ, BX, BY, BZ;
	igIndex XD, YD, ZD, SliceSize;
};

IGAME_NAMESPACE_END
#endif