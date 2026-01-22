#include "iGameMESHReader.h"
IGAME_NAMESPACE_BEGIN

iGameMESHReader::iGameMESHReader()
{

}
iGameMESHReader::~iGameMESHReader()
{

}
const char* iGameMESHReader::ReadPoints(const char* left, int VertexNum)
{
	iGamePoints* Points = iGamePoints::New();
	Points->Resize(VertexNum);
	double p[3] = { 0 };
	const char* lineEnd;
	for (int i = 0; i < VertexNum; i++)
	{
		while (*left == ' ')left++;
		lineEnd = strchr(left, '\n');
		if (*left == '\r' || *left == '\n') {
			i--;
			left = lineEnd + 1;
			continue;
		}
		for (int j = 0; j < 3; j++) {
			left = mAtof(left, p[j]) + 1;
		}
		left = lineEnd + 1;
		Points->AddPoint(p);
	}
	DataSet->SetPoints(Points);
	return left;
}
const char* iGameMESHReader::ReadCells(const char* left, int CellNum, iGameIntArray* Cells)
{
	Cells->Resize(CellNum);
	int Component = Cells->GetNumberOfComponents();
	const char* lineEnd;
	std::vector<igIndex> cell(Component);
	for (int i = 0; i < CellNum; i++)
	{
		while (*left == ' ')left++;
		lineEnd = strchr(left, '\n');
		if (*left == '\r' || *left == '\n') {
			i--;
			left = lineEnd + 1;
			continue;
		}
		for (int j = 0; j < Component; j++) {
			left = mAtoi(left, cell[j]) + 1;
			cell[j]--;
			//std::cout << cell[j] << ' ';

		}
		//std::cout << '\n';
		Cells->AddTuple(cell.data());
		left = lineEnd + 1;
	}
	return left;
}
const char* iGameMESHReader::ReadCells(const char* left, int CellNum, iGameIdArray* Cells)
{
	//Cells->Resize(CellNum);
	//int Component = Cells->GetMaxInterval();
	//const char* lineEnd;
	//std::vector<igIndex> cell(Component);
	//for (int i = 0; i < CellNum; i++)
	//{
	//	lineEnd = strchr(left, '\n');
	//	if (lineEnd - left < 1) {
	//		left = lineEnd + 1;
	//		i--;
	//		continue;
	//	}
	//	int vh;
	//	for (int j = 0; j < Component; j++)
	//	{
	//		left = mAtoi(left, cell[j]) + 1;
	//		//cell[j] = vh;
	//		//left = strchr(left + 1, ' ') +1;
	//	}
	//	//cell[Component - 1] = mAtoi(left);
	//	//vh = mAtoi(left);
	//	//cell[Component - 1] = vh;
	//	Cells->AddCell(cell.data(), Component);
	//	left = lineEnd + 1;
	//}
	return left;
}
void iGameMESHReader::ParseBufferWithFileType()
{
	//const char* left = this->buffer->GetRawPointer();
	auto& left = this->IS;
	auto right = left + this->GetFileBuffer()->GetNumberOfValues() * this->GetFileBuffer()->GetDataTypeSize();

	iGameCellArray<iGameEdge>* Lines = iGameCellArray<iGameEdge>::New();
	iGameCellArray<iGameTriangle>* Triangles = iGameCellArray<iGameTriangle>::New();
	iGameCellArray<iGameQuad>* Quads = iGameCellArray<iGameQuad>::New();
	iGameCellArray<iGamePolygon>* Polygons = iGameCellArray<iGamePolygon>::New();
	iGameCellArray<iGameTetra>* Tetras = iGameCellArray<iGameTetra>::New();
	iGameCellArray<iGameHexahedron>* Hexahdrons = iGameCellArray<iGameHexahedron>::New();
	iGameCellArray<iGamePrism>* Prisms = iGameCellArray<iGamePrism>::New();
	iGameCellArray<iGamePyramid>* Pyramids = iGameCellArray<iGamePyramid>::New();
	iGameCellArray<iGamePolyhedron>* Polyhedrons = iGameCellArray<iGamePolyhedron>::New();


	while (left < right)
	{
		while (*left == ' ')left++;
		const char* lineEnd = strchr(left, '\n');
		if (!lineEnd) {
			lineEnd = right;
		}
		if (*left == '\r' || *left == '\n') {
			left = lineEnd + 1;
			continue;
		}
		const char* spacePos = strchr(left, ' ');
		if (!spacePos || spacePos > lineEnd) {
			spacePos = lineEnd;
		}
		std::string  name(left, spacePos);
		// 更新指针位置
		left = lineEnd + 1;
		//std::cout << name << std::endl;
		if (name == "Vertices" || name == "Vertices\r") {
			left = spacePos + 1;
			int VertexNum = mAtoi(left);
			left = strchr(left, '\n') + 1;
			left = ReadPoints(left, VertexNum);
		}
		else if (name == "Edges" || name == "Edges\r") {
			left = spacePos + 1;
			int EdgeNum = mAtoi(left);
			left = strchr(left, '\n') + 1;
			iGameIntArray* Edges = iGameIntArray::New();
			Edges->SetNumberOfComponents(2);
			left = ReadCells(left, EdgeNum, Edges);
			Lines->SetBuffer(Edges->GetRawPointer(), Edges->GetNumberOfValues(), EdgeNum);
		}
		else if (name == "Triangles" || name == "Triangles\r") {
			left = spacePos + 1;
			int FaceNum = mAtoi(left);
			left = strchr(left, '\n') + 1;
			iGameIntArray* Faces = iGameIntArray::New();
			Faces->SetNumberOfComponents(3);
			left = ReadCells(left, FaceNum, Faces);
			Triangles->SetBuffer(Faces->GetRawPointer(), Faces->GetNumberOfValues(), FaceNum);
		}
		else if (name == "Quadrilaterals" || name == "Quadrilaterals\r") {
			left = spacePos + 1;
			int FaceNum = mAtoi(left);
			left = strchr(left, '\n') + 1;
			iGameIntArray* Faces = iGameIntArray::New();
			Faces->SetNumberOfComponents(4);
			left = ReadCells(left, FaceNum, Faces);
			Quads->SetBuffer(Faces->GetRawPointer(), Faces->GetNumberOfValues(), FaceNum);
		}
		else if (name == "Tetrahedra" || name == "Tetrahedra\r") {
			left = spacePos + 1;
			int VolumeNum = mAtoi(left);
			left = strchr(left, '\n') + 1;
			iGameIntArray* Volumes = iGameIntArray::New();
			Volumes->SetNumberOfComponents(4);
			left = ReadCells(left, VolumeNum, Volumes);
			Tetras->SetBuffer(Volumes->GetRawPointer(), Volumes->GetNumberOfValues(), VolumeNum);
		}
		else if (name == "Hexahedra" || name == "Hexahedra\r") {
			left = spacePos + 1;
			int VolumeNum = mAtoi(left);
			left = strchr(left, '\n') + 1;
			iGameIntArray* Volumes = iGameIntArray::New();
			Volumes->SetNumberOfComponents(8);
			left = ReadCells(left, VolumeNum, Volumes);
			Hexahdrons->SetBuffer(Volumes->GetRawPointer(), Volumes->GetNumberOfValues(), VolumeNum);
		}
		else if (name == "Prisms" || name == "Prisms\r") {
			left = spacePos + 1;
			int VolumeNum = mAtoi(left);
			left = strchr(left, '\n') + 1;
			iGameIntArray* Volumes = iGameIntArray::New();
			Volumes->SetNumberOfComponents(6);
			left = ReadCells(left, VolumeNum, Volumes);
			Prisms->SetBuffer(Volumes->GetRawPointer(), Volumes->GetNumberOfValues(), VolumeNum);
		}
		else if (name == "Pyramids" || name == "Pyramids\r") {
			left = spacePos + 1;
			int VolumeNum = mAtoi(left);
			left = strchr(left, '\n') + 1;
			iGameIntArray* Volumes = iGameIntArray::New();
			Volumes->SetNumberOfComponents(5);
			left = ReadCells(left, VolumeNum, Volumes);
			Pyramids->SetBuffer(Volumes->GetRawPointer(), Volumes->GetNumberOfValues(), VolumeNum);
		}
		this->UpdateReadProgress();
	}

	DataSet->SetTriangles(Triangles);
	DataSet->SetQuads(Quads);
	DataSet->SetPolygons(Polygons);
	DataSet->SetTetras(Tetras);
	DataSet->SetHexahedrons(Hexahdrons);
	DataSet->SetPrisms(Prisms);
	DataSet->SetPyramids(Pyramids);
}
const void iGameMESHReader::WritePointsTobuffer()
{
	auto Points = DataSet->GetPoints();
	int VertexNum = DataSet->GetNumberOfPoints();
	std::string data = "Vertices\n" + std::to_string(VertexNum) + '\n';
	for (int k = 0; k < data.size(); k++) {
		buffer->AddValue(data[k]);
	}
	Point p;
	for (int i = 0; i < VertexNum; i++) {
		p = Points->GetPoint(i);
		for (int j = 0; j < 3; j++) {
			if (j)buffer->AddValue(' ');
			data = std::to_string(p[j]);
			for (int k = 0; k < data.size(); k++) {
				buffer->AddValue(data[k]);
			}
		}
		buffer->AddValue(' ');
		buffer->AddValue('-');
		buffer->AddValue('1');
		buffer->AddValue('\n');
	}
}
const void iGameMESHReader::WriteCellsTobuffer()
{
	std::string data;
	//auto Edges = DataSet->GetLines();
	//int EdgeNum = Edges->GetNumberOfCells();
	//data = "Triangles\n" + std::to_string(EdgeNum) + '\n';
	//for (int k = 0; k < data.size(); k++) {
	//	buffer->AddValue(data[k]);
	//}
	//for (int i = 0; i < EdgeNum; i++) {
	//	auto e = Edges->GetCell(i);
	//	for (int j = 0; j < 3; j++) {
	//		if (j)buffer->AddValue(' ');
	//		//mItoa(vhs[j] + 1, str, 10);
	//		data = std::to_string(e.v(j) + 1);
	//		for (int k = 0; k < data.size(); k++) {
	//			buffer->AddValue(data[k]);
	//		}
	//	}
	//	buffer->AddValue(' ');
	//	buffer->AddValue('1');
	//	buffer->AddValue('\n');
	//}

	auto Triangles = DataSet->GetTriangles();
	int TriangleNum = DataSet->GetNumberOfTriangles();
	if (TriangleNum) {
		data = "Triangles\n" + std::to_string(TriangleNum) + '\n';
		for (int k = 0; k < data.size(); k++) {
			buffer->AddValue(data[k]);
		}
	}
	for (int i = 0; i < TriangleNum; i++) {
		auto f = Triangles->GetCell(i);
		for (int j = 0; j < 3; j++) {
			if (j)buffer->AddValue(' ');
			data = std::to_string(f.v(j) + 1);
			for (int k = 0; k < data.size(); k++) {
				buffer->AddValue(data[k]);
			}
		}
		buffer->AddValue(' ');
		buffer->AddValue('1');
		buffer->AddValue('\n');
	}


	auto Quads = DataSet->GetQuads();
	int QuadNum = DataSet->GetNumberOfQuads();
	if (QuadNum) {
		data = "Quadrilaterals\n" + std::to_string(QuadNum) + '\n';
		for (int k = 0; k < data.size(); k++) {
			buffer->AddValue(data[k]);
		}
	}
	for (int i = 0; i < QuadNum; i++) {
		auto f = Quads->GetCell(i);
		for (int j = 0; j < 4; j++) {
			if (j)buffer->AddValue(' ');
			data = std::to_string(f.v(j) + 1);
			for (int k = 0; k < data.size(); k++) {
				buffer->AddValue(data[k]);
			}
		}
		buffer->AddValue(' ');
		buffer->AddValue('1');
		buffer->AddValue('\n');
	}

	auto Tetras = DataSet->GetTetras();
	int TetraNum = DataSet->GetNumberOfTetras();
	if (TetraNum) {
		data = "Tetrahedra\n" + std::to_string(TetraNum) + '\n';
		for (int k = 0; k < data.size(); k++) {
			buffer->AddValue(data[k]);
		}
	}
	for (int i = 0; i < TetraNum; i++) {
		auto volume = Tetras->GetCell(i);
		for (int j = 0; j < 4; j++) {
			if (j)buffer->AddValue(' ');
			data = std::to_string(volume.v(j) + 1);
			for (int k = 0; k < data.size(); k++) {
				buffer->AddValue(data[k]);
			}
		}
		buffer->AddValue(' ');
		buffer->AddValue('1');
		buffer->AddValue('\n');
	}

	auto Hexahedrons = DataSet->GetHexahedrons();
	int HexahedronNum = DataSet->GetNumberOfHexahedrons();
	if (HexahedronNum) {
		data = "Hexahedra\n" + std::to_string(HexahedronNum) + '\n';
		for (int k = 0; k < data.size(); k++) {
			buffer->AddValue(data[k]);
		}
	}
	for (int i = 0; i < HexahedronNum; i++) {
		auto volume = Hexahedrons->GetCell(i);
		for (int j = 0; j < 8; j++) {
			if (j)buffer->AddValue(' ');
			data = std::to_string(volume.v(j) + 1);
			for (int k = 0; k < data.size(); k++) {
				buffer->AddValue(data[k]);
			}
		}
		buffer->AddValue(' ');
		buffer->AddValue('1');
		buffer->AddValue('\n');
	}

	auto Prisms = DataSet->GetPrisms();
	int PrismNum = DataSet->GetNumberOfPrisms();
	if (PrismNum) {
		data = "Prisms\n" + std::to_string(PrismNum) + '\n';
		for (int k = 0; k < data.size(); k++) {
			buffer->AddValue(data[k]);
		}
	}
	for (int i = 0; i < PrismNum; i++) {
		auto volume = Prisms->GetCell(i);
		for (int j = 0; j < 6; j++) {
			if (j)buffer->AddValue(' ');
			data = std::to_string(volume.v(j) + 1);
			for (int k = 0; k < data.size(); k++) {
				buffer->AddValue(data[k]);
			}
		}
		buffer->AddValue(' ');
		buffer->AddValue('1');
		buffer->AddValue('\n');
	}

	auto Pyramids = DataSet->GetPyramids();
	int PyramidNum = DataSet->GetNumberOfPyramids();
	if (PyramidNum) {
		data = "Pyramids\n" + std::to_string(PyramidNum) + '\n';
		for (int k = 0; k < data.size(); k++) {
			buffer->AddValue(data[k]);
		}
	}
	for (int i = 0; i < PyramidNum; i++) {
		auto volume = Pyramids->GetCell(i);
		for (int j = 0; j < 5; j++) {
			if (j)buffer->AddValue(' ');
			data = std::to_string(volume.v(j) + 1);
			for (int k = 0; k < data.size(); k++) {
				buffer->AddValue(data[k]);
			}
		}
		buffer->AddValue(' ');
		buffer->AddValue('1');
		buffer->AddValue('\n');
	}
}

void iGameMESHReader::GenerateBufferWithFileType()
{
	delete buffer;
	buffer = iGameCharArray::New();
	std::string data = "MeshVersionFormatted 1\nDimension 3\n";
	for (int k = 0; k < data.size(); k++) {
		buffer->AddValue(data[k]);
	}
	WritePointsTobuffer();
	WriteCellsTobuffer();

}
IGAME_NAMESPACE_END
