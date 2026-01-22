#ifndef iGameOFFReader_h
#define iGameOFFReader_h

#include "iGameFileReader.h"

IGAME_NAMESPACE_BEGIN

class iGameOFFReader :public iGameFileReader {
	iGameDefineNewObjectMacro(iGameOFFReader, iGameFileReader);
public:
	static iGameOFFReader* New() { return new iGameOFFReader; }
	~iGameOFFReader();

	void ParseBufferWithFileType() override;
	void GenerateBufferWithFileType() override;

	const char* ReadPoints(const char* left, int num);
	const char* ReadFaces(const char* left, int num);
	const char* ReadLines(const char* left, int num, iGameIntArray* data);
	const char* ReadNums(const char* left, int&, int&, int&);
	const void WritePointsTobuffer();
	const void WriteCellsTobuffer();
protected:
	iGameOFFReader();
};

IGAME_NAMESPACE_END
#endif