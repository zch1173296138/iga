//
// Created by m_ky on 2024/6/15.
//

/**
 * @class   iGameVTUReader
 * @brief   iGameVTUReader's brief
 */

#include "iGameVTUReader.h"
#include <iGameDataSet.h>
#include <iGameFileReader.h>

IGAME_NAMESPACE_BEGIN

void iGameVTUReader::SetDataSet(iGameDataSet* _dataSet) {
	dataSet = _dataSet;
}

bool iGameVTUReader::ReadFileToDataSet(const std::string& _inputFile) {
	TiXmlDocument doc((char*)_inputFile.data());
	if (!doc.LoadFile()) {
		printf("Could not load Vts file %s. Error='%s'. Exiting.\n", (char*)_inputFile.data(), doc.ErrorDesc());
		return false;
	}
	TiXmlElement* root = doc.RootElement(); // <VTKFile>
	TiXmlElement* elem;
	const char* data;
	char* nextToken;
	char* token;

	// get Piece's point num.
	int numOfPoints = 0;
	data = FindTargetItem(root, "Piece")->Attribute("NumberOfPoints");
	if (data) {
		numOfPoints = mAtoi(data);
	}

	//  find Points' position Data
	elem = FindTargetItem(root, "Points");
	data = elem->FirstChildElement()->GetText();

	if (data)
	{
		iGamePoints* dataSetPoints;
		if (dataSet->GetPoints() == nullptr)
		{
			dataSetPoints = iGamePoints::New();
			dataSet->SetPoints(dataSetPoints);
		}
		else {
			dataSetPoints = dataSet->GetPoints();
		}
		dataSetPoints->Resize(dataSet->GetNumberOfPoints() + numOfPoints);
		double p[3] = { 0 };
		token = strtok_s(const_cast<char*>(data), " ", &nextToken);
		while (token != nullptr) {
			for (double& i : p) {
				i = mAtof(token);
				token = strtok_s(nullptr, " ", &nextToken);
			}
			dataSetPoints->AddPoint(p);
		}
		//        std::cout << "dataSet points num : " << dataSetPoints->GetNumberOfPoints() << '\n';
	}


	// find Points' Scalar Data
	elem = FindTargetItem(root, "PointData")->FirstChildElement("DataArray");
	//  use while loop to find point's multiple scala data.
	while (elem) {

		data = elem->Attribute("Name");
		std::string scalarName = data ? data : "Undefined Scalar";
		data = elem->Attribute("NumberOfComponents");
		int scalarComponents = data ? mAtoi(data) : 1;
		iGamePointData* pointData;
		iGameFloatArray* ScalarData;
		data = elem->GetText();

		if (data)
		{

			if (dataSet->GetPointData() == nullptr)
			{
				pointData = iGamePointData::New();
				dataSet->SetPointData(pointData);
			}
			else {
				pointData = dataSet->GetPointData();
			}
			ScalarData = dynamic_cast<iGameFloatArray*>(pointData->GetScalars(scalarName));
			if (ScalarData == nullptr)
			{
				ScalarData = iGameFloatArray::New();
				ScalarData->SetName(scalarName);
				ScalarData->SetNumberOfComponents(scalarComponents);
				pointData->AddScalars(ScalarData);
			}
			float i;
			token = strtok_s(const_cast<char*>(data), " ", &nextToken);
			while (token != nullptr) {
				i = mAtof(token);
				token = strtok_s(nullptr, " ", &nextToken);
				ScalarData->AddValue(i);
			}

		}
		elem = elem->NextSiblingElement("DataArray");
	}


	return true;
}

IGAME_NAMESPACE_END