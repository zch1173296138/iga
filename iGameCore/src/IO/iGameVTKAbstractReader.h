#ifndef iGameVTKAbstractReader_h
#define iGameVTKAbstractReader_h
#include "iGameFileReader.h"

#define POINT_TYPE 1
#define CELL_TYPE 2
IGAME_NAMESPACE_BEGIN

class iGameVTKAbstractReader :public iGameFileReader {
	iGameDefineNewObjectMacro(iGameVTKAbstractReader, iGameFileReader);

public:
	~iGameVTKAbstractReader();
	virtual void ParseBufferWithFileType() = 0;
	virtual void GenerateBufferWithFileType() = 0;

	enum VTKTYPE {
		T0,
		VERTEX = 1,
		POLYVERTEX = 2,
		LINE = 3,
		POLYLINE = 4,
		TRIANGLE = 5,
		TRIANGLESTRIP = 6,
		POLYGON = 7,
		PIXEL = 8,
		QUAD = 9,
		TETRA = 10,
		VOXEL = 11,
		HEXAHEDRON = 12,
		WEDGE = 13,
		PYRAMID = 14,
		PENTAGONAL_PRISM = 15,
		HEXAGONAL_PRISM = 16,
		T17,
		T18,
		T19,
		T20,
		QUADRATIC_EDGE = 21,
		QUADRATIC_TRIANGLE = 22,
		QUADRATIC_QUAD = 23,
		QUADRATIC_TETRA = 24,
		QUADRATIC_HEXAHEDRON = 25,
		QUADRATIC_WEDGE = 26,
		QUADRATIC_PYRAMID = 27,
		BIQUADRATIC_QUAD = 28,
		TRIQUADRATIC_HEXAHEDRON = 29,
		QUADRATIC_LINEAR_QUAD = 30,
		QUADRATIC_LINEAR_WEDGE = 31,
		BIQUADRATIC_QUADRATIC_WEDGE = 32,
		BIQUADRATIC_QUADRATIC_HEXAHEDRON = 33,
		BIQUADRATIC_TRIANGLE = 34,
		CUBIC_LINE = 35,
		QUADRATIC_POLYGON = 36,
		TRIQUADRATIC_PYRAMID = 37,
	};

	const int vtkLegacyReaderMajorVersion = 5;
	const int vtkLegacyReaderMinorVersion = 1;
	int ReadHeader();
	int ReadPointCoordinates(iGamePoints* ps, int numPts);

	const void TransferVtkCellToiGameCell(iGameIntArray*, iGameIntArray*);
	template<class T>
	void TransferVtkCellToiGameCell(T*, T*, iGameIntArray* VtkCellsType);
	int ReadPointData(iGameDataSet* ds, int numPts);
	int ReadCellData(iGameDataSet* ds, int numCells);

	int ReadFieldData();
	int ReadScalarData(int num);
	int ReadVectorData(int num);
	int ReadNormalData(int num);
	int ReadTensorData(int num, int numComp = 9);
	int ReadCoScalarData(int num);
	int ReadLutData();
	int ReadTCoordsData(int num);
	int ReadGlobalIds(int num);
	int ReadPedigreeIds(int num);
	int ReadEdgeFlags(int num);



protected:
	iGameVTKAbstractReader();
	int FileVersion;
	int FileMajorVersion;
	int FileMinorVersion;
	char* Header;
	int DataType = POINT_TYPE;
};
template<class T>
void iGameVTKAbstractReader::TransferVtkCellToiGameCell(T* CellsID, T* CellsConnect, iGameIntArray* VtkCellsType)
{
	iGameCellArray<iGameEdge>* Lines = iGameCellArray<iGameEdge>::New();
	iGameCellArray<iGameTriangle>* Triangles = iGameCellArray<iGameTriangle>::New();
	iGameCellArray<iGameQuad>* Quads = iGameCellArray<iGameQuad>::New();
	iGameCellArray<iGamePolygon>* Polygons = iGameCellArray<iGamePolygon>::New();
	iGameCellArray<iGameTetra>* Tetras = iGameCellArray<iGameTetra>::New();
	iGameCellArray<iGameHexahedron>* Hexahdrons = iGameCellArray<iGameHexahedron>::New();
	iGameCellArray<iGamePrism>* Prisms = iGameCellArray<iGamePrism>::New();
	iGameCellArray<iGamePyramid>* Pyramids = iGameCellArray<iGamePyramid>::New();
	int CellNum = VtkCellsType->GetNumberOfTuples();
	int index = 0;
	int size = 0;
	int vhs[64];
	for (int i = 0; i < CellNum; i++) {
		index = CellsID[i];
		size = CellsID[i + 1] - index;
		T* tmpvhs = CellsConnect + index;
		for (int j = 0; j < size; j++) {
			vhs[j] = tmpvhs[j];
		}
		VTKTYPE type = (VTKTYPE)VtkCellsType->GetValue(i);
		switch (type)
		{
		case iGame::iGameVTKAbstractReader::T0:
			break;
		case iGame::iGameVTKAbstractReader::VERTEX:
			break;
		case iGame::iGameVTKAbstractReader::POLYVERTEX:
			break;
		case iGame::iGameVTKAbstractReader::LINE:
			assert(size == 2);
			Lines->AddCell2(vhs[0], vhs[1]);
			break;
		case iGame::iGameVTKAbstractReader::POLYLINE:
			for (int k = 0; k < size; k++) {
				Lines->AddCell2(vhs[k], vhs[(k + 1) % size]);
			}
			break;
		case iGame::iGameVTKAbstractReader::TRIANGLE:
			assert(size == 3);
			Triangles->AddCell(vhs, size);
			break;
		case iGame::iGameVTKAbstractReader::TRIANGLESTRIP:
			break;
		case iGame::iGameVTKAbstractReader::POLYGON:
			Polygons->AddCell(vhs, size);
			break;
		case iGame::iGameVTKAbstractReader::PIXEL:
			break;
		case iGame::iGameVTKAbstractReader::QUAD:
			assert(size == 4);
			Quads->AddCell(vhs, size);
			break;
		case iGame::iGameVTKAbstractReader::TETRA:
			assert(size == 4);
			Tetras->AddCell(vhs, size);
			break;
		case iGame::iGameVTKAbstractReader::VOXEL:
			break;
		case iGame::iGameVTKAbstractReader::HEXAHEDRON:
			assert(size == 8);
			Hexahdrons->AddCell(vhs, size);
			break;
		case iGame::iGameVTKAbstractReader::WEDGE:
			Prisms->AddCell(vhs, size);
			break;
		case iGame::iGameVTKAbstractReader::PYRAMID:
			Pyramids->AddCell(vhs, size);
			break;
		case iGame::iGameVTKAbstractReader::PENTAGONAL_PRISM:
			break;
		case iGame::iGameVTKAbstractReader::HEXAGONAL_PRISM:
			break;
		case iGame::iGameVTKAbstractReader::T17:
			break;
		case iGame::iGameVTKAbstractReader::T18:
			break;
		case iGame::iGameVTKAbstractReader::T19:
			break;
		case iGame::iGameVTKAbstractReader::T20:
			break;
		case iGame::iGameVTKAbstractReader::QUADRATIC_EDGE:
			break;
		case iGame::iGameVTKAbstractReader::QUADRATIC_TRIANGLE:
			break;
		case iGame::iGameVTKAbstractReader::QUADRATIC_QUAD:
			break;
		case iGame::iGameVTKAbstractReader::QUADRATIC_TETRA:
		{
			igIndex tmp[16][3] = { {0,6,4},{6,2,5},{5,1,4},{6,5,4},
				{0,4,7},{4,1,8},{7,8,3},{7,4,8},
				{1,5,8},{5,2,9},{8,9,3},{8,5,9},
				{0,7,6},{3,9,7},{9,6,7},{2,6,9}
			};
			for (int i = 0; i < 16; i++) {
				igIndex tmpvhs[3] = { vhs[tmp[i][0]] ,vhs[tmp[i][1]] ,vhs[tmp[i][2]] };
				Triangles->AddCell(tmpvhs, 3);
			}
		}
		break;
		case iGame::iGameVTKAbstractReader::QUADRATIC_HEXAHEDRON:
			break;
		case iGame::iGameVTKAbstractReader::QUADRATIC_WEDGE:
			break;
		case iGame::iGameVTKAbstractReader::QUADRATIC_PYRAMID:
			break;
		case iGame::iGameVTKAbstractReader::BIQUADRATIC_QUAD:
			break;
		case iGame::iGameVTKAbstractReader::TRIQUADRATIC_HEXAHEDRON:
			break;
		case iGame::iGameVTKAbstractReader::QUADRATIC_LINEAR_QUAD:
			break;
		case iGame::iGameVTKAbstractReader::QUADRATIC_LINEAR_WEDGE:
			break;
		case iGame::iGameVTKAbstractReader::BIQUADRATIC_QUADRATIC_WEDGE:
			break;
		case iGame::iGameVTKAbstractReader::BIQUADRATIC_QUADRATIC_HEXAHEDRON:
			break;
		case iGame::iGameVTKAbstractReader::BIQUADRATIC_TRIANGLE:
			break;
		case iGame::iGameVTKAbstractReader::CUBIC_LINE:
			break;
		case iGame::iGameVTKAbstractReader::QUADRATIC_POLYGON:
			break;
		case iGame::iGameVTKAbstractReader::TRIQUADRATIC_PYRAMID:
			break;
		default:
			break;
		}
	}
	DataSet->SetLines(Lines);
	DataSet->SetTriangles(Triangles);
	DataSet->SetQuads(Quads);
	DataSet->SetPolygons(Polygons);
	DataSet->SetTetras(Tetras);
	DataSet->SetHexahedrons(Hexahdrons);
	DataSet->SetPrisms(Prisms);
	DataSet->SetPyramids(Pyramids);
	this->UpdateReadProgress();
}
IGAME_NAMESPACE_END
#endif