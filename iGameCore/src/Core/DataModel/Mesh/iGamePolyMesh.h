#ifndef iGamePolyMesh_h
#define iGamePolyMesh_h

#include "iGameGenericSurfaceMesh.h"
#include<queue>

IGAME_NAMESPACE_BEGIN
class iGamePolyMesh : public iGameGenericSurfaceMesh<iGamePolygon> {
	typedef iGameGenericSurfaceMesh<iGamePolygon> SuperType;
	iGameDefineNewObjectMacro(iGamePolyMesh, SuperType);
	GET_FACE_TYPE(Polygon);

public:
	static iGamePolyMesh* New() { return new iGamePolyMesh; }
	~iGamePolyMesh() {
		delete this->Tris;
	}

	void Mapping() override;

	std::vector<bool> FvidIsReverse;

	//标记面片的顶点顺序是否反向
	void TagOrientAllFace()
	{
		FvidIsReverse.resize(0);
		FvidIsReverse.resize(GetNumberOfFaces(), false);
		std::queue<igIndex> qu;
		std::unordered_set<igIndex> visited;
		for (igIndex i = 0; i < GetNumberOfFaces(); i++)
		{
			if (IsValidFace(i))
			{
				std::vector<igIndex> vhs(GetFace(i).GetVertNum());
				GetFaceVertIds(i, vhs.data());
				iGame::Vector3d n1 = GetVertexNormal(vhs[0]);
				iGame::Vector3d n2 = (GetPoint(vhs[1]) - GetPoint(vhs[0])).Cross(GetPoint(vhs.back()) - GetPoint(vhs[0]));
				if (n1.Dot(n2) < 0)
					FvidIsReverse[i] = true;
				qu.push(i);
				break;
			}
		}
		if (qu.empty())
			return;
		while (!qu.empty())
		{
			igIndex fid = qu.front();
			qu.pop();
			std::vector<igIndex> vhs1(GetFace(fid).GetVertNum());
			std::vector<igIndex> ehs(vhs1.size());
			GetFaceVertIds(fid, vhs1.data());
			GetFaceEdgeIds(fid, ehs.data());
			if (FvidIsReverse[fid])
				std::reverse(vhs1.begin(), vhs1.end());
			for (auto& eh : ehs)
			{
				auto nfhs = GetEdgeNeighborFaces(eh);
				if (nfhs.Size != 2)
					continue;
				igIndex other_fid = nfhs[0] == fid ? nfhs[1] : nfhs[0];
				if (visited.count(other_fid))
					continue;
				visited.insert(other_fid);
				qu.push(other_fid);
				//判断是否相反
				std::vector<igIndex> vhs2(GetFace(other_fid).GetVertNum());
				GetFaceVertIds(other_fid, vhs2.data());
				if (FvidIsReverse[other_fid])
					std::reverse(vhs2.begin(), vhs2.end());
				bool compatiable = true;
				for (int i = 0; i < vhs1.size() && compatiable; i++)
				{
					igIndex v0 = vhs1[i], v1 = vhs1[(i + 1) % vhs1.size()];
					for (int j = 0; j < vhs2.size(); j++)
					{
						igIndex v2 = vhs2[j], v3 = vhs2[(j + 1) % vhs2.size()];
						if (v0 == v2 && v1 == v3)
						{
							FvidIsReverse[other_fid] = true;
							compatiable = false;
							break;
						}
					}
				}
			}
		}
	}

protected:
	iGamePolyMesh() {
		Tris = iGameIntArray::New();
		Tris->SetNumberOfComponents(3);
	}

	iGameIntArray* Tris;
};

inline void iGamePolyMesh::Mapping()
{
	this->Tris->Resize(0);
	for (int i = 0; i < this->GetNumberOfFaces(); i++) {
		auto f = this->GetFace(i);
		int fsize = f.GetVertNum();

		for (int j = 2; j < fsize; j++) {
			Tris->AddTuple3(f.v(0), f.v(j - 1), f.v(j));
		}
	}
	this->RenderData->SetTriData(this->Tris->GetRawPointer(), this->Tris->GetNumberOfTuples());
}

IGAME_NAMESPACE_END
#endif