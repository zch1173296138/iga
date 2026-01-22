#ifndef iGameMESHReader_h
#define iGameMESHReader_h

#include "iGameFileReader.h"
IGAME_NAMESPACE_BEGIN

class iGameMESHReader :public iGameFileReader {
	iGameDefineNewObjectMacro(iGameMESHReader, iGameFileReader);
public:
	static iGameMESHReader* New() { return new iGameMESHReader; }
	~iGameMESHReader();

	void ParseBufferWithFileType() override;
	void GenerateBufferWithFileType() override;


	const char* ReadPoints(const char* left, int num);
	const char* ReadCells(const char* left, int num, iGameIntArray* data);
	const char* ReadCells(const char* left, int num, iGameIdArray* data);


	const void WritePointsTobuffer();
	const void WriteCellsTobuffer();
protected:
	iGameMESHReader();

};

IGAME_NAMESPACE_END
#endif