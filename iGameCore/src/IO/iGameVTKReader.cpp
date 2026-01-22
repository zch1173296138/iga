#include "iGameVTKReader.h"
IGAME_NAMESPACE_BEGIN

iGameVTKReader::iGameVTKReader()
{

}
iGameVTKReader::~iGameVTKReader()
{

}
int iGameVTKReader::ReadAsciiCells(int CellNum, iGameIntArray* Cells)
{
	if (!Cells)Cells = iGameIntArray::New();
	int component, i, j;
	int x;
	for (i = 0; i < CellNum; i++) {
		if (!this->Read(&component)) {
			igError("Cell id error!");
			return 0;
		}
		Cells->AddValue(component);
		for (j = 0; j < component; j++) {
			if (!this->Read(&x)) {
				igError("Cell id error!");
				return 0;
			}
			Cells->AddValue(x);
		}
	}
	this->UpdateReadProgress();
	return 1;
}
int iGameVTKReader::ReadBinaryCells(int CellNum, iGameDataArray*& CellsId, iGameDataArray*& CellsConnect)
{
	int offsetsSize{ 0 };
	int connSize{ 0 };
	char buffer[256];

	if (!(this->Read(&offsetsSize) && this->Read(&connSize))) {
		igError("Error while reading cell array header.");
		return 0;
	}
	if (offsetsSize < 1) {
		return 1;
	}

	if (!this->ReadString(buffer) || // "offsets"
		(strcmp(this->LowerCase(buffer, 256), "offsets") != 0) || !this->ReadString(buffer)) {// datatype
		igError("Error reading cell array offset header.");
		return 0;
	}

	this->LowerCase(buffer, 256);

	CellsId = this->ReadArray(buffer, offsetsSize, 1);
	//for (int i = 0; i < offsets->GetNumberOfValues(); i++) {
	//	std::cout << offsets->GetValue(i) << '\n';
	//}
	if (!CellsId)
	{
		igError("Error reading cell array offset data.");
		return 0;
	}

	if (!this->ReadString(buffer) || // "connectivity"
		(strcmp(this->LowerCase(buffer, 256), "connectivity") != 0) ||
		!this->ReadString(buffer)) // datatype
	{
		igError("Error reading cell array connectivity header.");
		return 0;
	}

	this->LowerCase(buffer, 256);

	CellsConnect = this->ReadArray(buffer, connSize, 1);
	//for (int i = 0; i < conn->GetNumberOfValues(); i++) {
	//	std::cout << conn->GetValue(i) << '\n';
	//}
	if (!CellsConnect)
	{
		igError("Error reading cell array connectivity data.");
		return 0;
	}
	this->UpdateReadProgress();
	return 1;
}


void iGameVTKReader::ParseBufferWithFileType()
{
	int i, PointsNum = 0, CellsNum = 0;
	char line[256];
	int npts, size = 0, ncells = 0;
	int piece = 0, numPieces = 0, skip1 = 0, read2 = 0, skip3 = 0, tmp = 0;
	/*iGameCellArray* cells = nullptr;*/
	iGameIntArray* Types = nullptr;
	iGameIntArray* Cells = nullptr;
	iGameDataArray* CellsId = nullptr;
	iGameDataArray* CellsConnect = nullptr;
	ReadHeader();
	// Read unstructured grid specific stuff
	//
	if (!this->ReadString(line)) {
		igError("Data file ends prematurely!");
		return;
	}
	if (!strncmp(this->LowerCase(line), "dataset", 7)) {
		// Make sure we're reading right type of geometry
		//
		if (!this->ReadString(line)) {
			igError("Data file ends prematurely!");
			return;
		}
		if (strncmp(this->LowerCase(line), "unstructured_grid", 17) != 0) {
			igError("Cannot read dataset type: " << line);
			return;
		}
		while (true) {
			if (!this->ReadString(line)) {
				break;
			}
			if (line[0] == '\0') {
				continue;
			}
			else if (!strncmp(this->LowerCase(line), "field", 5)) {
				this->ReadFieldData();
			}
			else if (!strncmp(line, "points", 6)) {
				if (!this->Read(&PointsNum)) {
					igError("Cannot read number of points!");
					return;
				}
				iGame::iGamePoints* points = iGame::iGamePoints::New();
				if (!this->ReadPointCoordinates(points, PointsNum)) {
					return;
				}
				this->DataSet->SetPoints(points);
			}
			else if (!strncmp(line, "cells", 5)) {
				if (this->FileType == IGAME_BINARY) {
					this->ReadBinaryCells(ncells, CellsId, CellsConnect);
					// Update the dataset
					if (Types) {
						this->TransferVtkCellToiGameCell(((iGameLongLongArray*)CellsId)->GetRawPointer(), ((iGameLongLongArray*)CellsConnect)->GetRawPointer(), Types);
					}
				}
				else {// ascii
					Cells = iGame::iGameIntArray::New();
					if (!(this->Read(&ncells) && this->Read(&size))) {
						igError("Cannot read cells!");
						return;
					}
					this->ReadAsciiCells(ncells, Cells);
					// Update the dataset
					if (Types) {
						this->TransferVtkCellToiGameCell(Cells, Types);
					}
				}
			}
			else if (!strncmp(line, "cell_types", 10)) {
				if (!this->Read(&ncells)) {
					igError("Cannot read cell types!");
					return;
				}
				Types = (iGameIntArray*)this->ReadArray("int", ncells, 1);
				// allocate array for piece cell types
				if (this->FileType == IGAME_BINARY) {
					iGameByteSwap::Swap4BERange(Types, read2);
					// Update the dataset
					if (CellsId && CellsConnect ) {
						//由于输入的cellsid的datatype不一定是int，需要转换，这里需要调整
						this->TransferVtkCellToiGameCell(((iGameLongLongArray*)CellsId)->GetRawPointer(), ((iGameLongLongArray*)CellsConnect)->GetRawPointer(), Types);
					}
				}
				else {// ascii
					// Update the dataset
					if (Cells ) {
						this->TransferVtkCellToiGameCell(Cells, Types);
					}
				}
			}
			else if (!strncmp(line, "cell_data", 9)) {
				if (!this->Read(&CellsNum)) {
					igError("Cannot read cell data!");
					return;
				}
				if (ncells != CellsNum) {
					igError("Number of cells don't match!");
					return;
				}
				this->ReadCellData(this->DataSet, ncells);
				break; // out of this loop
			}

			else if (!strncmp(line, "point_data", 10)) {
				if (!this->Read(&npts)) {
					igError("Cannot read point data!");
					return;
				}
				if (npts != PointsNum) {
					igError("Number of points don't match!");
					return;
				}
				this->ReadPointData(this->DataSet, npts);
				break; // out of this loop
			}
			else {
				//igDebug("Unrecognized keyword: " << line);
				//return;
			}
		}
	}
	else if (!strncmp(line, "point_data", 10)) {
		igDebug("No geometry defined in data file!");
		if (!this->Read(&PointsNum)) {
			igError("Cannot read point data!");
			return;
		}
		this->ReadPointData(this->DataSet, PointsNum);
	}
	else {
		igError("Unrecognized keyword: " << line);
	}
	delete Cells;
	delete Types;
	delete CellsId;
	delete CellsConnect;
	this->UpdateProgress(1.0);
	igDebug("Read " << this->DataSet->GetNumberOfPoints() << " points,"
		<< this->DataSet->GetNumberOfCells() << " cells.\n");
	return;

}

const void iGameVTKReader::WritePointsToBuffer()
{
	auto Points = DataSet->GetPoints();
	int VertexNum = Points->GetNumberOfPoints();
	std::string data = "POINTS " + std::to_string(VertexNum) + " float\n";
	for (int k = 0; k < data.size(); k++) {
		buffer->AddValue(data[k]);
	}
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
const void iGameVTKReader::WriteCellsToBuffer()
{
	int CellNum = DataSet->GetNumberOfCells();
	iGameUnsignedIntArray* CellsType = iGameUnsignedIntArray::New();
	CellsType->Resize(CellNum);
	std::string data = "CELLS " + std::to_string(CellNum) + ' ';
	//临时的
	data += std::to_string(CellNum * 4) + '\n';
	for (int k = 0; k < data.size(); k++) {
		buffer->AddValue(data[k]);
	}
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
		CellsType->AddValue(VTKTYPE::TRIANGLE);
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
		CellsType->AddValue(VTKTYPE::QUAD);
	}
	auto Polygons = DataSet->GetPolygons();
	int PolygonNum = DataSet->GetNumberOfPolygons();
	for (int i = 0; i < PolygonNum; i++) {
		auto f = Polygons->GetCell(i);
		auto fn = f.GetVertNum();
		data = std::to_string(fn);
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
		CellsType->AddValue(VTKTYPE::POLYGON);
	}
	auto Tetras = DataSet->GetTetras();
	int TetraNum = DataSet->GetNumberOfTetras();
	for (int i = 0; i < TetraNum; i++) {
		auto f = Tetras->GetCell(i);
		buffer->AddValue('4');
		for (int j = 0; j < 4; j++) {
			buffer->AddValue(' ');
			data = std::to_string(f.v(j));
			for (int k = 0; k < data.size(); k++) {
				buffer->AddValue(data[k]);
			}
		}
		buffer->AddValue('\n');
		CellsType->AddValue(VTKTYPE::TETRA);
	}
	auto Hexahedrons = DataSet->GetHexahedrons();
	int HexahedronNum = DataSet->GetNumberOfHexahedrons();
	for (int i = 0; i < HexahedronNum; i++) {
		auto f = Hexahedrons->GetCell(i);
		buffer->AddValue('8');
		for (int j = 0; j < 8; j++) {
			buffer->AddValue(' ');
			data = std::to_string(f.v(j));
			for (int k = 0; k < data.size(); k++) {
				buffer->AddValue(data[k]);
			}
		}
		buffer->AddValue('\n');
		CellsType->AddValue(VTKTYPE::HEXAHEDRON);
	}
	auto Prisms = DataSet->GetPrisms();
	int PrismNum = DataSet->GetNumberOfPrisms();
	for (int i = 0; i < PrismNum; i++) {
		auto f = Prisms->GetCell(i);
		buffer->AddValue('6');
		for (int j = 0; j < 6; j++) {
			buffer->AddValue(' ');
			data = std::to_string(f.v(j));
			for (int k = 0; k < data.size(); k++) {
				buffer->AddValue(data[k]);
			}
		}
		buffer->AddValue('\n');
		CellsType->AddValue(VTKTYPE::WEDGE);
	}
	auto Pyramids = DataSet->GetPyramids();
	int PyramidNum = DataSet->GetNumberOfPyramids();
	for (int i = 0; i < PyramidNum; i++) {
		auto f = Pyramids->GetCell(i);
		buffer->AddValue('5');
		for (int j = 0; j < 5; j++) {
			buffer->AddValue(' ');
			data = std::to_string(f.v(j));
			for (int k = 0; k < data.size(); k++) {
				buffer->AddValue(data[k]);
			}
		}
		buffer->AddValue('\n');
		CellsType->AddValue(VTKTYPE::WEDGE);
	}
	WriteCellsTypeToBuffer(CellsType);
}
const void iGameVTKReader::WriteCellsTypeToBuffer(iGameUnsignedIntArray* CellsType)
{
	int CellNum = CellsType->GetNumberOfTuples();
	std::string data = "CELL_TYPES " + std::to_string(CellNum) + '\n';
	for (int k = 0; k < data.size(); k++) {
		buffer->AddValue(data[k]);
	}
	for (int i = 0; i < CellNum; i++) {
		data = std::to_string(CellsType->GetValue(i));
		for (int k = 0; k < data.size(); k++) {
			buffer->AddValue(data[k]);
		}
		buffer->AddValue('\n');
	}
}
const void iGameVTKReader::WritePointsAttributesToBuffer()
{
	auto PointData = DataSet->GetPointData();
	if (PointData == nullptr)return;
	int VertexNum = DataSet->GetNumberOfPoints();
	std::string data = "POINT_DATA " + std::to_string(VertexNum) + "\n";
	for (int k = 0; k < data.size(); k++) {
		buffer->AddValue(data[k]);
	}
	int scalarNum = PointData->GetAllScalars().size();
	for (int i = 0; i < scalarNum; i++) {
		auto scalar = iGameFloatArray::SafeDownCast(PointData->GetScalars(i));
		data = "SCALARS " + scalar->GetName() + " float " + std::to_string(scalar->GetNumberOfComponents()) + "\nLOOKUP_TABLE default\n";
		for (int k = 0; k < data.size(); k++) {
			buffer->AddValue(data[k]);
		}
		WriteDataArrayToBuffer(scalar);
	}

	int vectorNum = PointData->GetAllVectors().size();
	for (int i = 0; i < vectorNum; i++) {
		auto vector = iGameFloatArray::SafeDownCast(PointData->GetVectors(i));
		data = "VECTORS " + vector->GetName() + " float\n";
		for (int k = 0; k < data.size(); k++) {
			buffer->AddValue(data[k]);
		}
		WriteDataArrayToBuffer(vector);
	}

	int tensorNum = PointData->GetAllTensors().size();
	for (int i = 0; i < tensorNum; i++) {
		auto tensor = iGameFloatArray::SafeDownCast(PointData->GetTensors(i));
		data = "TENSORS " + tensor->GetName() + " float\n";
		for (int k = 0; k < data.size(); k++) {
			buffer->AddValue(data[k]);
		}
		WriteDataArrayToBuffer(tensor);
	}

	return;
}
const void iGameVTKReader::WriteCellsAttributesToBuffer()
{
	/*int CellNum = mesh->GetNumberOfFaces();
	std::string data = "CELL_DATA ";
	data += std::to_string(CellNum);
	data += '\n';
	for (int k = 0; k < data.size(); k++) {
		buffer->AddValue(data[k]);
	}

	auto scalar = iGameFloatArray::SafeDownCast(mesh->GetCellAttributes()->GetScalars());
	if (scalar != nullptr) {
		data = "SCALARS ";
		data += scalar->GetName();
		data += " float ";
		data += std::to_string(scalar->GetNumberOfComponents());
		data += "\nLOOKUP_TABLE default\n";
		for (int k = 0; k < data.size(); k++) {
			buffer->AddValue(data[k]);
		}
		WriteDataArrayToBuffer(scalar);
	}

	auto vector = iGameFloatArray::SafeDownCast(mesh->GetCellAttributes()->GetVectors());
	if (vector != nullptr) {
		data = "VECTORS ";
		data += scalar->GetName();
		data += " float\n";
		for (int k = 0; k < data.size(); k++) {
			buffer->AddValue(data[k]);
		}
		WriteDataArrayToBuffer(vector);
	}*/

}
const void iGameVTKReader::WriteDataArrayToBuffer(iGameFloatArray* data)
{
	int Num = data->GetNumberOfTuples();
	int Component = data->GetNumberOfComponents();
	//这边先全都默认为float
	float values[16];
	std::string str;
	for (int i = 0; i < Num; i++) {
		data->GetTupleF(i, values);
		for (int j = 0; j < Component; j++) {
			if (j)buffer->AddValue(' ');
			str = std::to_string(values[j]);
			for (int k = 0; k < str.size(); k++) {
				buffer->AddValue(str[k]);
			}
		}
		buffer->AddValue('\n');
	}
}
void iGameVTKReader::GenerateBufferWithFileType()
{
	delete buffer;
	buffer = iGameCharArray::New();
	std::string data = "# vtk DataFile Version 3.0\nGenerated by iGameMeshLab\nASCII\nDATASET UNSTRUCTURED_GRID\n";
	for (int k = 0; k < data.size(); k++) {
		buffer->AddValue(data[k]);
	}
	WritePointsToBuffer();
	WriteCellsToBuffer();
	WritePointsAttributesToBuffer();
	WriteCellsAttributesToBuffer();

}

IGAME_NAMESPACE_END
