/**
 * @class   iGameXMLParser
 * @brief   iGameXMLParser's brief
 */

#pragma once
#include <iGameObject.h>
#include <tinyxml.h>

IGAME_NAMESPACE_BEGIN
class iGameXMLParser : public iGameObject{
iGameDefineNewObjectMacro(iGameXMLParser, iGameObject)
public:
    iGameXMLParser()= default;
    ~iGameXMLParser()= default;

    TiXmlElement* FindTargetItem(TiXmlElement* root, const char* itemName);
};
IGAME_NAMESPACE_END