#ifndef iGameLaplacianSmoothing_h
#define iGameLaplacianSmoothing_h

#include "iGameMeshAlgorithm.h"
#include "iGameTriMesh.h"

/*
* 算法示例
*
* 必须重写方法
* public:
*	GetAlgorithmName()
* protected:
*	RequestData()
*
*/

IGAME_NAMESPACE_BEGIN
class iGameLaplacianSmoothing : public iGameMeshAlgorithm {
	iGameDefineNewObjectMacro(iGameLaplacianSmoothing, iGameMeshAlgorithm);
public:
	static iGameLaplacianSmoothing* New() { return new iGameLaplacianSmoothing; }
	~iGameLaplacianSmoothing() {};

	const char* GetAlgorithmName() override {
		return "Laplacian Smoothing";
	}

protected:
	iGameLaplacianSmoothing() { };
	iGameTriMesh* Mesh{ nullptr };

	bool RequestData(iGameInformationMap* inInfo, iGameInformationMap* outInfo) override {
		// 输入数据从 inInfo 中获取，输出数据放到 outInfo
		if (!inInfo)
		{
			return false;
		}

		// 获取网格数据，inInfo->GetObject(MESH_KEY()) 得到 iGameObject 对象，
		// 通过向下转换得到想要的网格对象，注意该算法针对的网格种类，获取对应
		// 的类，如果不是该类或者该类的子类，则会返回 nullptr。
		this->Mesh = iGameTriMesh::SafeDownCast(inInfo->GetObject(MESH_KEY()));

		// 注意这些参数的名称有没有写对
		double lambda = inInfo->GetDouble("lambda");
		int iterTime = inInfo->GetInt("iterTime");

		// 更新进度，会自动反应到界面
		this->UpdateProgress(0.01);

		if (this->Mesh == nullptr)
		{
			return false;
		}

		// 如果还是同一个Mesh
		outInfo->Add(MESH_KEY(), this->Mesh);

		// 初始化网格，表面网格对象初始只有点和面，需要自己手动建立边以及需要
		// 的连接关系
		if (this->Mesh->EdgeNotBuild()) {
			this->Mesh->BuildEdges();
		}
		if (this->Mesh->Vert2EdgeNotBuild()) {
			this->Mesh->BuildVertToEdgeLink();
		}
		if (this->Mesh->Vert2FaceNotBuild()) {
			this->Mesh->BuildVertToFaceLink();
		}
		if (this->Mesh->Edge2FaceNotBuild()) {
			this->Mesh->BuildEdgeToFaceLink();
		}

		this->UpdateProgress(0.10);

		iGamePoints* newPoints = iGamePoints::New();
		iGameDoubleArray* e_cotan = iGameDoubleArray::New();
		newPoints->SetNumberOfPoints(this->Mesh->GetNumberOfPoints());
		e_cotan->SetNumberOfValues(this->Mesh->GetNumberOfEdges());

		// 相当于将进度重新从0开始
		this->ResetProgressShiftScale();
		for (int it = 0; it < iterTime; ++it) {
			for (int i = 0; i < this->Mesh->GetNumberOfEdges(); i++) {
				e_cotan->SetValue(i, this->GetCotanWeight(i));
			}
			for (int vid = 0; vid < this->Mesh->GetNumberOfPoints(); vid++) {
				if (this->Mesh->IsOnBoundaryVert(vid)) continue;
				Vector3f sum(0, 0, 0);
				Point org = this->Mesh->GetPoint(vid);

				double cot_sum = 0;
				Links link = this->Mesh->GetVertNeighborEdges(vid);
				for (int j = 0; j < link.Size; j++) {
					iGameEdge e = this->Mesh->GetEdge(link[j]);
					igIndex opp_vid = e.v0() + e.v1() - vid;
					double cotan = e_cotan->GetValue(link[j]);
					sum += this->Mesh->GetPoint(opp_vid) * cotan;
					cot_sum += cotan;
				}

				sum /= cot_sum;
				auto dir = sum - org;
				newPoints->SetPoint(vid, org + dir * lambda);
			}

			for (int vid = 0; vid < this->Mesh->GetNumberOfPoints(); vid++) {
				if (this->Mesh->IsOnBoundaryVert(vid)) continue;
				this->Mesh->SetPoint(vid, newPoints->GetPoint(vid));
			}
			this->UpdateProgress(double(it + 1) / iterTime);
		}

		delete newPoints;
		delete e_cotan;
		return true;
	}

	double GetCotanWeight(igIndex edgeId)
	{
		double weight = 0.0;

		iGameEdge e = this->Mesh->GetEdge(edgeId);
		Point p0 = this->Mesh->GetPoint(e.v0());
		Point p1 = this->Mesh->GetPoint(e.v1());

		Links link = this->Mesh->GetEdgeNeighborFaces(edgeId);
		for (int i = 0; i < link.Size; i++) {
			iGameTriangle f = this->Mesh->GetTriangle(link[i]);
			igIndex p2_id = f.v0() + f.v1() + f.v2() - e.v0() - e.v1();
			Point p2 = this->Mesh->GetPoint(p2_id);
			Vector3f d0 = p0 - p2;
			Vector3f d1 = p1 - p2;
			double cot = DotProduct(d0, d1) / CrossProduct(d0, d1).Norm();
			weight += cot;
		}

		return weight;
	}

};
IGAME_NAMESPACE_END
#endif