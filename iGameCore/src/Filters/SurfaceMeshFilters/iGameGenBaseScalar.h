#ifndef iGameGenBaseScalar_h
#define iGameGenBaseScalar_h

#include "iGameMeshAlgorithm.h"
#include "SimpleMeshMath.h"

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
class iGameGenBaseScalar : public iGameMeshAlgorithm {
	iGameDefineNewObjectMacro(iGameGenBaseScalar, iGameMeshAlgorithm);
public:
	static iGameGenBaseScalar* New() { return new iGameGenBaseScalar; }
	~iGameGenBaseScalar() {};

	const char* GetAlgorithmName() override {
		return "Generate Base Scalar";
	}

protected:
	iGameGenBaseScalar() { };

	bool RequestData(iGameInformationMap* inInfo, iGameInformationMap* outInfo) override {
		// 输入数据从 inInfo 中获取，输出数据放到 outInfo
		if (!inInfo)
		{
			return false;
		}
		// 获取网格数据，inInfo->GetObject(MESH_KEY()) 得到 iGameObject 对象，
		// 通过向下转换得到想要的网格对象，注意该算法针对的网格种类，获取对应
		// 的类，如果不是该类或者该类的子类，则会返回 nullptr。

		this->DataSet = iGameDataSet::SafeDownCast(inInfo->GetObject(DATASET_KEY()));
		// 更新进度，会自动反应到界面
		this->UpdateProgress(0.01);
		if (this->DataSet == nullptr) {
			return false;
		}
		// 还是同一个Mesh
		outInfo->Add(MESH_KEY(), this->Mesh);

		auto Points = this->DataSet->GetPoints();
		int PointNum = this->DataSet->GetNumberOfPoints();
		iGameFloatArray* Scalar = iGameFloatArray::New();
		Scalar->SetName("Position");
		Scalar->SetNumberOfComponents(3);
		Scalar->Reserve(PointNum);
		Point p;
		for (int i = 0; i < PointNum; i++) {
			p = Points->GetPoint(i);
			Scalar->AddTuple3(p[0], p[1], p[2]);
			this->UpdateProgress((float)i / (3.0 * (float)PointNum));
		}
		auto pointData = this->DataSet->GetPointData();
		if (pointData == nullptr) {
			this->DataSet->SetPointData(iGamePointData::New());
		}
		this->DataSet->GetPointData()->AddScalars(Scalar);


		iGameFloatArray* Scalar_1 = iGameFloatArray::New();
		Scalar_1->SetName("Curvature");
		Scalar_1->SetNumberOfComponents(1);
		Scalar_1->Reserve(PointNum);
		this->Mesh = iGameSurfaceMesh::SafeDownCast(inInfo->GetObject(MESH_KEY()));
		if (Mesh == nullptr) return false;
		if (this->Mesh->Vert2FaceNotBuild()) {
			this->Mesh->BuildVertToFaceLink();
		}
		genAllVertexNormal();
		for (int i = 0; i < PointNum; i++) {
			float ret = 0;
			auto vn = PointNormals[i];
			Links fhs = this->Mesh->GetVertNeighborFaces(i);
			for (int j = 0; j < fhs.Size; j++) {
				auto fn = FaceNormals[fhs[j]];
				ret += vn.Dot(fn);
			}
			ret /= fhs.Size;
			Scalar_1->AddValue(ret);
			this->UpdateProgress(((float)i + PointNum) / (3.0 * (float)PointNum));
		}
		this->DataSet->GetPointData()->AddScalars(Scalar_1);

		iGameFloatArray* Tensor = iGameFloatArray::New();
		Tensor->SetName("TEST_TENSOR");
		Tensor->SetNumberOfComponents(3);//3*3
		Tensor->Reserve(3 * PointNum);
		iGamePoints* NewPoints = iGamePoints::New();
		float tmp = .0f;
		for (int i = 0; i < PointNum; i++) {
			p = Mesh->GetPoint(i);
			//Tensor->AddTuple3(p[0] * p[0], p[0] * p[1], p[0] * p[2]);
			//Tensor->AddTuple3(p[1] * p[0], p[1] * p[1], p[1] * p[2]);
			//Tensor->AddTuple3(p[2] * p[0], p[2] * p[1], p[2] * p[2]);
			Tensor->AddTuple3(p[0], p[1], p[2]);
			Tensor->AddTuple3(p[1], p[0] + p[2], p[1]);
			Tensor->AddTuple3(p[2], p[1], p[0] - p[2]);
			this->UpdateProgress(((float)i + 2.0 * PointNum) / (3.0 * (float)PointNum));
		}
		//for (int i = 0; i < 50; i++) {
		//	for (int j = 0; j < 50; j++) {
		//		p[0] = i * 1.0 / 50.0;
		//		p[1] = j * 1.0 / 50.0;
		//		tmp = (p[0] - p[1]) * (p[0] - p[1]) + 1;
		//		if (tmp < .0f)continue;
		//		p[2] = std::sqrt(tmp);
		//		NewPoints->AddPoint(p);
		//		Tensor->AddTuple9(
		//			1, 1, 0,
		//			0, p[2], p[1],
		//			p[1] * p[2], p[0] * p[2], p[0] * p[1]);
		//		p[2] *= -1.0;
		//		NewPoints->AddPoint(p);
		//		Tensor->AddTuple9(
		//			1, 1, 0,
		//			0, p[2], p[1],
		//			p[1] * p[2], p[0] * p[2], p[0] * p[1]);
		//	}
		//}
		this->DataSet->GetPointData()->AddTensors(Tensor);
		FaceNormals.clear();
		PointNormals.clear();
		return true;
	}
	void genAllFaceNormal() {
		int fcnt = Mesh->GetNumberOfFaces();
		FaceNormals.reserve(fcnt);
		for (int i = 0; i < fcnt; i++) {
			getFaceNormal(i);
			FaceNormals.emplace_back(this->normal);
		}
	}

	void genAllVertexNormal() {
		genAllFaceNormal();
		int vcnt = Mesh->GetNumberOfPoints();
		PointNormals.reserve(vcnt);

		Vector3f N = { 0, 0, 0 };
		float n[16] = { 0 };
		for (int i = 0; i < vcnt; i++) {
			Links fhs = this->Mesh->GetVertNeighborFaces(i);
			for (int j = 0; j < fhs.Size; j++) {
				N += FaceNormals[fhs[j]];
			}
			N.Normalize();
			PointNormals.emplace_back(N);
		}

	}
	Point getFaceNormal(igIndex fh) {
		auto f = this->Mesh->GetFace(fh);
		Point p[3];
		normal = { 0,0,0 };
		for (int i = 2; i < f.GetVertNum(); i++) {
			p[0] = Mesh->GetPoint(f.v(0));
			p[1] = Mesh->GetPoint(f.v(i - 1));
			p[2] = Mesh->GetPoint(f.v(i));
			this->normal += SimpleMeshMath::GetTriNormal(p[0], p[1], p[2]);
		}
		this->normal.Normalize();
		return this->normal;
	}
private:
	iGameSurfaceMesh* Mesh{ nullptr };
	iGameDataSet* DataSet{ nullptr };
	Vector3f normal;
	std::vector<Vector3f>FaceNormals;
	std::vector<Vector3f>PointNormals;
};
IGAME_NAMESPACE_END
#endif