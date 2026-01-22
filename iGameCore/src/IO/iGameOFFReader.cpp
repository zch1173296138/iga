#include "iGameOFFReader.h"
IGAME_NAMESPACE_BEGIN

iGameOFFReader::iGameOFFReader()
{

}
iGameOFFReader::~iGameOFFReader()
{

}
const char* iGameOFFReader::ReadNums(const char* left, int& VertexNum, int& FaceNum, int& LineNum)
{
	const char* lineEnd = strchr(left, '\n') + 1;
	while (*left == ' ')left++;
	left = mAtoi(left, VertexNum) + 1;
	while (*left == ' ')left++;
	left = mAtoi(left, FaceNum) + 1;
	while (*left == ' ')left++;
	left = mAtoi(left, LineNum) + 1;
	return lineEnd;
}

const char* iGameOFFReader::ReadPoints(const char* left, int VertexNum)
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
const char* iGameOFFReader::ReadFaces(const char* left, int FaceNum)
{
	iGameCellArray<iGameTriangle>* Triangles = iGameCellArray<iGameTriangle>::New();
	iGameCellArray<iGameQuad>* Quads = iGameCellArray<iGameQuad>::New();
	iGameCellArray<iGamePolygon>* Polygons = iGameCellArray<iGamePolygon>::New();
	const char* lineEnd;
	int vhs[16] = { 0 };
	for (int i = 0; i < FaceNum; i++)
	{
		while (*left == ' ')left++;
		lineEnd = strchr(left, '\n');
		if (*left == '\r' || *left == '\n') {
			i--;
			left = lineEnd + 1;
			continue;
		}
		int Component;
		left = mAtoi(left, Component) + 1;
		for (int j = 0; j < Component; j++) {
			left = mAtoi(left, vhs[j]) + 1;
		}
		if (Component == 3) {
			Triangles->AddCell(vhs, Component);
		}
		else if (Component == 4) {
			Quads->AddCell(vhs, Component);
		}
		else if (Component > 4) {
			Polygons->AddCell(vhs, Component);
		}
		left = lineEnd + 1;
	}
	DataSet->SetTriangles(Triangles);
	DataSet->SetQuads(Quads);
	DataSet->SetPolygons(Polygons);
	return left;
}
const char* iGameOFFReader::ReadLines(const char* left, int LineNum, iGameIntArray* Lines)
{
	return left;
}


void iGameOFFReader::ParseBufferWithFileType()
{
	int VertexNum = 0;
	int FaceNum = 0;
	int LineNum = 0;
	auto& left = this->IS;
	const char* right = left + this->GetFileBuffer()->GetNumberOfValues() * this->GetFileBuffer()->GetDataTypeSize();

	iGameIntArray* Lines = iGameIntArray::New();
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
		std::string line(left, lineEnd);
		// 更新指针位置
		left = lineEnd + 1;
		if (line == "OFF" || line == "OFF\r") {
			left = ReadNums(left, VertexNum, FaceNum, LineNum);
			this->UpdateReadProgress();
			left = ReadPoints(left, VertexNum);
			this->UpdateReadProgress();
			left = ReadFaces(left, FaceNum);
			this->UpdateReadProgress();
			left = ReadLines(left, LineNum, Lines);
			this->UpdateReadProgress();
			break;
		}
	}
}
const void iGameOFFReader::WritePointsTobuffer()
{
	std::string data;
	auto Points = DataSet->GetPoints();
	int VertexNum = DataSet->GetNumberOfPoints();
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
		buffer->AddValue('\n');
	}
}
const void iGameOFFReader::WriteCellsTobuffer()
{
	std::string data;
	auto Triangles = DataSet->GetTriangles();
	int TriangleNum = DataSet->GetNumberOfTriangles();
	for (int i = 0; i < TriangleNum; i++) {
		auto f = Triangles->GetCell(i);
		buffer->AddValue('3');
		for (int j = 0; j < 3; j++) {
			buffer->AddValue(' ');
			data = std::to_string(f.v(j));
			for (int k = 0; k < data.size(); k++) {
				buffer->AddValue(data[k]);
			}
		}
		buffer->AddValue('\n');
	}

	auto Quads = DataSet->GetQuads();
	int QuadNum = DataSet->GetNumberOfQuads();
	for (int i = 0; i < QuadNum; i++) {
		auto f = Quads->GetCell(i);
		buffer->AddValue('4');
		for (int j = 0; j < 4; j++) {
			buffer->AddValue(' ');
			data = std::to_string(f.v(j));
			for (int k = 0; k < data.size(); k++) {
				buffer->AddValue(data[k]);
			}
		}
		buffer->AddValue('\n');
	}

	auto Polygons = DataSet->GetPolygons();
	int PolygonNum = DataSet->GetNumberOfPolygons();
	for (int i = 0; i < PolygonNum; i++) {
		auto f = Polygons->GetCell(i);
		auto fn = f.GetVertNum();
		std::string data = std::to_string(fn);
		for (int k = 0; k < data.size(); k++) {
			buffer->AddValue(data[k]);
		}
		for (int j = 0; j < fn; j++) {
			buffer->AddValue(' ');
			data = std::to_string(f.v(j));
			for (int k = 0; k < data.size(); k++) {
				buffer->AddValue(data[k]);
			}
		}
		buffer->AddValue('\n');
	}
}
void iGameOFFReader::GenerateBufferWithFileType()
{

	delete buffer;
	buffer = iGameCharArray::New();
	int VertexNum = DataSet->GetNumberOfPoints();
	int FaceNum = DataSet->GetNumberOfFaces();
	int EdgeNum = 0;
	std::string data = "OFF\n" + std::to_string(VertexNum) + ' '
		+ std::to_string(FaceNum) + ' '
		+ std::to_string(EdgeNum) + '\n';
	for (int k = 0; k < data.size(); k++) {
		buffer->AddValue(data[k]);
	}

	WritePointsTobuffer();
	WriteCellsTobuffer();
}
IGAME_NAMESPACE_END
