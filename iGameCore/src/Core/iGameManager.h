#ifndef iGameManager_h
#define iGameManager_h

#include "iGameTriMesh.h"
#include "iGameQuadMesh.h"
#include "iGameTetMesh.h"
#include "iGameHexMesh.h"
#include "iGamePriMesh.h"
#include "iGamePolyMesh.h"
#include "iGamePyrMesh.h"
#include "iGameHybridMesh.h"

#include "iGameAnimationData.h"

#include "iGameFilterExport.h"

IGAME_NAMESPACE_BEGIN

class iGameManager : public iGameObject {
	iGameDefineNewObjectMacro(iGameManager, iGameObject);

public:
	static iGameManager* Instance() {
		static iGameManager ins;
		return &ins;
	}
	~iGameManager() {}

	struct Model {
		iGameDataSet* DataSet{ nullptr };
		iGameMesh* Mesh{ nullptr };
		std::vector<std::vector<float>> streamline;
		std::vector<std::vector<float>> streamlineColor;
		iGame::iGameFloatArray* EllipsoidGlyphPoints = nullptr;
		iGame::iGameIntArray* EllipsoidGlyphPointOrders = nullptr;
		iGame::iGameFloatArray* EllipsoidGlyphColors = nullptr;
		float* seedPointsOfstreamline;
		double* points{ nullptr };
		int pointNum{ 0 };
		int* edges{ nullptr };
		int edgeNum{ 0 };
		float* color{ nullptr };
		int colorNum{ 0 };

		MappingData* RenderData{ nullptr };

		bool Hidden{ false };

		bool haveTimeStep{ false };
		iGameAnimationData* ani_data;

		~Model() {
			if (haveTimeStep) {
				delete ani_data;
			}
			else {
				delete DataSet;
			}
		}
		std::string filePath = "";
	};

	void Update() {
		this->InvokeEvent(iGameCommand::UpdateEvent);
	}

	iGameProgressObserver* GetProgressObserver() const { return this->ProgressObserver; }

	bool ExecuteAlgorithm(iGameAlgorithm* algorithm, iGameInformationMap* inInfo) {
		if (!algorithm || !this->currentModel)
		{
			return false;
		}
		clock_t start, end;
		start = clock();

		algorithm->SetProgressObserver(this->ProgressObserver);
		inInfo->Add(MESH_KEY(), this->currentModel->Mesh);
		inInfo->Add(DATASET_KEY(), this->currentModel->DataSet);
		auto* outInfo = iGameInformationMap::New();
		if (!algorithm->ProcessRequest(inInfo, outInfo))
		{
			return false;
		}

		iGameMesh* mesh = iGameMesh::SafeDownCast(outInfo->GetObject(MESH_KEY()));
		iGame::iGameDataSet* dataSet = dynamic_cast<iGame::iGameDataSet*>(outInfo->GetObject(DATASET_KEY()));
		if (mesh != nullptr)
		{
			iGameMesh* _m = currentModel->Mesh;
			currentModel->Mesh = mesh;
			currentModel->Mesh->Mapping();
			currentModel->RenderData = currentModel->Mesh->GetMappingData();
			delete _m;
		}
		if (dataSet != nullptr)
		{
			iGame::iGameDataSet* _d = currentModel->DataSet;
			currentModel->DataSet = dataSet;
			currentModel->points = dataSet->GetPoints()->GetRawPointer();
			currentModel->pointNum = dataSet->GetPoints()->GetNumberOfPoints();
			iGame::iGameIntArray* edges = iGame::iGameIntArray::New();
			GetDrawEdgesData(dataSet, edges);
			currentModel->edges = edges->GetRawPointer();
			currentModel->edgeNum = edges->GetNumberOfTuples();
			delete _d;
		}

		this->Update();

		end = clock();
		std::string out;
		out.append(algorithm->GetAlgorithmName());
		out.append(" success, time: ");
		out.append(FormatTime(end - start));
		igDebug(out);
		delete algorithm;
		return true;
	}

	float centerX = 0.0;
	float centerY = 0.0;
	float centerZ = 0.0;
	float radius = 0.0;
	float bound[6] = { 0.0 };

	int currentModelIdx{ -1 };
	void ResetCenter() {
		auto model = currentModel;
		double minX = FLT_MAX;
		double maxX = -FLT_MAX;
		double minY = FLT_MAX;
		double maxY = -FLT_MAX;
		double minZ = FLT_MAX;
		double maxZ = -FLT_MAX;
		for (int i = 0; i < model->pointNum; i++) {
			minX = std::min(minX, model->points[i * 3]), maxX = std::max(maxX, model->points[i * 3]);
			minY = std::min(minY, model->points[i * 3 + 1]), maxY = std::max(maxY, model->points[i * 3 + 1]);
			minZ = std::min(minZ, model->points[i * 3 + 2]), maxZ = std::max(maxZ, model->points[i * 3 + 2]);
		}
		centerX = (minX + maxX) / 2;
		centerY = (minY + maxY) / 2;
		centerZ = (minZ + maxZ) / 2;
		radius = std::max(maxX - minX, std::max(maxY - minY, maxZ - minZ)) / 2;
		bound[0] = minX;
		bound[1] = maxX;
		bound[2] = minY;
		bound[3] = maxY;
		bound[4] = minZ;
		bound[5] = maxZ;
	}
	void UpdateCenter(float x, float y, float z) {
		centerX = x;
		centerY = y;
		centerZ = z;
	}

	void SetPoint(double* _point, int _pointNum) {
		if (currentModel == nullptr)return;
		currentModel->points = _point;
		currentModel->pointNum = _pointNum;
	}
	void SetColor(float* _color, int _colorNum) {
		if (currentModel == nullptr)return;
		currentModel->color = _color;
		currentModel->colorNum = _colorNum;
	}

	void Register(iGameAnimationData* animationData) {
		Model* model = new Model;
		model->ani_data = animationData;
		model->haveTimeStep = animationData->timeStepNum;
		auto& DataSet = animationData->dataSets[0];
		model->DataSet = DataSet;
		model->points = DataSet->GetPoints()->GetRawPointer();
		model->pointNum = DataSet->GetPoints()->GetNumberOfPoints();

		model->Mesh = DataSet->GenTypedMesh();
		if (model->Mesh) {
			model->Mesh->InitElements(DataSet);
			model->Mesh->Mapping();
			model->RenderData = model->Mesh->GetMappingData();
		}
		if (model->RenderData == nullptr) model->RenderData = new MappingData();

		currentModel = model;
		modelList.push_back(model);
		currentModelIdx = static_cast<int>(modelList.size() - 1);

		if (modelList.size() != 1) return;

		ResetCenter();
	}

	void Register(iGameDataSet* DataSet) {
		Model* model = new Model;
		model->DataSet = DataSet;

		model->Mesh = DataSet->GenTypedMesh();
		if (model->Mesh) {
			model->Mesh->InitElements(DataSet);
			model->Mesh->Mapping();
			model->RenderData = model->Mesh->GetMappingData();
		}
		if (model->RenderData == nullptr) model->RenderData = new MappingData();

		//iGameHexMesh* Mesh = iGameHexMesh::SafeDownCast(model->Mesh);
		//if (DataSet->GetMeshType() == iGameDataSet::MeshType::HYBRID) {
		//	iGameHybridMesh* Mesh = iGameHybridMesh::SafeDownCast(model->Mesh);
		//	std::cout << Mesh->GetNumberOfVolumes() << std::endl;
		//	for (int i = 0; i < Mesh->GetNumberOfVolumes(); i++) {
		//		iGameVolume t = Mesh->GetVolume(i);
		//		std::cout << t.GetVolumeType() << " " << t.GetFaceNum() << " " << t.GetEdgeNum() << std::endl;
		//	}
		//}
		model->points = DataSet->GetPoints()->GetRawPointer();
		model->pointNum = DataSet->GetPoints()->GetNumberOfPoints();
		iGame::iGameIntArray* edges = iGame::iGameIntArray::New();
		GetDrawEdgesData(DataSet, edges);
		model->edges = edges->GetRawPointer();
		model->edgeNum = edges->GetNumberOfTuples();
		currentModel = model;
		modelList.push_back(model);
		currentModelIdx = static_cast<int>(modelList.size() - 1);
		ResetCenter();
	}

	void UnRegister() {

	}

	std::vector<Model*>& GetModelList() {
		return modelList;
	}

	Model*& GetCurrentModel() {
		return currentModel;
	}
	int GetCurrentModelIdx() {
		return currentModelIdx;
	}

	void deleteCurrentModel() {
		for (auto it = modelList.begin(); it != modelList.end(); it++)
		{
			if (*it == currentModel)
			{
				delete* it;
				modelList.erase(it);
				break;
			}
		}
		if (modelList.empty()) {
			currentModel = nullptr;
			currentModelIdx = -1;
		}
		else {
			currentModelIdx = static_cast<int>(modelList.size() - 1);
			currentModel = modelList.front(); // Set currentModel to the first element of the list
		}
	}

	void SetCurrentModel(int _currentModelIdx) {
		if (_currentModelIdx >= modelList.size())
		{
			std::cout << "ERROR : iGameManager fails to set Current Model index\n";
			return;
		}
		this->currentModelIdx = _currentModelIdx;
		currentModel = modelList[_currentModelIdx];
	}

	void CopyMesh() {
		//have error
		delete this->CopyModel;
		Model copymodel = *this->currentModel;
		this->CopyModel = &copymodel;
	}
	void RecoverMesh() {
		//have error
		if (CopyModel == nullptr)return;
		delete modelList[currentIndex];
		modelList[currentIndex] = this->CopyModel;
	}
	void InsertModel(int idx) {
		auto* newModel = new Model;
		modelList.insert(modelList.begin() + idx, newModel);
	}
	void GetDrawEdgesData(iGame::iGameDataSet* DataSet, iGameIntArray* edges)
	{
		auto triangles = DataSet->GetTriangles();
		auto triangleNum = DataSet->GetNumberOfTriangles();
		auto quads = DataSet->GetQuads();
		auto quadNum = DataSet->GetNumberOfQuads();
		auto polygons = DataSet->GetPolygons();
		auto polygonNum = DataSet->GetNumberOfPolygons();
		edges->SetNumberOfComponents(2);
		edges->Reserve(triangleNum * 3 + quadNum * 4 + polygonNum * 5);
		for (int i = 0; i < triangleNum; i++) {
			auto cell = triangles->GetCell(i);
			for (int j = 0; j < 3; j++) {
				edges->AddTuple2(cell.v(j), cell.v((j + 1) % 3));
			}
		}
		for (int i = 0; i < quadNum; i++) {
			auto cell = quads->GetCell(i);
			for (int j = 0; j < 4; j++) {
				edges->AddTuple2(cell.v(j), cell.v((j + 1) % 4));
			}
		}
		for (int i = 0; i < polygonNum; i++) {
			auto cell = polygons->GetCell(i);
			int component = cell.GetVertNum();
			for (int j = 0; j < component; j++) {
				edges->AddTuple2(cell.v(j), cell.v((j + 1) % component));
			}
		}
		return;
	}
private:
	iGameManager() {}
	std::vector<Model*> modelList;
	Model* currentModel{ nullptr };
	Model* CopyModel{ nullptr };
	int currentIndex = -1;
	iGameProgressObserver* ProgressObserver = iGameProgressObserver::New();
};


IGAME_NAMESPACE_END
#endif