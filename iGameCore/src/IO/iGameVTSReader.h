/**
 * @class   iGameVTSReader
 * @brief   iGameVTSReader's brief
 */

#pragma once

#include <iGameXMLParser.h>
class TiXmlElement;
IGAME_NAMESPACE_BEGIN
class iGameDataSet;
class iGameVTSReader  :public iGameXMLParser {
iGameDefineNewObjectMacro(iGameVTSReader, iGameXMLParser)

public:

    ~iGameVTSReader();

    iGameVTSReader();

    static iGameVTSReader* New(){return new iGameVTSReader;}
    void SetDataSet(iGameDataSet* _dataSet);

    bool ReadFileToDataSet(const std::string &basicString);

protected:
    iGameDataSet* dataSet;
};
IGAME_NAMESPACE_END