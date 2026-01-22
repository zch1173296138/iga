/**
 * @class   iGamePVDReader
 * @brief   iGamePVDReader's brief
 */

#pragma once
#include <iGameObject.h>
#include <iGameXMLParser.h>

IGAME_NAMESPACE_BEGIN
class iGameVTSReader;
class iGameVTUReader;
class iGameAnimationData;

class iGamePVDReader : public iGameXMLParser{

    iGameDefineNewObjectMacro(iGamePVDReader, iGameXMLParser);
public:
    static iGamePVDReader* New() { return new iGamePVDReader; }

    iGamePVDReader();
    ~iGamePVDReader();


    bool ReadFileToMesh(const std::string &filePath) ;

    void setAnimationData(iGameAnimationData* _data);

protected:
    iGameAnimationData* ani_data;
    iGameVTSReader* iGameVtsReader;
    iGameVTUReader* iGameVtuReader;

};
IGAME_NAMESPACE_END
