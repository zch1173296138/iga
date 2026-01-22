#ifndef iGameSurfaceTriMeshing_h
#define iGameSurfaceTriMeshing_h

#include "iGameMeshAlgorithm.h"
#include "iGameTriMesh.h"
#include <iGameManager.h>
#include <gmsh/include/gmsh.h>

IGAME_NAMESPACE_BEGIN
class iGameSurfaceTriMeshing : public iGameMeshAlgorithm {
	iGameDefineNewObjectMacro(iGameSurfaceTriMeshing, iGameMeshAlgorithm);
public:
	static iGameSurfaceTriMeshing* New() { return new iGameSurfaceTriMeshing; }
	~iGameSurfaceTriMeshing() {};

	const char* GetAlgorithmName() override {
		return "SurfaceTriMeshing";
	}

protected:
	iGameSurfaceTriMeshing() { };
	iGameTriMesh* Mesh{ nullptr };

	bool RequestData(iGameInformationMap* inInfo, iGameInformationMap* outInfo) override {
		// 输入数据从 inInfo 中获取，输出数据放到 outInfo
		if (!inInfo)
		{
			return false;
		}

		//判断是否已读入CAD模型
		std::string _fileName;
		gmsh::model::getFileName(_fileName);
		if (_fileName.empty())
		{
			return false;
		}

		//参数
		int meshAlgorithm = inInfo->GetInt("MeshAlgorithm");
		double meshSizeFactor = inInfo->GetDouble("MeshSizeFactor");
		double meshSizeFromCurvature = inInfo->GetDouble("MeshSizeFromCurvature");

		// 更新进度，会自动反应到界面
		this->UpdateProgress(0.01);

		gmsh::option::setNumber("Mesh.Algorithm", 6);
		if (meshSizeFactor > 0)
			gmsh::option::setNumber("Mesh.MeshSizeFactor", meshSizeFactor);
		if (meshSizeFromCurvature > 0)
			gmsh::option::setNumber("Mesh.MeshSizeFromCurvature", meshSizeFromCurvature);
		gmsh::model::mesh::generate(1);
		gmsh::model::mesh::generate(2);

		this->UpdateProgress(0.8);

		/*****
		读取网格数据
		*****/

		std::vector<iGame::Point> verts;
		std::vector<std::vector<size_t>> faces;
		std::unordered_map<size_t, size_t> faceDomains;
		size_t domainSize = 1;

		std::vector<std::pair<int, int> > entities;
		gmsh::model::getEntities(entities);
		// 读取所有的顶点位置
		std::vector<std::size_t> nodeTags;
		std::vector<double> nodeCoords, nodeParams;
		gmsh::model::mesh::getNodes(nodeTags, nodeCoords, nodeParams, 2, -1, true, false);
		std::vector<std::array<double, 3>> points(nodeTags.size());
		for (size_t i = 0; i < nodeTags.size(); i++) {
			points[nodeTags[i]] = { nodeCoords[3 * i], nodeCoords[3 * i + 1], nodeCoords[3 * i + 2] };
		}
		// 读取表面网格单元
		for (auto e : entities) {
			int dim = e.first, tag = e.second;
			if (dim != 2) continue;
			if (tag > domainSize)
				domainSize = tag;
			std::vector<int> elemTypes;
			std::vector<std::vector<std::size_t> > elemTags, elemNodeTags;
			gmsh::model::mesh::getElements(elemTypes, elemTags, elemNodeTags, dim, tag);
			std::unordered_map<int, int> vmap;
			for (size_t j = 0; j < elemTypes.size(); j++) {
				// 遍历面上的单元
				int type = elemTypes[j];
				if (type != 2) continue;//mush be tri
				for (size_t i = 0; i < elemTags[j].size(); i++) {
					std::vector<size_t> f;
					for (int k = 0; k < 3; k++) {
						if (vmap.count(elemNodeTags[j][i * 3 + k]) == 0) {
							vmap[elemNodeTags[j][i * 3 + k]] = verts.size();
							iGame::Point _v(points[elemNodeTags[j][i * 3 + k]][0], points[elemNodeTags[j][i * 3 + k]][1], points[elemNodeTags[j][i * 3 + k]][2]);
							verts.push_back(_v);
						}
						f.push_back(vmap[elemNodeTags[j][i * 3 + k]]);
					}
					faceDomains[faces.size()] = tag - 1;
					faces.push_back(f);
				}
			}
		}

		this->UpdateProgress(0.9);

		//将数据放到DataSet
		iGame::iGameDataSet* _dataSet = iGame::iGameDataSet::New();
		iGamePoints* Points = iGamePoints::New();
		for (size_t i = 0; i < verts.size(); i++)
		{
			double data[3] = { verts[i][0],verts[i][1], verts[i][2] };
			Points->AddPoint(data);
		}
		_dataSet->SetPoints(Points);
		iGameCellArray<iGameTriangle>* Triangles = iGameCellArray<iGameTriangle>::New();
		for (size_t i = 0; i < faces.size(); i++)
		{
			igIndex vhs[3] = { faces[i][0],faces[i][1], faces[i][2] };
			Triangles->AddCell(vhs, 3);
		}
		_dataSet->SetTriangles(Triangles);
		_dataSet->SetFaceDomains(faceDomains);
		_dataSet->SetDomainSize(domainSize);

		//更新Mesh
		iGame::iGameTriMesh* mesh = dynamic_cast<iGame::iGameTriMesh*>(_dataSet->GenTypedMesh());
		if (mesh)
		{
			mesh->InitElements(_dataSet);
			mesh->Mapping();
			outInfo->Add(MESH_KEY(), mesh);
			outInfo->Add(DATASET_KEY(), _dataSet);
		}

		this->UpdateProgress(1.0);

		return true;
	}

};
IGAME_NAMESPACE_END
#endif