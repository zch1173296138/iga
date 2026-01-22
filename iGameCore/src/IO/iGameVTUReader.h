/**
 * @class   iGameVTUReader
 * @brief   iGameVTUReader's brief
 */

#pragma once
#include <iGameXMLParser.h>

IGAME_NAMESPACE_BEGIN
class iGameDataSet;
class iGameVTUReader  :public iGameXMLParser {
iGameDefineNewObjectMacro(iGameVTUReader, iGameXMLParser)
public:
    ~iGameVTUReader() = default;

    iGameVTUReader() = default;

    static iGameVTUReader* New(){return new iGameVTUReader;}

    void SetDataSet(iGameDataSet* _dataSet);

    bool ReadFileToDataSet(const std::string &basicString);
protected:
    iGameDataSet* dataSet;
};
IGAME_NAMESPACE_END
