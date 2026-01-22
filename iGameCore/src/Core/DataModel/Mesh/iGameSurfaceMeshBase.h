#ifndef iGameSurfaceMeshBase_h
#define iGameSurfaceMeshBase_h

#include "iGameMesh.h"
#include "iGameEdgeTable.h"
#include "iGameStaticLinkArray.h"
#include "iGameLinkArray.h"
#include "iGameIdsArray.h"
#include "iGameLinkTable.h"

#include <unordered_set>


IGAME_NAMESPACE_BEGIN
class iGameSurfaceMeshBase : public iGameMesh {
	iGameDefineNewObjectMacro(iGameSurfaceMeshBase, iGameMesh);
public:
	~iGameSurfaceMeshBase();

	enum Neighbor {
		VERT2EDGE = 0,
		VERT2FACE,
		EDGE2FACE,
		FACE2FACE,
		NUM_NEIGHBOR
	};

	virtual int GetEdgeVertIds(igIndex edgeId, igIndex* ids) = 0;
	virtual int GetFaceVertIds(igIndex faceId, igIndex* ids) = 0;
	virtual int GetFaceEdgeIds(igIndex faceId, igIndex* ids) = 0;
	virtual size_t GetNumberOfEdges() const = 0;
	virtual size_t GetNumberOfFaces() const = 0;


	/*======================构建邻接关系===========================*/
	// 构建所有且唯一的边
	virtual void BuildEdges() = 0;
	// 构建顶点的邻接边
	virtual void BuildVertToEdgeLink() = 0;
	// 构建顶点的邻接面
	virtual void BuildVertToFaceLink() = 0;
	// 构建边的邻接面
	virtual void BuildEdgeToFaceLink() = 0;
	// 构建面的邻接面(公共边)
	virtual void BuildFaceToFaceLink() = 0;


	/*======================获取邻接关系===========================*/
	// 获取顶点的邻接顶点(Shared Vertex)
	Links GetVertNeighborVerts(igIndex vertId);
	// 获取顶点的邻接边(Shared Vertex)
	Links GetVertNeighborEdges(igIndex vertId);
	// 获取顶点的邻接面(Shared Vertex)
	Links GetVertNeighborFaces(igIndex vertId);
	// 获取边的邻接面(Shared Edge)
	Links GetEdgeNeighborFaces(igIndex edgeId);
	// 获取面的邻接面(Shared Edge)
	Links GetFaceNeighborFaces(igIndex faceId);
	// 获取边的 1-邻域面(Shared Vertex)
	Links GetEdgeRingFaces(igIndex edgeId);
	// 获取面的 1-邻域面(Shared Vertex)
	Links GetFaceRingFaces(igIndex faceId) {
		// TODO

		Links link;

		return link;
	}

	// 根据顶点的一条边得到对边的点： ·—·
	igIndex GetVertFromEdge(igIndex vertId, igIndex edgeId);

	/*======================元素是否在边界===========================*/
	bool IsOnBoundaryVert(igIndex vertId);
	bool IsOnBoundaryEdge(igIndex edgeId);
	bool IsOnBoundaryFace(igIndex faceId);

	/*======================元素是否有效===========================*/
	bool IsValidVert(igIndex vertId);
	bool IsValidEdge(igIndex edgeId);
	bool IsValidFace(igIndex faceId);

	/*======================获取元素序号===========================*/
	igIndex GetEdgeId(igIndex vertId1, igIndex vertId2);
	igIndex GetFaceId(igIndex* face, int size);

	/*=========================删除元素=============================*/
	// 调用后才能进行删除操作
	void RequestCellStatus();
	void DeleteFace(igIndex faceId, bool delete_isolated_vertices = true);
	void DeleteEdge(igIndex edgeId, bool delete_isolated_vertices = true);
	void DeleteVertex(igIndex vertId, bool delete_isolated_vertices = true);

	enum BuildStatus {
		B_EDGE = 0,
		B_VERT2EDGE,
		B_VERT2FACE,
		B_EDGE2FACE,
		B_FACE2FACE,
		NUM_BUILD_STATUS
	};

	bool EdgeNotBuild() const { return !this->BuildStatus[B_EDGE]; }
	bool Vert2EdgeNotBuild() const { return !this->BuildStatus[B_VERT2EDGE]; }
	bool Vert2FaceNotBuild() const { return !this->BuildStatus[B_VERT2FACE]; }
	bool Edge2FaceNotBuild() const { return !this->BuildStatus[B_EDGE2FACE]; }
	bool Face2FaceNotBuild() const { return !this->BuildStatus[B_FACE2FACE]; }

	int GetDegree(igIndex vertId) const { return this->VertexDegree[vertId]; }
	int GetEdgeDegree(igIndex edgeId) const { return this->EdgeDegree[edgeId]; }

	std::unordered_set<igIndex> meshBeids;//标记为约束边
	std::unordered_set<igIndex> meshBvids;//标记为约束点
	void InitMeshBoundarySet()//初始化约束set
	{
		if (meshBeids.empty())
		{
			for (igIndex i = 0; i < this->GetNumberOfEdges(); i++)
				if (this->IsValidEdge(i) && this->IsOnBoundaryEdge(i))
					meshBeids.insert(i);
		}
		if (meshBvids.empty())
		{
			for (igIndex i = 0; i < this->GetNumberOfPoints(); i++)
				if (this->IsValidVert(i) && this->IsOnBoundaryVert(i))
					meshBvids.insert(i);
		}
	}

	//初始化分区
	void InitFaceDomain()
	{
		std::unordered_map<size_t, size_t> fD = DataSet->GetFaceDomains();
		for (auto& p : fD)
			facesDomainId[p.first] = p.second;
		domainSize = DataSet->GetDomainSize();
	}

	//设置点法向
	void SetVertexNormal(igIndex vertId, iGame::Vector3d v)
	{
		VNs[vertId] = v;
	}

	//获取点法向
	Vector3d GetVertexNormal(igIndex vertId)
	{
		iGame::Vector3d N(0, 0, 0);
		if (VNs.count(vertId))
			N = VNs[vertId];
		if (N.Norm() > 0.5)
			return N;
		//计算顶点法向
		Links nfids = this->GetVertNeighborFaces(vertId);
		for (igIndex fid = 0; fid < nfids.Size; fid++)
		{
			std::vector<igIndex> vids(16, -1);
			this->GetFaceVertIds(fid, vids.data());
			for (int i = 0; i < 16; i++)
				if (vids[i] == -1)
				{
					vids.resize(i);
					break;
				}
			std::vector<iGame::Point> vs(vids.size());
			int _id = 0;
			for (int i = 0; i < vids.size(); i++)
			{
				vs[i] = this->GetPoint(vids[i]);
				if (vids[i] == vertId)
					_id = i;
			}
			int _id1 = (_id + 1) % vs.size(), _id2 = (_id + vs.size() - 1) % vs.size();
			iGame::Vector3d vc = (vs[_id1] - vs[_id]).Cross(vs[_id2] - vs[_id]);
			iGame::Vector3d v = vc.Normalized();
			if (N.Norm() > 0 && N.Dot(v) < 0)
				v *= -1;
			N += v * vc.Norm() / 2;
		}
		if (N.Norm() < 1e-14)
			return { 0,0,0 };
		N.Normalize();
		VNs[vertId] = N;
		return N;
	}

	//获取分区数量
	int DomainSize() { return domainSize; };

	//获取面片所属分区id
	int faceD(igIndex fid) {
		if (facesDomainId.count(fid) == 0)
			return 0;
		return facesDomainId[fid];
	};

	//设置所属分区
	void setFaceD(igIndex fid, size_t pid)
	{
		facesDomainId[fid] = pid;
		if (pid + 1 > domainSize)
			domainSize = pid + 1;
	}

	//初始化空网格
	void initialEmptyMesh()
	{
		iGame::iGamePoints* Points = iGame::iGamePoints::New();
		iGame::iGameIntArray* Faces = iGame::iGameIntArray::New();
		Faces->SetNumberOfComponents(3);
		iGame::iGameCellArray<iGame::iGameTriangle>* Triangles = iGame::iGameCellArray<iGame::iGameTriangle>::New();
		Triangles->SetBuffer(Faces->GetRawPointer(), Faces->GetNumberOfValues(), 0);
		iGame::iGameDataSet* dataSet = iGame::iGameDataSet::New();
		dataSet->SetPoints(Points);
		dataSet->SetTriangles(Triangles);
		InitElements(dataSet);
		Mapping();
	}

protected:
	iGameSurfaceMeshBase() { };

	bool NotBuild(BuildStatus type) { return !this->BuildStatus[type]; }
	void MakeBuild(BuildStatus type) { this->BuildStatus[type] = true; }

	void DeleteVertReference(igIndex vertId, bool delete_isolated_vertices = true);
	void DeleteEdgeReference(igIndex edgeId, bool delete_isolated_vertices = true);

	iGameLinkTable* Tables[NUM_NEIGHBOR]{ nullptr };
	iGameIdsArray* E2FTable{ nullptr };

	bool BuildStatus[NUM_BUILD_STATUS]{ false };

	std::vector<uint8_t> VertexDegree;
	std::vector<uint8_t> EdgeDegree;

	DeletedMap DelMask;
	bool Status{ false };

	std::unordered_map<igIndex, iGame::Vector3d> VNs;// vertex normal
	std::unordered_map<igIndex, size_t> facesDomainId;//面片所属分区
	size_t domainSize = 1;//分区个数

};


IGAME_NAMESPACE_END
#endif