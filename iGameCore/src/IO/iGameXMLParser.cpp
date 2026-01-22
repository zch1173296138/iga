//
// Created by m_ky on 2024/6/16.
//

/**
 * @class   iGameXMLParser
 * @brief   iGameXMLParser's brief
 */

#include "iGameXMLParser.h"

TiXmlElement *iGame::iGameXMLParser::FindTargetItem(TiXmlElement *root, const char *itemName)
{
    TiXmlElement* res = root->FirstChildElement(itemName);
    if(res)
    {
        return res;
    }

    TiXmlElement* element = root->FirstChildElement();
    while (element)
    {

        res = element->FirstChildElement(itemName);
        if (res)
        {
            return res;
        }
        if (!element->NextSiblingElement()) element = element->FirstChildElement();
        else element = element->NextSiblingElement();
    }
    return nullptr;
}
