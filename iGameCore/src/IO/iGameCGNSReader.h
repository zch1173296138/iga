#ifndef iGameCGNSReader_h
#define iGameCGNSReader_h

#include "iGameFileReader.h"
#include <cgns/include/cgnslib.h>

IGAME_NAMESPACE_BEGIN

class iGameCGNSReader {
public:
	iGameCGNSReader();
	~iGameCGNSReader();

	void ReadCgnsFile(const std::string& _InputFile);
	void ReadToDataSet(iGameDataSet* _dataSet);

	std::vector<iGame::Point> verts;
	std::vector<std::vector<long long>> faces;
	std::unordered_map<size_t, size_t> faceDomains;
	size_t domainSize = 1;
};

IGAME_NAMESPACE_END
#endif