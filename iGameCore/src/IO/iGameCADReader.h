#ifndef iGameCADReader_h
#define iGameCADReader_h

#include "iGameFileReader.h"
#include <gmsh/include/gmsh.h>

IGAME_NAMESPACE_BEGIN

class iGameCADReader {
public:
	iGameCADReader();
	~iGameCADReader();

	void ReadCadFile(const std::string& _InputFile);
	void ReadToDateSet(iGameDataSet* _dataSet);

	std::vector<iGame::Point> verts;
	std::vector<std::vector<size_t>> faces;
	std::unordered_map<size_t, size_t> faceDomains;
	size_t domainSize = 1;
};

IGAME_NAMESPACE_END
#endif