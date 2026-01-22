#ifndef iGameVTKReader_h
#define iGameVTKReader_h
#include "iGameVTKAbstractReader.h"

#define POINT_TYPE 1
#define CELL_TYPE 2
IGAME_NAMESPACE_BEGIN

class iGameVTKReader :public iGameVTKAbstractReader {
	iGameDefineNewObjectMacro(iGameVTKReader, iGameVTKAbstractReader);

public:
	static iGameVTKReader* New() { return new iGameVTKReader; }
	~iGameVTKReader();
	void ParseBufferWithFileType() override;
	void GenerateBufferWithFileType() override;
	const void WritePointsToBuffer();
	const void WriteCellsToBuffer();
	const void WriteCellsTypeToBuffer(iGameUnsignedIntArray*);
	const void WritePointsAttributesToBuffer();
	const void WriteCellsAttributesToBuffer();
	const void WriteDataArrayToBuffer(iGameFloatArray*);

	int ReadAsciiCells(int, iGameIntArray*);
	int ReadBinaryCells(int, iGameDataArray*&, iGameDataArray*&);

protected:
	iGameVTKReader();
};

IGAME_NAMESPACE_END
#endif