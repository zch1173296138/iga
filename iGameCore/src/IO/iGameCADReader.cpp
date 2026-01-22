#include "iGameCADReader.h"


IGAME_NAMESPACE_BEGIN

iGameCADReader::iGameCADReader()
{

}
iGameCADReader::~iGameCADReader()
{

}

void iGameCADReader::ReadCadFile(const std::string& _InputFile)
{
	std::cout << "Reading " << _InputFile << " File" << std::endl;

	try {
		gmsh::open(_InputFile.c_str());
	}
	catch (...) {
		gmsh::logger::write("Could not load IGES/STEP file: bye!");
		return;
	}

	gmsh::model::occ::synchronize();

	//做一个用于渲染的粗三角化
	gmsh::option::setNumber("Mesh.Algorithm", 5);
	gmsh::option::setNumber("Mesh.MeshSizeFactor", 5);
	gmsh::option::setNumber("Mesh.MeshSizeFromCurvature", 0);
	gmsh::model::mesh::generate(2);

	std::vector<std::pair<int, int> > entities;
	gmsh::model::getEntities(entities);

	verts.resize(0);
	faces.resize(0);
	faceDomains.clear();
	domainSize = 1;
	// 读取所有的顶点位置
	std::vector<std::size_t> nodeTags;
	std::vector<double> nodeCoords, nodeParams;
	gmsh::model::mesh::getNodes(nodeTags, nodeCoords, nodeParams, 2, -1, true, false);
	std::vector<std::array<double, 3>> points(nodeTags.size());
	for (size_t i = 0; i < nodeTags.size(); i++) {
		points[nodeTags[i]] = { nodeCoords[3 * i], nodeCoords[3 * i + 1], nodeCoords[3 * i + 2] };
	}
	int patch_cnt = 0;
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

}

void iGameCADReader::ReadToDateSet(iGameDataSet* _dataSet)
{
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
}

IGAME_NAMESPACE_END
