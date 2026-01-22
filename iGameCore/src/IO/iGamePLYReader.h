#ifndef iGamePLYReader_h
#define iGamePLYReader_h

#include "iGameFileReader.h"

IGAME_NAMESPACE_BEGIN

class iGamePLYReader :public iGameFileReader {
	iGameDefineNewObjectMacro(iGamePLYReader, iGameFileReader);
public:
	static iGamePLYReader* New() { return new iGamePLYReader; }
	~iGamePLYReader();

	void ParseBufferWithFileType() override;
	void GenerateBufferWithFileType() override;

	const char* ReadPoints(const char* left, int num);
	const char* ReadFaces(const char* left, int num);
	const char* ReadEdges(const char* left, int num);

	const void WritePointsTobuffer();
	const void WriteFacesTobuffer();

protected:
	iGamePLYReader();
};

IGAME_NAMESPACE_END
#endif