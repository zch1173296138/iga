//
// Created by m_ky on 2024/5/8.
//

/**
 * @class   iGameVTSReader
 * @brief   iGameVTSReader's brief
 */

#include "iGameVTSReader.h"
#include <tinyxml.h>
#include <iGameFileReader.h>
iGame::iGameVTSReader::iGameVTSReader() {

}

iGame::iGameVTSReader::~iGameVTSReader() {

}

void iGame::iGameVTSReader::SetDataSet(iGameDataSet* _dataSet) {
	dataSet = _dataSet;
}

bool iGame::iGameVTSReader::ReadFileToDataSet(const std::string& _inputFile) {
	TiXmlDocument doc((char*)_inputFile.data());
	if (!doc.LoadFile()) {
		printf("Could not load Vts file %s. Error='%s'. Exiting.\n", (char*)_inputFile.data(), doc.ErrorDesc());
		return false;
	}
	TiXmlElement* root = doc.RootElement(); // <VTKFile>
	TiXmlElement* elem;
	const char* data;
	// get x y z range.
	elem = FindTargetItem(root, "StructuredGrid");
	int x_dimension, y_dimension, z_dimension;
	if (elem) {
		data = elem->Attribute("WholeExtent");
		char* nextToken;
		char* token = strtok_s(const_cast<char*>(data), " ", &nextToken);
		int l, r;
		l = mAtoi(token);
		token = strtok_s(nullptr, " ", &nextToken);
		r = mAtoi(token);
		token = strtok_s(nullptr, " ", &nextToken);
		x_dimension = r - l + 1;

		l = mAtoi(token);
		token = strtok_s(nullptr, " ", &nextToken);
		r = mAtoi(token);
		token = strtok_s(nullptr, " ", &nextToken);
		y_dimension = r - l + 1;

		l = mAtoi(token);
		token = strtok_s(nullptr, " ", &nextToken);
		r = mAtoi(token);
		z_dimension = r - l + 1;
	}
	else {
		printf("Could not load Vts file . Error='No StructuredGrid Attribute'. Exiting.\n");
		return false;
	}

	//  find Points' position Data
	elem = FindTargetItem(root, "Points");
	data = elem->FirstChildElement()->GetText();
	iGamePoints* Points;

	//  for processing multiple part data
	int offset_idx = 0;
	if (data)
	{
		if (dataSet->GetPoints() == nullptr)
		{
			Points = iGamePoints::New();
			dataSet->SetPoints(Points);
		}
		else
		{
			Points = dataSet->GetPoints();
		}
		offset_idx = dataSet->GetNumberOfPoints();
		double p[3] = { 0 };
		char* nextToken;
		char* token = strtok_s(const_cast<char*>(data), " ", &nextToken);
		while (token != nullptr) {
			for (double& i : p) {
				i = mAtof(token);
				token = strtok_s(nullptr, " ", &nextToken);
			}
			Points->AddPoint(p);
		}
	}
	int vhs[16] = { 0 };
	int CellNum = (x_dimension - 1) * (y_dimension - 1) * (z_dimension - 1);
	iGameCellArray<iGameHexahedron>* Hexahdrons;
	if (dataSet->GetHexahedrons() == nullptr)
	{
		Hexahdrons = iGameCellArray<iGameHexahedron>::New();
		dataSet->SetHexahedrons(Hexahdrons);
	}
	else
	{
		Hexahdrons = dataSet->GetHexahedrons();
	}

	Hexahdrons->Resize(dataSet->GetNumberOfHexahedrons() + CellNum);
	int xy_multi_dimensions = x_dimension * y_dimension;
	int xyz_multi_dimensions = x_dimension * y_dimension * z_dimension;
	for (int z = offset_idx; z + xy_multi_dimensions < xyz_multi_dimensions + offset_idx; z += xy_multi_dimensions)
	{
		for (int y = z; y + y_dimension < z + xy_multi_dimensions; y += y_dimension)
		{
			for (int x = y; x + 1 < y + y_dimension; x++)
			{
				int xz = x + xy_multi_dimensions;

				vhs[0] = x, vhs[1] = x + 1, vhs[2] = x + y_dimension + 1, vhs[3] = x + y_dimension;
				vhs[4] = xz, vhs[5] = xz + 1, vhs[6] = xz + y_dimension + 1, vhs[7] = xz + y_dimension;
				Hexahdrons->AddCell(vhs, 8);
			}
		}
	}


	// find Points' Scalar Data
	elem = FindTargetItem(root, "PointData");
	elem = elem->FirstChildElement("DataArray");
	//  use while loop to find point's multiple scala data.
	while (elem) {
		data = elem->GetText();
		std::string scalarName = elem->Attribute("Name");
		int scalarComponents = mAtoi(elem->Attribute("NumberOfComponents"));
		iGamePointData* pointData;
		iGameFloatArray* ScalarData;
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
			float ps[3] = { 0 };
			char* nextToken;
			char* token = strtok_s(const_cast<char*>(data), " ", &nextToken);
			while (token != nullptr) {
				for (float& i : ps) {
					i = mAtof(token);
					token = strtok_s(nullptr, " ", &nextToken);
					ScalarData->AddValue(i);
				}
			}

		}


		elem = elem->NextSiblingElement("DataArray");
	}




	//    pointData->Add

	return true;
}