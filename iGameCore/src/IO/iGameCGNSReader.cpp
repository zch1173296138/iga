#include "iGameCGNSReader.h"


IGAME_NAMESPACE_BEGIN

iGameCGNSReader::iGameCGNSReader()
{

}
iGameCGNSReader::~iGameCGNSReader()
{

}

void iGameCGNSReader::ReadCgnsFile(const std::string& _InputFile)
{
	std::cout << "Reading " << _InputFile << " File" << std::endl;

	// 打开CGNS文件
	int fileHandle;
	cg_open(_InputFile.c_str(), CG_MODE_READ, &fileHandle);

	// 获取网格区域数量
	int baseIndex = 1;//从1开始编号
	int numZones;
	cg_nzones(fileHandle, baseIndex, &numZones);

	std::unordered_map<iGame::Point, size_t> VM;

	// 读取每个网格区域的网格信息
	verts.resize(0);
	faces.resize(0);
	for (int z = 1; z <= numZones; ++z)
	{
		ZoneType_t zoneType;
		cg_zone_type(fileHandle, baseIndex, z, &zoneType);
		if (zoneType != Unstructured) {
			std::cerr << "Error: Only Unstructured surface mesh supported." << std::endl;
			continue;
		}

		cgsize_t zoneSize[3]; //3D unstructured: NVertex, NCell3D, NBoundVertex
		char zonename[100];
		cg_zone_read(fileHandle, baseIndex, z, zonename, zoneSize);

		// 读取节点坐标
		cgsize_t rangeMin[3] = { 1, 1, 1 };
		cgsize_t rangeMax[3] = { zoneSize[0], zoneSize[0], zoneSize[0] };
		std::vector<std::vector<double>> coordinates(3, std::vector<double>(zoneSize[0]));
		cg_coord_read(fileHandle, baseIndex, z, "CoordinateX", RealDouble, rangeMin, rangeMax, coordinates[0].data());
		cg_coord_read(fileHandle, baseIndex, z, "CoordinateY", RealDouble, rangeMin, rangeMax, coordinates[1].data());
		cg_coord_read(fileHandle, baseIndex, z, "CoordinateZ", RealDouble, rangeMin, rangeMax, coordinates[2].data());

		// 读取单元数据
		std::vector<cgsize_t> elements(zoneSize[1] * 3);
		cg_elements_read(fileHandle, baseIndex, z, 1, elements.data(), NULL);

		// 存储到verts和faces数组中
		std::vector<igIndex> idx2vh(coordinates[0].size());
		for (size_t i = 0; i < coordinates[0].size(); i++)
		{
			iGame::Point v = { coordinates[0][i], coordinates[1][i], coordinates[2][i] };
			if (VM.count(v))
				idx2vh[i] = VM[v];
			else
			{
				idx2vh[i] = verts.size();
				VM[v] = verts.size();
				verts.push_back(v);
			}
		}
		for (size_t i = 0; i < elements.size(); i += 3)
		{
			faceDomains[faces.size()] = z - 1;
			if (z > domainSize)
				domainSize = z;
			faces.push_back({ idx2vh[elements[i] - 1],idx2vh[elements[i + 1] - 1],idx2vh[elements[i + 2] - 1] });
		}
	}

	// 关闭CGNS文件
	cg_close(fileHandle);
}

void iGameCGNSReader::ReadToDataSet(iGameDataSet* _dataSet)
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
