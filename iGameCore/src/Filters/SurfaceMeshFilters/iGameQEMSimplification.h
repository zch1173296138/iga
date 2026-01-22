#ifndef iGameQEMSimplification_h
#define iGameQEMSimplification_h

#include "iGameMeshAlgorithm.h"
#include "iGameTriMesh.h"
#include "iGameQuadric.h"
#include "iGamePriorityQueue.h"

IGAME_NAMESPACE_BEGIN

static constexpr int QEM_FASTEST = 0;
static constexpr int QEM_NICEST = 1;

static constexpr int QEM_INTERIOR_EDGE = 0;      // 内部边
static constexpr int QEM_HALF_BOUNDARY_EDGE = 1; // 边界半边
static constexpr int QEM_BOUNDARY_EDGE = 2;      // 边界边

template<class _Ty>
struct MVector {
	_Ty Array[64];
	int Size{ 0 };

	void Insert(const _Ty& T) {
		this->Array[Size++] = T;
	}

	_Ty& operator[](int i) { return this->Array[i]; }
	const _Ty& operator[](int i) const { return this->Array[i]; }
};

class iGameQEMSimplification : public iGameMeshAlgorithm {
	iGameDefineNewObjectMacro(iGameQEMSimplification, iGameMeshAlgorithm);
public:
	static iGameQEMSimplification* New() { return new iGameQEMSimplification; }
	~iGameQEMSimplification() {};

	const char* GetAlgorithmName() override {
		return "QEM Simplification";
	}

	int    TargetFaceNum = 0;         // 目标面数
	double TargetReduction = 0.5;     // 减少的百分比
	bool   NormalCheck = true;        // 是否进行法线检查。
	double NormalThr = M_PI / 4.0;    // 法线检查的阈值，以弧度表示。
	double CosineThr = cos(NormalThr);// 法线检查的余弦阈值。
	bool   OptimalPosition = true;    // 是否使用最优位置。
	bool   PreserveBoundary = false;  // 是否保持边界。
	double QuadricEpsilon = 1e-15;    // 二次型的阈值。
	bool   QualityCheck = true;       // 是否进行质量检查。
	double QualityThr = 0.3;          // 用于质量检查的质量阈值。

protected:
	iGameQEMSimplification() { };
	iGameTriMesh* Mesh{ nullptr };
	iGamePointData* Data{ nullptr };
	iGamePriorityQueue Heap;
	std::vector<Quadric<double>> Quadrics;
	std::vector<Vector3d> OptimalPos;
	int mode = QEM_FASTEST;
	int NumberOfPoints{ 0 };
	int NumberOfEdges{ 0 };
	int NumberOfFaces{ 0 };

	bool RequestData(iGameInformationMap* inInfo, iGameInformationMap* outInfo) override 
	{
		if (!inInfo)
		{
			return false;
		}

		this->Mesh = iGameTriMesh::SafeDownCast(inInfo->GetObject(MESH_KEY()));
		
		this->TargetFaceNum = inInfo->GetInt("TargetFaceNum");
		this->TargetReduction = inInfo->GetDouble("TargetReduction");
		this->NormalCheck = inInfo->GetBool("NormalCheck");
		this->OptimalPosition = inInfo->GetBool("OptimalPosition");
		this->PreserveBoundary = inInfo->GetBool("PreserveBoundary");
		this->QualityCheck = inInfo->GetBool("QualityCheck");

		this->UpdateProgress(0.01);

		if (this->Mesh == nullptr)
		{
			return false;
		}

		iGameDataArray* Scalar{ nullptr };
		this->Data = this->Mesh->GetPointData();
		if (this->Data)
		{
			Scalar = this->Data->GetScalars(0);
		}
		
		//std::cout << Scalar->GetNumberOfComponents() << std::endl;

		outInfo->Add(MESH_KEY(), this->Mesh);

		this->Mesh->RequestCellStatus();
		this->NumberOfPoints = this->Mesh->GetNumberOfPoints();
		this->NumberOfEdges = this->Mesh->GetNumberOfEdges();
		this->NumberOfFaces = this->Mesh->GetNumberOfFaces();
		this->OptimalPos.resize(this->NumberOfEdges);
		if (this->TargetReduction != 0) {
			this->TargetFaceNum = this->NumberOfFaces * (1 - this->TargetReduction);
		}

		this->UpdateProgress(0.03);
		this->InitQuadric();
		this->UpdateProgress(0.05);
		this->SetProgreeScale(0.3);
		int blockNum = this->NumberOfEdges / 100;
		int progress = 0;
		for (int i = 0; i < this->NumberOfEdges; i++) {
			this->InsertEdgeToHeap(i);
			if (i >= blockNum * progress) {
				this->UpdateProgress(0.01 * progress);
				progress++;
			}
		}
		
		this->ResetProgressShiftScale();
		int needEliminatedNum = this->NumberOfFaces - this->TargetFaceNum;
		blockNum = needEliminatedNum / 100;
		progress = 0;
		for (int totalEliminated = 0; totalEliminated < needEliminatedNum; ) {
			Heap.update();
			if (Heap.empty()) {
				break;
			}

			igIndex edgeId = Heap.top().handle;
			double pri = Heap.top().priority;
			Heap.pop();

			igIndex e[2];
			this->Mesh->GetEdgeVertIds(edgeId, e);

			if (!this->Mesh->IsCollapsable(edgeId)) continue;

			totalEliminated += this->Mesh->GetEdgeNeighborFaces(edgeId).Size;
			if (totalEliminated >= blockNum * progress) {
				this->UpdateProgress(0.01 * progress);
				progress++;
			}

			if (mode == QEM_FASTEST) {
				for (int i = 0; i < 2; ++i) {
					Links link = this->Mesh->GetVertNeighborEdges(e[i]);
					for (int j = 0; j < link.Size; j++) {
						Heap.remove(link[j]);
					}
				}
				Quadrics[e[1]] += Quadrics[e[0]];
			}
			else if (mode == QEM_NICEST) {
				for (int i = 0; i < 2; ++i) {
					Links link = this->Mesh->GetVertNeighborFaces(e[i]);
					for (int j = 0; j < link.Size; j++) {
						auto f = this->Mesh->GetTriangle(link[j]);
						Heap.remove(f.e0());
						Heap.remove(f.e1());
						Heap.remove(f.e2());
					}
				}
			}

			if (Scalar) 
			{
				VectorD<double, 9> scalar1;
				VectorD<double, 9> scalar2;
				Scalar->GetTupleD(e[0], scalar1.Pointer());
				Scalar->GetTupleD(e[1], scalar2.Pointer());
				Scalar->SetTupleD(e[1], ((scalar1 + scalar2) / 2).Pointer());
			}


			this->Mesh->CollapseEdge(edgeId);
			this->Mesh->SetPoint(e[1], this->OptimalPos[edgeId]);

			if (mode == QEM_FASTEST) {
				Links link = this->Mesh->GetVertNeighborEdges(e[1]);
				for (int i = 0; i < link.Size; i++) {
					this->InsertEdgeToHeap(link[i]);
				}
			}
			else if (mode == QEM_NICEST) {

				MVector<igIndex> edgeIds;
				Links link = this->Mesh->GetVertNeighborEdges(e[1]);
				for (int i = 0; i < link.Size; i++) {
					edgeIds.Insert(link[i]);
				}
				link = this->Mesh->GetVertNeighborFaces(e[1]);
				for (int i = 0; i < link.Size; i++) {
					edgeIds.Insert(this->GetEdgeFromVert(e[1], link[i]));
				}

				
				link = this->Mesh->GetVertNeighborVerts(e[1]);
				for (int i = 0; i < link.Size; i++) {
					this->Quadrics[link[i]].SetZero();
					Links fs = this->Mesh->GetVertNeighborFaces(link[i]);
					for (int j = 0; j < fs.Size; j++) {
						Quadric q = QuadricFace(fs[j]);
						this->Quadrics[link[i]] += q;
					}
				}

				this->Quadrics[e[1]].SetZero();
				Links fs = this->Mesh->GetVertNeighborFaces(e[1]);
				for (int j = 0; j < fs.Size; j++) {
					Quadric q = QuadricFace(fs[j]);
					this->Quadrics[e[1]] += q;
				}

				for (int i = 0; i < edgeIds.Size; i++) {
					this->InsertEdgeToHeap(edgeIds[i]);
				}
			}

			//Links lin k = this->Mesh->GetVertNeighborVerts(e[1]);
			//VectorD<double, 9> scalar;
			//VectorD<double, 9> newScalar;
			//newScalar.SetZero();
			//for (int i = 0; i < link.Size; i++) {
			//	Scalar->GetTupleD(link[i], scalar.Pointer());
			//	for (int j = 0; j < Scalar->GetNumberOfComponents(); j++) {
			//		newScalar[j] += scalar[j];
			//	}
			//}
			//for (int j = 0; j < Scalar->GetNumberOfComponents(); j++) {
			//	newScalar[j] /= link.Size;
			//}
			//Scalar->SetTupleD(e[1], newScalar.Pointer());
		}

		//for (int i = 0; i < this->Mesh->GetNumberOfPoints(); i++) {
		//	if (!this->Mesh->IsVertValid(i)) continue;
		//	std::cout << "VertId: " << i << ", Degree: " << this->Mesh->GetDegree(i) << "\n";
		//	std::cout << " V2E: ";
		//	Links link = this->Mesh->GetVertNeighborEdges(i);
		//	link.Print();
		//	std::cout << " V2F: ";
		//	link = this->Mesh->GetVertNeighborFaces(i);
		//	link.Print();
		//}
		//std::cout << "\n";
		//for (int i = 0; i < this->Mesh->GetNumberOfEdges(); i++) {
		//	if (!this->Mesh->IsEdgeValid(i)) continue;
		//	auto e = this->Mesh->GetEdge(i);
		//	std::cout << "EdgeId: " << i << ", Degree: " << this->Mesh->GetEdgeDegree(i) <<", vertIds: [" << e.v0() << " " << e.v1() << "]\n";
		//	std::cout << " E2F: ";
		//	Links link = this->Mesh->GetEdgeNeighborFaces(i);
		//	link.Print();
		//}
		//std::cout << "\n";
		//for (int i = 0; i < this->Mesh->GetNumberOfFaces(); i++) {
		//	if (!this->Mesh->IsFaceValid(i)) continue;
		//	auto f = this->Mesh->GetTriangle(i);
		//	std::cout << "FaceId: " << i << ", vertIds: [" << f.v0() << " " << f.v1() << " " << f.v2() << "]" 
		//								 << ", edgeIds: [" << f.e0() << " " << f.e1() << " " << f.e2() << "]" << std::endl;
		//	std::cout << " F2F: ";
		//	Links link = this->Mesh->GetFaceNeighborFaces(i);
		//	link.Print();
		//}

		if (Scalar)
		{
			igIndex j = 0;
			for (igIndex i = 0; i < this->Mesh->GetNumberOfPoints(); i++) {
				if (this->Mesh->IsValidVert(i)) {
					double tem[9];
					Scalar->GetTupleD(i, tem);
					Scalar->SetTupleD(j++, tem);
				}
			}
			Scalar->SetNumberOfTuples(j);
		}

		this->Mesh->GarbageCollection();
		return true;
	}

	void InitQuadric()
	{
		this->Quadrics.resize(this->NumberOfPoints);
		for (int i = 0; i < this->NumberOfPoints; i++) {
			Quadrics[i].SetZero();
		}

		for (int i = 0; i < this->NumberOfFaces; i++) {
			auto f = this->Mesh->GetTriangle(i);
			Point v0 = this->Mesh->GetPoint(f.v0());
			Point v1 = this->Mesh->GetPoint(f.v1());
			Point v2 = this->Mesh->GetPoint(f.v2());

			Vector3d d10 = v1 - v0;
			Vector3d d20 = v2 - v0;

			Vector3d normal = CrossProduct(d10, d20);

			double d = normal.Dot(v0);
			Quadric<double> q;
			q.ByPlane(normal, -d);

			Quadrics[f.v0()] += q;
			Quadrics[f.v1()] += q;
			Quadrics[f.v2()] += q;
		}
	}

	int EvaluateEdge(igIndex edgeId)
	{
		int type;
		igIndex e[2];
		this->Mesh->GetEdgeVertIds(edgeId, e);
		bool flag0 = this->Mesh->IsOnBoundaryVert(e[0]);
		bool flag1 = this->Mesh->IsOnBoundaryVert(e[1]);
		if (!flag0 && !flag1) {
			type = QEM_INTERIOR_EDGE;
		}
		else if (flag0 || flag1) {
			type = QEM_HALF_BOUNDARY_EDGE;
		}
		else {
			type = QEM_BOUNDARY_EDGE;
		}
		return type;
	}

	void InsertEdgeToHeap(igIndex edgeId)
	{
		int type = EvaluateEdge(edgeId);

		if ((type == QEM_BOUNDARY_EDGE || type == QEM_HALF_BOUNDARY_EDGE) && PreserveBoundary) {
			return;
		}

		double priority = ComputePriority(edgeId);

		if (priority != std::numeric_limits<double>::max()) {
			Heap.push(priority, edgeId);
		}
	}

	double ComputePriority(igIndex edgeId)
	{
		igIndex e[2];
		this->Mesh->GetEdgeVertIds(edgeId, e);
		Point v0 = this->Mesh->GetPoint(e[0]);
		Point v1 = this->Mesh->GetPoint(e[1]);

		Links ef = this->Mesh->GetEdgeNeighborFaces(edgeId);
		igIndex fid0 = ef.Size > 0 ? ef[0] : -1;
		igIndex fid1 = ef.Size > 1 ? ef[1] : -1;

		MVector<Vector3d> origNormal;
		Links link = this->GetEdgeRingFaces(edgeId);
		if (this->NormalCheck) {
			for (int i = 0; i < link.Size; ++i) {
				if (link[i] != fid0 && link[i] != fid1) {
					origNormal[i] = Normal(link[i]);
					origNormal[i].Normalize();
				}
			}
		}

		double origQuality = std::numeric_limits<double>::max();
		if (this->QualityCheck) {
			for (int i = 0; i < link.Size; ++i) {
				if (link[i] != fid0 && link[i] != fid1) {
					origQuality = std::min(origQuality, QualityFace(link[i]));
				}
			}
		}

		this->OptimalPos[edgeId] = this->ComputePosition(edgeId);
		this->Mesh->SetPoint(e[0], this->OptimalPos[edgeId]);
		this->Mesh->SetPoint(e[1], this->OptimalPos[edgeId]);

		double minCos = std::numeric_limits<double>::max();
		if (this->NormalCheck) {
			for (int i = 0; i < link.Size; ++i) {
				if (link[i] != fid0 && link[i] != fid1) {
					Vector3d n = Normal(link[i]).Normalized();
					double cos = n.Dot(origNormal[i]);
					minCos = std::min(minCos, cos);
				}
			}
		}

		double newQuality = std::numeric_limits<double>::max();
		if (this->QualityCheck) {
			for (int i = 0; i < link.Size; ++i) {
				if (link[i] != fid0 && link[i] != fid1) {
					newQuality = std::min(newQuality, QualityFace(link[i]));
				}
			}
		}

		this->Mesh->SetPoint(e[0], v0);
		this->Mesh->SetPoint(e[1], v1);

		Quadric<double> q = Quadrics[e[0]];
		q += Quadrics[e[1]];
		double error = q.Apply(this->OptimalPos[edgeId]);

		if (newQuality > this->QualityThr) newQuality = this->QualityThr;

		if (this->NormalCheck) {
			if (minCos > this->CosineThr) minCos = this->CosineThr;
			minCos = fabs((minCos + 1.0) / 2.0);
		}

		error = std::max(error, this->QuadricEpsilon);
		if (error <= this->QuadricEpsilon)
		{
			error *= (v0 - v1).Norm();
		}

		double priority = std::numeric_limits<double>::max();
		if (QualityCheck && newQuality < 0.1 && newQuality < origQuality) {
			return priority;
		}

			if (!this->QualityCheck && !this->NormalCheck) priority = error;
			if (this->QualityCheck && !this->NormalCheck) priority = error / newQuality;
			if (!this->QualityCheck && this->NormalCheck) priority = error / minCos;
			if (this->QualityCheck && this->NormalCheck) priority = error / (newQuality * minCos);
			return priority;
	}

	Vector3d ComputePosition(igIndex edgeId)
	{
		igIndex e[2];
		this->Mesh->GetEdgeVertIds(edgeId, e);
		Vector3d newPos = (this->Mesh->GetPoint(e[0]) + this->Mesh->GetPoint(e[1])) / 2.0;
		if (this->OptimalPosition) {
			Quadric q = Quadrics[e[0]];
			q += Quadrics[e[1]];
			if (q.Apply(newPos) > this->QuadricEpsilon) {
				q.FindMinimum(newPos);
			}
		}
		return newPos;
	}

	Links GetEdgeRingFaces(igIndex edgeId) {
		igIndex e[2];
		this->Mesh->GetEdgeVertIds(edgeId, e);
		Links link1 = this->Mesh->GetVertNeighborFaces(e[0]);
		Links link2 = this->Mesh->GetVertNeighborFaces(e[1]);
		Links link3 = this->Mesh->GetEdgeNeighborFaces(edgeId);

		Links link;
		for (int i = 0; i < link1.Size; i++) {
			link.Insert(link1[i]);
		}
		for (int i = 0; i < link2.Size; i++) {
			bool flag = true;
			for (int j = 0; j < link3.Size; j++) {
				if (link2[i] == link3[j]) {
					flag = false;
					break;
				}
			}
			if(flag) link.Insert(link2[i]);
		}
		return link;
	}
	
	Quadric<double> QuadricFace(igIndex faceId)
	{
		auto f = this->Mesh->GetTriangle(faceId);
		Point v0 = this->Mesh->GetPoint(f.v0());
		Point v1 = this->Mesh->GetPoint(f.v1());
		Point v2 = this->Mesh->GetPoint(f.v2());

		Vector3f d10 = v1 - v0;
		Vector3f d20 = v2 - v0;

		Vector3d normal = CrossProduct(d10, d20);
		double d = normal.Dot(v0);
		Quadric<double> q;
		q.ByPlane(normal, -d);
		return q;
	}

	double QualityFace(igIndex faceId)
	{
		auto f = this->Mesh->GetTriangle(faceId);
		Point v0 = this->Mesh->GetPoint(f.v0());
		Point v1 = this->Mesh->GetPoint(f.v1());
		Point v2 = this->Mesh->GetPoint(f.v2());

		Vector3f d10 = v1 - v0;
		Vector3f d20 = v2 - v0;
		Vector3f d12 = v1 - v2;

		Vector3f normal = CrossProduct(d10, d20);

		double a = normal.Norm();
		if (a == 0) return 0;
		double b = std::max(d10.SquaredNorm(), std::max(d20.SquaredNorm(), d12.SquaredNorm()));
		if (b == 0) return 0;
		return a / b;
	}

	Vector3d Normal(igIndex faceId)
	{
		auto f = this->Mesh->GetTriangle(faceId);
		Point v0 = this->Mesh->GetPoint(f.v0());
		Point v1 = this->Mesh->GetPoint(f.v1());
		Point v2 = this->Mesh->GetPoint(f.v2());

		Vector3f d10 = v1 - v0;
		Vector3f d20 = v2 - v0;

		Vector3d normal = CrossProduct(d10, d20);
		return normal;
	}

	igIndex GetEdgeFromVert(igIndex vertId, igIndex faceId) {
		auto f = this->Mesh->GetTriangle(faceId);
		int i = 0;
		while (f.v(i) != vertId) i++;
		return f.e((i + 1) % 3);
	}
};
IGAME_NAMESPACE_END
#endif