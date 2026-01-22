/**
 * @class   iGameVTMReader
 * @brief   iGameVTMReader's brief
 */

#pragma once
#include <iGameXMLParser.h>

IGAME_NAMESPACE_BEGIN
class iGameVTSReader;
class iGameVTUReader;
class iGameAnimationData;

class iGameVTMReader : public iGameXMLParser{
iGameDefineNewObjectMacro(iGameVTMReader, iGameXMLParser)
public:
    iGameVTMReader();
    ~iGameVTMReader();

public:
    static iGameVTMReader* New() { return new iGameVTMReader; }


    bool ReadFileToMesh(const std::string &filePath) ;

    void setAnimationData(iGameAnimationData* aniData);
protected:
    iGameAnimationData* ani_data;
    iGameVTSReader* iGameVtsReader;
    iGameVTUReader* iGameVtuReader;


};
IGAME_NAMESPACE_END