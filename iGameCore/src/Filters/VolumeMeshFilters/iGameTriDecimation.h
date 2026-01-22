#ifndef iGameTriDecimation_h
#define iGameTriDecimation_h

#include "iGameMeshAlgorithm.h"
#include "iGameTetMesh.h"
#include "iGamePriorityQueue.h"

IGAME_NAMESPACE_BEGIN
class iGameTriDecimation : public iGameMeshAlgorithm {
    iGameDefineNewObjectMacro(iGameTriDecimation, iGameMeshAlgorithm);
public:
    static iGameTriDecimation* New() { return new iGameTriDecimation; }
    ~iGameTriDecimation() {};

	const char* GetAlgorithmName() override {
		return "Triangle Decimation for Tetrahedral Simplification";
	}

protected:
	iGameTriDecimation() { };
	iGameTetMesh* Mesh{ nullptr };
	int NumberOfPoints{ 0 };
	int NumberOfEdges{ 0 };
	int NumberOfFaces{ 0 };
	int NumberOfVolumes{ 0 };
	iGamePriorityQueue Heap;
	std::vector<Vector3d> OptimalPos;

    bool RequestData(iGameInformationMap* inInfo, iGameInformationMap* outInfo) override {
		// 输入数据从 inInfo 中获取，输出数据放到 outInfo
		if (!inInfo)
		{
			return false;
		}

		this->Mesh = iGameTetMesh::SafeDownCast(inInfo->GetObject(MESH_KEY()));

		// 更新进度，会自动反应到界面
		this->UpdateProgress(0.01);

		if (this->Mesh == nullptr)
		{
			return false;
		}

		// 如果还是同一个Mesh
		outInfo->Add(MESH_KEY(), this->Mesh);

		//if (this->Mesh->NotBuildFace()) {
		//	this->Mesh->BuildFaces();
		//}
		//this->Mesh->BuildVertToFaceLink();
		// this->Mesh->BuildVertToVolumeLink();
		//this->Mesh->BuildFaceToVolumeLink();
		this->Mesh->RequestCellStatus();

		this->NumberOfPoints = this->Mesh->GetNumberOfPoints();
		this->NumberOfEdges = this->Mesh->GetNumberOfEdges();
		this->NumberOfFaces = this->Mesh->GetNumberOfFaces();
		this->NumberOfVolumes = this->Mesh->GetNumberOfVolumes();

		this->OptimalPos.resize(NumberOfFaces);

		//for (int i = 0; i < 10; i++) {
		//	std::cout << this->Mesh->GetFaceNeighborVolumes(i).Size << std::endl;
		//}
		//int count = 0;
		//for (int i = 0; i < NumberOfFaces; i++) {
		//	count += this->Mesh->IsOnBoundaryFace(i) ? 1 : 0;
		//}
		//std::cout << count << std::endl;
		//Links link = this->Mesh->GetVertNeighborFaces(2699);
		//for (int j = 0; j < link.Size; j++) {
		//	std::cout << link[j] << std::endl;
		//}

		igIndex i;
		for (i = 0; i < NumberOfFaces; i++)
		{
			this->InsertFaceToHeap(i);
		}

		this->ResetProgressShiftScale();
		int needEliminatedNum = this->NumberOfFaces / 2;
		for (int totalEliminated = 0; totalEliminated < 100; totalEliminated++)
		{
			Heap.update();
			if (Heap.empty()) {
				int a = 1;
				break;
			}
			igIndex faceId = Heap.top().handle;
			double pri = Heap.top().priority;
			Heap.pop();

			igIndex f[3];
			this->Mesh->GetFaceVertIds(faceId, f);

			if (!this->Mesh->IsCollapsableFace(faceId)) continue;

			for (int i = 0; i < 3; i++) {
				Links link = this->Mesh->GetVertNeighborFaces(f[i]);
				for (int j = 0; j < link.Size; j++) {
					this->Heap.remove(link[j]);
				}
			}

			this->Mesh->CollapseFace(faceId);
			this->Mesh->SetPoint(f[0], OptimalPos[faceId]);
			std::cout << OptimalPos[faceId] << std::endl;
			//Links link = this->Mesh->GetVertNeighborFaces(f[0]);
			//for (int i = 0; i < link.Size; i++) 
			//{
			//	this->InsertFaceToHeap(link[i]);
			//}
		}

		std::cout << this->Mesh->GetNumberOfPoints() << std::endl;
		std::cout << this->Mesh->GetNumberOfEdges() << std::endl;
		std::cout << this->Mesh->GetNumberOfFaces() << std::endl;
		std::cout << this->Mesh->GetNumberOfVolumes() << std::endl << std::endl;
		this->Mesh->GarbageCollection();
		std::cout << this->Mesh->GetNumberOfPoints() << std::endl;
		std::cout << this->Mesh->GetNumberOfEdges() << std::endl;
		std::cout << this->Mesh->GetNumberOfFaces() << std::endl;
		std::cout << this->Mesh->GetNumberOfVolumes() << std::endl;
		return true;
    }

	int EvaluateFace(igIndex faceId)
	{
		int type = 0;
		igIndex f[3];
		this->Mesh->GetFaceVertIds(faceId, f);
		type += this->Mesh->IsOnBoundaryVert(f[0]) ? 1 : 0;
		type += this->Mesh->IsOnBoundaryVert(f[1]) ? 1 : 0;
		type += this->Mesh->IsOnBoundaryVert(f[2]) ? 1 : 0;

		return type;
	}

	void InsertFaceToHeap(igIndex faceId)
	{
		int type = EvaluateFace(faceId);

		double priority = 0.0;
		if (type == 0) { // 内部三角形
			priority = ComputePriority(faceId);
		}

		if (priority != 0.0) {
			Heap.push(-priority, faceId);
		}
	}

	double ComputePriority(igIndex faceId)
	{
		igIndex f[3];
		this->Mesh->GetFaceVertIds(faceId, f);
		Point v0 = this->Mesh->GetPoint(f[0]);
		Point v1 = this->Mesh->GetPoint(f[1]);
		Point v2 = this->Mesh->GetPoint(f[2]);

		std::vector<igIndex> faces;
		for (int i = 0; i < 3; i++) {
			Links link = this->Mesh->GetVertNeighborFaces(f[i]);
			for (int j = 0; j < link.Size; j++) {
				igIndex nei_f[3];
				this->Mesh->GetFaceVertIds(link[j], nei_f);
				int count = 0;
				for (int m = 0; m < 3; m++) {
					for (int n = 0; n < 3; n++) {
						if (f[m] == nei_f[n]) {
							count++;
							break;
						}
					}
				}
				if (count == 1 && link[j] != faceId) {
					faces.push_back(link[j]);
				}
			}
		}

		std::vector<double> origPri(faces.size());
		for (int i = 0; i < faces.size(); i++) {
			origPri[i] = this->GetTriFormFactor(faces[i]);
		}

		Point newPos = (v0 + v1 + v2) / 3;
		this->OptimalPos[faceId] = newPos;

		this->Mesh->SetPoint(f[0], newPos);
		this->Mesh->SetPoint(f[1], newPos);
		this->Mesh->SetPoint(f[2], newPos);

		double priority = 0.0;
		for (int i = 0; i < faces.size(); i++) {
			priority = std::max(priority, std::abs(origPri[i] - this->GetTriFormFactor(faces[i])));
		}
		
		this->Mesh->SetPoint(f[0], v0);
		this->Mesh->SetPoint(f[1], v1);
		this->Mesh->SetPoint(f[2], v2);

		return priority;
	}

	double GetTriFormFactor(igIndex faceId)
	{
		auto f = this->Mesh->GetFace(faceId);
		Point v0 = this->Mesh->GetPoint(f.v(0));
		Point v1 = this->Mesh->GetPoint(f.v(1));
		Point v2 = this->Mesh->GetPoint(f.v(2));

		double a = (v0 - v1).Length();
		double b = (v0 - v2).Length();
		double c = (v1 - v2).Length();

		if (a == 0.0 || b == 0.0 || c == 0.0) {
			return 0.0;
		}

		double q = (a + b + c) / 2;

		return 4 * (q - a) * (q - b) * (q - c) / (a * b * c);
	}

};
IGAME_NAMESPACE_END
#endif