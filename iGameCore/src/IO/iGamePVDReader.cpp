//
// Created by m_ky on 2024/5/8.
//

/**
 * @class   iGamePVDReader
 * @brief   iGamePVDReader's brief
 */
#include <iGameAnimationData.h>
#include "iGamePVDReader.h"
#include <iGameVTSReader.h>
#include <iGameVTUReader.h>
#include <iGameFileReader.h>

iGame::iGamePVDReader::iGamePVDReader() {
    iGameVtsReader = new iGameVTSReader;
    iGameVtuReader = new iGameVTUReader;
}

iGame::iGamePVDReader::~iGamePVDReader() {
    delete iGameVtsReader;
    delete iGameVtuReader;
}

void iGame::iGamePVDReader::setAnimationData(iGame::iGameAnimationData *_data) {
    ani_data = _data;
}



bool iGame::iGamePVDReader::ReadFileToMesh(const std::string &filePath) {
    TiXmlDocument doc((char*)filePath.data());
    if(!doc.LoadFile()){
        printf("Could not load Pvd file %s. Error='%s'. Exiting.\n", (char*)filePath.data(), doc.ErrorDesc());
        return false;
    }
    std::string fileDir = filePath.substr(0, filePath.find_last_of('/') + 1);

    TiXmlElement* root = doc.RootElement(); // <VTKFile>
    TiXmlElement* elem = root->FirstChild()->FirstChildElement();
    float currentTimeStep = -1;
    if(!elem->Attribute("part"))
    {
        printf("Could not load Pvd file. Error= Incorrect part attribute\n");
        return false;
    }
//    int cnt = 1;
//    int partNum = 1;
    iGameDataSet* dataSet = iGameDataSet::New();
    while (elem) {
        //  判断是否有timestep元素
        const char* existAttribute = elem->Attribute("timestep");
        if (existAttribute)
        {
            float t = mAtof(existAttribute);
            if(currentTimeStep != t)
            {

                if(currentTimeStep != -1)   //  将上一帧的信息存入
                {
                    ani_data->dataSets.push_back(dataSet);
                    dataSet = iGameDataSet::New();
//                    scalars_info.push_back(scalar_data);
                }
//                scalar_data.clear();
                currentTimeStep = t;
                ani_data->timeSteps.push_back(t);
                ani_data->timeStepNum ++;
            }
        }
//        existAttribute = elem->Attribute("part");
//        if (existAttribute)
//        {
//            int partIdx = mAtof(existAttribute);
//            if(!partIdx)
//            {
//                std::cout << "INDEX : " << cnt << '\n';
//                cnt = 0;
//            }
//        }
        existAttribute = elem->Attribute("file");
        if(existAttribute)
        {
            std::string fileName(existAttribute);
            std::string fileSuffix;
            const char* pos = strrchr(fileName.data(), '.');
            if (pos != nullptr) {
                const char *fileEnd = fileName.data() + fileName.size();
                fileSuffix = std::string(pos + 1, fileEnd);
            }
            if(fileSuffix == "vts"){
                iGameVtsReader->SetDataSet(dataSet);
                iGameVtsReader->ReadFileToDataSet(fileDir + std::string(existAttribute));
            }
            else if(fileSuffix == "vtu"){
                iGameVtuReader->SetDataSet(dataSet);
                iGameVtuReader->ReadFileToDataSet(fileDir + std::string(existAttribute));
            }


        }
//        cnt ++;
        elem = elem->NextSiblingElement();
    }
    ani_data->dataSets.push_back(dataSet);

//    std::cout << "cell size :" << ani_data->dataSets[0]->GetNumberOfCells() << '\n';

    return true;
}

