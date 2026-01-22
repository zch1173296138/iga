#include "iGameOBJReader.h"


IGAME_NAMESPACE_BEGIN

iGameOBJReader::iGameOBJReader()
{

}
iGameOBJReader::~iGameOBJReader()
{

}

const char* iGameOBJReader::ReadPoints(const char* left, int num, iGameFloatArray* data)
{


	return left;
}
const char* iGameOBJReader::ReadFaces(const char* left, int num, iGameIntArray* data)
{
	return left;

}

void iGameOBJReader::ParseBufferWithFileType()
{
	int VertexNum = 0;
	int FaceNum = 0;



	const char* left = this->GetFileBuffer()->GetRawPointer();
	const char* right = left + this->GetFileBuffer()->GetNumberOfValues() * this->GetFileBuffer()->GetDataTypeSize();

	std::vector<int>tmp;
	std::string fileStr(left);
	const std::string targetString = "\nf ";
	//clock_t time1 = clock();
	int idx = fileStr.find(targetString);
	//clock_t time2 = clock();
	fileStr.clear();
	//std::cout << time2 - time1 << "ms\n";
	//auto face_pos = std::search(left, right, targetString.begin(), targetString.end());
	const char* v_begin = left;
	const char* v_end = v_begin + idx;
	const char* f_begin = v_end + 1;
	const char* f_end = right;

	double progress_1 = 0.0;
	double progress_2 = 0.0;
	iGame::iGameThreadPool* tp = iGame::iGameThreadPool::Instance();

	auto result1 = tp->Commit([&]()->void {
		clock_t time1_1 = clock();
		int VertexNum = 0;
		iGamePoints* Points = iGamePoints::New();
		while (v_begin < v_end) {
			// 查找行结束位置
			const char* lineEnd = strchr(v_begin, '\n');
			if (!lineEnd) {
				lineEnd = v_end;
			}
			std::string line(v_begin, lineEnd);
			// 更新指针位置		
			if (line.size() < 1) {
				v_begin = lineEnd + 1;
				continue;
			}
			if (line[0] == 'v' && line[1] == ' ') {
				double data[3] = { 0,0,0 };
				const char* data_st;
				data_st = v_begin + 2;
				for (int i = 0; i < 3; i++) {
					data_st = mAtof(data_st, data[i]) + 1;
				}
				Points->AddPoint(data);
				VertexNum++;
			}
			v_begin = lineEnd + 1;
			progress_1 = 1.0 * (v_begin - left) / (v_end - left);
			//progress_1 < progress_2 ? this->UpdateProgress(progress_1) : this->UpdateProgress(progress_2);
		}
		DataSet->SetPoints(Points);
		clock_t time1_2 = clock();
		//std::cout << "Points " << time1_2 - time1_1 << "ms\n";
		//std::cout << VertexNum << std::endl;
		});

	auto result2 = tp->Commit([&]()->void {
		clock_t time1_1 = clock();
		iGameCellArray<iGameTriangle>* Triangles = iGameCellArray<iGameTriangle>::New();
		iGameCellArray<iGameQuad>* Quads = iGameCellArray<iGameQuad>::New();
		iGameCellArray<iGamePolygon>* Polygons = iGameCellArray<iGamePolygon>::New();


		int FaceNum = 0;
		int vhs[64] = { 0 };
		while (f_begin < f_end) {
			// 查找行结束位置
			const char* lineEnd = strchr(f_begin, '\n');
			if (!lineEnd) {
				lineEnd = f_end;
			}
			std::string line(f_begin, lineEnd);
			// 更新指针位置
			if (line.size() < 1) {
				f_begin = lineEnd + 1;
				continue;
			}
			const char* data_st;
			if (line[0] == 'f' && line[1] == ' ') {
				int vh;
				data_st = f_begin + 2;
				int size = 0;
				while (data_st < lineEnd && *data_st != '\r') {
					data_st = mAtoi(data_st, vh);
					if (*data_st != ' ') {
						data_st = strchr(data_st, ' ');
					}
					vhs[size++] = vh - 1;
					if (!data_st) {
						data_st = f_end;
					}
					data_st++;
				}
				if (size == 3) {
					Triangles->AddCell(vhs, size);
				}
				else if (size == 4) {
					Quads->AddCell(vhs, size);
				}
				else if (size > 4) {
					Polygons->AddCell(vhs, size);
				}
				FaceNum++;
			}
			f_begin = lineEnd + 1;
			progress_2 = 1.0 * (f_begin - v_end) / (f_end - v_end);
			//progress_1 < progress_2 ? this->UpdateProgress(progress_1) : this->UpdateProgress(progress_2);
		}
		DataSet->SetTriangles(Triangles);
		DataSet->SetQuads(Quads);
		DataSet->SetPolygons(Polygons);
		clock_t time1_2 = clock();

		//std::cout << "Faces " << time1_2 - time1_1 << "ms\n";
		});
	result1.wait();
	result2.wait();

}

//char* mItoa(int value, char* str, int radix)
//{
//	int sign = 0;
//	char ps[32];
//	memset(ps, 0, 32);
//	int i = 0;
//	if (value < 0)
//	{
//		sign = -1;
//		value = -value;
//	}
//	do
//	{
//		if (value % radix > 9)
//			ps[i] = value % radix + '0' + 7;
//		else
//			ps[i] = value % radix + '0';
//		i++;
//	} while ((value /= radix) > 0);
//	if (sign < 0)
//		ps[i] = '-';
//	else
//		i--;
//	for (int j = i; j >= 0; j--)
//	{
//		str[i - j] = ps[j];
//	}
//	return str;
//}
//char* mFtoa(double number, char* buf, int ndigit)
//{
//	long int_part;
//	double float_part;
//	char str_int[32];
//	char str_float[32];
//	memset(str_int, 0, 32);
//	memset(str_float, 0, 32);
//	int_part = (long)number;
//	float_part = number - int_part;
//	// 整数部分处理   
//	mItoa(int_part, str_int, 10);
//	// 小数部分处理   
//	if (ndigit > 0)
//	{
//		float_part = fabs(pow(10, ndigit) * float_part);
//		mItoa((long)float_part, str_float, 10);
//	}
//	int i = strlen(str_int);
//	str_int[i] = '.';
//	strcat(str_int, str_float);
//	strcpy(buf, str_int);
//
//	return buf;
//}
const void iGameOBJReader::WritePointsTobuffer()
{
	auto Points = DataSet->GetPoints();
	int VertexNum = Points->GetNumberOfPoints();
	std::string data;
	Point p;
	for (int i = 0; i < VertexNum; i++) {
		p = Points->GetPoint(i);
		buffer->AddValue('v');
		for (int j = 0; j < 3; j++) {
			buffer->AddValue(' ');
			data = std::to_string(p[j]);
			for (int k = 0; k < data.size(); k++) {
				buffer->AddValue(data[k]);
			}
		}
		buffer->AddValue('\n');
	}
}
const void iGameOBJReader::WriteCellsTobuffer()
{
	auto Triangles = DataSet->GetTriangles();
	int TriangleNum = DataSet->GetNumberOfTriangles();
	for (int i = 0; i < TriangleNum; i++) {
		auto f = Triangles->GetCell(i);
		buffer->AddValue('f');
		for (int j = 0; j < 3; j++) {
			buffer->AddValue(' ');
			std::string data = std::to_string(f.v(j) + 1);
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
		buffer->AddValue('f');
		for (int j = 0; j < 4; j++) {
			buffer->AddValue(' ');
			std::string data = std::to_string(f.v(j) + 1);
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
		buffer->AddValue('f');
		for (int j = 0; j < fn; j++) {
			buffer->AddValue(' ');
			std::string data = std::to_string(f.v(j) + 1);
			for (int k = 0; k < data.size(); k++) {
				buffer->AddValue(data[k]);
			}
		}
		buffer->AddValue('\n');
	}
}
void iGameOBJReader::GenerateBufferWithFileType()
{
	delete buffer;
	buffer = iGameCharArray::New();
	WritePointsTobuffer();
	WriteCellsTobuffer();
}
IGAME_NAMESPACE_END
