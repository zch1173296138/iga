#include "iGameMSHReader.h"

IGAME_NAMESPACE_BEGIN

iGameMSHReader::iGameMSHReader()
{

}
iGameMSHReader::~iGameMSHReader()
{

}

void iGameMSHReader::ReadMshFile(const std::string& _InputFile)
{
	std::cout << "Reading " << _InputFile << " File" << std::endl;

	std::ifstream fmsh(_InputFile);
	if (!fmsh.is_open())
	{
		std::cerr << "can not open msh file" << std::endl;
		return;
	}

	double xmin, ymin, zmin, xmax, ymax, zmax;
	int index;
	double version;
	int temp1, temp2, temp3, temp4, temp5, temp6, temp7;
	int np, nc, nf, nv;
	std::string notion;

	getline(fmsh, notion);              // $MeshFormat
	fmsh >> version >> temp1 >> temp2;  // 版本号
	getline(fmsh, notion);              // 版本号后面的换行符
	getline(fmsh, notion);              // $EndMeshFormat
	getline(fmsh, notion);              // $Entities

	fmsh >> np >> nc >> nf >> nv;       // 点数 曲线数 面片数 模型数
	getline(fmsh, notion);              // 换行符

	//点读取
	for (int i = 0; i < np; ++i) {
		getline(fmsh, notion);
	}

	//边读取
	for (int i = 0; i < nc; ++i) {
		getline(fmsh, notion);
		std::istringstream ss(notion);
		//        ss >> index >> xmin >> ymin >> zmin >> xmax >> ymax >> zmax;
	}

	//面读取
	for (int i = 0; i < nf; ++i) {
		getline(fmsh, notion);
		std::istringstream ss(notion);
		//        ss >> index >> xmin >> ymin >> zmin >> xmax >> ymax >> zmax;
	}

	//体读取
	for (int i = 0; i < nv; ++i) {
		getline(fmsh, notion);
		std::istringstream ss(notion);
		//        ss >> index >> xmin >> ymin >> zmin >> xmax >> ymax >> zmax;
	}

	getline(fmsh, notion);  // $EndEntities
	getline(fmsh, notion);  // $Nodes

	//node读取
	int numEntityBlocks, numNodes, minNodeTag, maxNodeTag;
	fmsh >> numEntityBlocks >> numNodes >> minNodeTag >> maxNodeTag;

	std::vector<int> mesh_count = { np, nc, nf, nv };

	std::unordered_map<int, int> id2vhs;
	verts.resize(0);
	for (int i = 0; i < 4; ++i) {
		for (int point_count = 0; point_count < mesh_count[i]; point_count++) {
			int entityDim, entityTag, parametric, numNodesInBlock, nodeTag;
			fmsh >> entityDim >> entityTag >> parametric >> numNodesInBlock;
			std::vector<int>nodeTags;
			for (int j = 0; j < numNodesInBlock; ++j) {
				fmsh >> nodeTag;
				nodeTags.push_back(nodeTag);
			}
			for (int j = 0; j < numNodesInBlock; ++j) {
				// 点读取
				double x, y, z;
				fmsh >> x >> y >> z;
				// 如果parametric为1，则需要进行参数域的读取
				// fmsh >> u >> v >> w
				if (id2vhs.count(nodeTags[j]) == 0)
				{
					id2vhs[nodeTags[j]] = verts.size();
					iGame::Point _v(x, y, z);
					verts.push_back(_v);
				}
			}
		}
	}

	getline(fmsh, notion);  // 换行符
	getline(fmsh, notion);	// $EndNodes
	getline(fmsh, notion);  // $Elements

	//element读取
	int numElements, minElementTag, maxElementTag;
	fmsh >> numEntityBlocks >> numElements >> minElementTag >> maxElementTag;

	int entityDim/*实体的维度，点0维，边1维，面2维，体3维*/, entityTag, elementType, numElementsInBlock;
	int elementTag, nodeTag[4];
	//点
	for (int i = 0; i < np; ++i) {
		fmsh >> entityDim >> entityTag >> elementType >> numElementsInBlock;
		for (int j = 0; j < numElementsInBlock; ++j) {
			fmsh >> elementTag >> nodeTag[0];
		}

		if (entityTag == np)
			break;
	}

	for (int i = 0; i < nc; ++i) {
		fmsh >> entityDim >> entityTag >> elementType >> numElementsInBlock;

		for (int j = 0; j < numElementsInBlock; ++j) {
			fmsh >> elementTag >> nodeTag[0] >> nodeTag[1];

			//// 添加曲线标记
			//vertex2entityList[nodeTag[0] - 1].insert({ 1, i });
			//vertex2entityList[nodeTag[1] - 1].insert({ 1, i });

			//if (nodeTag[0] < nodeTag[1])
			//	vertexPair2curveMap[{nodeTag[0] - 1, nodeTag[1] - 1}] = i;
			//else
			//	vertexPair2curveMap[{nodeTag[1] - 1, nodeTag[0] - 1}] = i;
		}

		if (entityTag == nc)
			break;
	}

	//面
	faces.resize(0);
	domainSize = nf;
	for (int i = 0; i < nf; ++i) {
		fmsh >> entityDim >> entityTag >> elementType >> numElementsInBlock;

		for (int j = 0; j < numElementsInBlock; ++j) {
			fmsh >> elementTag >> nodeTag[0] >> nodeTag[1] >> nodeTag[2];

			std::vector<size_t> vhs;
			vhs.push_back(id2vhs[nodeTag[0]]);
			vhs.push_back(id2vhs[nodeTag[1]]);
			vhs.push_back(id2vhs[nodeTag[2]]);
			faceDomains[faces.size()] = i;
			faces.push_back(vhs);
		}
		if (entityTag == nf)
			break;
	}

	std::cout << "done.\n";
}

void iGameMSHReader::ReadToDateSet(iGameDataSet* _dataSet)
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
