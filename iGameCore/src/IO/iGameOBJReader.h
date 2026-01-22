#ifndef iGameOBJReader_h
#define iGameOBJReader_h

#include "iGameFileReader.h"

IGAME_NAMESPACE_BEGIN

class iGameOBJReader :public iGameFileReader {
	iGameDefineNewObjectMacro(iGameOBJReader, iGameFileReader);
public:
	static iGameOBJReader* New() { return new iGameOBJReader; }
	~iGameOBJReader();

	void ParseBufferWithFileType() override;
	void GenerateBufferWithFileType() override;

	const char* ReadPoints(const char* left, int num, iGameFloatArray* data);
	const char* ReadFaces(const char* left, int num, iGameIntArray* data);
	
	const void WritePointsTobuffer();
	const void WriteCellsTobuffer();
protected:
	iGameOBJReader();
};

IGAME_NAMESPACE_END
#endif