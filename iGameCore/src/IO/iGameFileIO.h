#ifndef iGameFileIO_h
#define iGameFileIO_h


#include <iGameObject.h>

IGAME_NAMESPACE_BEGIN

class iGameDataSet;
class iGameAnimationData;
class iGameFileIO : public  iGameObject {
	iGameDefineNewObjectMacro(iGameFileIO, iGameObject);
public:
	//	static iGameFileIO* NewInstance() { return new iGameFileIO; }
	//	~iGameFileIO();
	enum FileType {
		TYPEERROR,
		VTK,
		OBJ,
		OFF,
		MESH,
		STL,
		PLY,
		STEP,
		IGES,
		PVD,
		VTU,
		VTM,
		VTS,
		EX2,
		CGNS, 	//type CGNS
		MSH,
	};
	static bool ReadFileToDataSet(iGameDataSet* DataSet, const std::string& file_name);
	static bool ReadAnimationFile(iGameAnimationData* aniData, const std::string& file_name);
	static bool WriteDataSetToFile(iGameDataSet* DataSet, const std::string& file_name);
	static FileType GetFileType(const std::string& file_name);
	static std::string GetFileTypeAsString(int type);

protected:
	//	iGameFileIO();



};

IGAME_NAMESPACE_END
#endif