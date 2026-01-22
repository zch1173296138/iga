#include "iGamePLYReader.h"
IGAME_NAMESPACE_BEGIN

iGamePLYReader::iGamePLYReader()
{

}
iGamePLYReader::~iGamePLYReader()
{

}

const char* iGamePLYReader::ReadPoints(const char* left, int VertexNum)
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
		lineEnd = strchr(left, '\n');
		left = lineEnd + 1;
		Points->AddPoint(p);
	}
	DataSet->SetPoints(Points);
	return left;
}
const char* iGamePLYReader::ReadFaces(const char* left, int FaceNum)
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
		left = lineEnd + 1;
		if (Component == 3) {
			Triangles->AddCell(vhs, Component);
		}
		else if (Component == 4) {
			Quads->AddCell(vhs, Component);
		}
		else if (Component > 4) {
			Polygons->AddCell(vhs, Component);
		}
	}
	DataSet->SetTriangles(Triangles);
	DataSet->SetQuads(Quads);
	DataSet->SetPolygons(Polygons);
	return left;
}
const char* iGamePLYReader::ReadEdges(const char* left, int num)
{
	return left;
}
void iGamePLYReader::ParseBufferWithFileType()
{
	int VertexNum = 0;
	int FaceNum = 0;
	int EdgeNum = 0;

	auto& left = this->IS;
	auto right = left + this->GetFileBuffer()->GetNumberOfValues() * this->GetFileBuffer()->GetDataTypeSize();

	while (left < right) {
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
		if (name == "element") {
			const char* nextSpacePos = strchr(spacePos + 1, ' ');
			name = std::string(spacePos + 1, nextSpacePos);
			if (name == "vertex") {
				VertexNum = mAtoi(nextSpacePos + 1);
			}
			else if (name == "face") {
				FaceNum = mAtoi(nextSpacePos + 1);
			}
			else if (name == "edge") {
				EdgeNum = mAtoi(nextSpacePos + 1);
			}
		}
		else if (name == "end_header" || name == "end_header\r") {
			left = ReadPoints(left, VertexNum);
			this->UpdateReadProgress();
			left = ReadFaces(left, FaceNum);
			this->UpdateReadProgress();
			left = ReadEdges(left, EdgeNum);
			this->UpdateReadProgress();
			break;
		}
	}


}
const void iGamePLYReader::WritePointsTobuffer()
{
	auto Points = DataSet->GetPoints();
	int VertexNum = DataSet->GetNumberOfPoints();

	Point p;
	std::string str;
	for (int i = 0; i < VertexNum; i++) {
		p = Points->GetPoint(i);
		for (int j = 0; j < 3; j++) {
			if (j)buffer->AddValue(' ');
			str = std::to_string(p[j]);
			for (int k = 0; k < str.size(); k++) {
				buffer->AddValue(str[k]);
			}
		}
		buffer->AddValue('\n');
	}
}
const void iGamePLYReader::WriteFacesTobuffer()
{
	auto Triangles = DataSet->GetTriangles();
	int TriangleNum = DataSet->GetNumberOfTriangles();
	for (int i = 0; i < TriangleNum; i++) {
		auto f = Triangles->GetCell(i);
		buffer->AddValue('3');
		for (int j = 0; j < 3; j++) {
			buffer->AddValue(' ');
			std::string data = std::to_string(f.v(j));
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
			std::string data = std::to_string(f.v(j));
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
			std::string data = std::to_string(f.v(j));
			for (int k = 0; k < data.size(); k++) {
				buffer->AddValue(data[k]);
			}
		}
		buffer->AddValue('\n');
	}
}
void iGamePLYReader::GenerateBufferWithFileType()
{
	delete buffer;
	buffer = iGameCharArray::New();
	std::string data = "ply\nformat ascii 1.0 \ncomment made by iGame Lab\nelement vertex ";
	data += std::to_string(DataSet->GetNumberOfPoints());
	data += "\nproperty float x\nproperty float y\nproperty float z\nelement face ";
	data += std::to_string(DataSet->GetNumberOfFaces());
	data += "\nproperty list uchar int vertex_index\nend_header\n";
	for (int k = 0; k < data.size(); k++) {
		buffer->AddValue(data[k]);
	}
	WritePointsTobuffer();
	WriteFacesTobuffer();
}


IGAME_NAMESPACE_END
