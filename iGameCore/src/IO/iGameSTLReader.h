#ifndef iGameSTLReader_h
#define iGameSTLReader_h

#include "iGameDataSet.h"

#include <string>
#include <vector>
#include <unordered_map>

IGAME_NAMESPACE_BEGIN

// 老版本风格：参考 iGameCGNSReader（不继承 FileReader）
// 作用：读取 STL（ascii/binary） -> verts/faces -> 写入 iGameDataSet（Points + Triangles）
	class iGameSTLReader {

	public:
        static iGameSTLReader* New() { return new iGameSTLReader; }
		iGameSTLReader();
		~iGameSTLReader();

		void ReadStlFile(const std::string& inputFile);
		void ReadToDataSet(iGameDataSet* dataSet);

		// 输出：去重后的顶点 + 三角面
		std::vector<iGame::Point> verts;
		std::vector<std::vector<long long>> faces;

	private:
		bool IsBinaryStlBySize(const std::string& inputFile) const;
		void ReadBinary(const std::string& inputFile);
		void ReadAscii(const std::string& inputFile);
	};

IGAME_NAMESPACE_END
#endif
