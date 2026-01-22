#include "iGameFileIO.h"

#include <iGameAnimationData.h>

#include "iGameVTKReader.h"
#include "iGameOFFReader.h"
#include "iGameMESHReader.h"
#include "iGameOBJReader.h"
#include "iGameSTLReader.h"
#include "iGamePLYReader.h"
#include "iGamePVDReader.h"
#include "iGameVTSReader.h"
#include "iGameVTMReader.h"
#include "iGameVTUReader.h"
#include "iGameCGNSReader.h"
#include "iGameCADReader.h"
#include "iGameMSHReader.h"
IGAME_NAMESPACE_BEGIN

//iGameFileIO::iGameFileIO() {
//
//}
//iGameFileIO::~iGameFileIO() {
//
//}
iGameFileIO::FileType iGameFileIO::GetFileType(const std::string& file_name)
{
	const char* pos = strrchr(file_name.data(), '.');
	const char* fileEnd = file_name.data() + file_name.size();
	std::string FileSuffix;
	if (pos != nullptr) {
		FileSuffix = std::string(pos + 1, fileEnd);
	}
	if (FileSuffix == "vtk") {
		return VTK;
	}
	else if (FileSuffix == "obj") {
		return OBJ;
	}
	else if (FileSuffix == "mesh" || FileSuffix == "MESH") {
		return MESH;
	}
	else if (FileSuffix == "off") {
		return OFF;
	}
	else if (FileSuffix == "stl"||FileSuffix == "STL") {
		return STL;
	}
	else if (FileSuffix == "ply") {
		return PLY;
	}
	else if (FileSuffix == "step" || FileSuffix == "stp" || FileSuffix == "STEP" || FileSuffix == "STP") {
		return STEP;
	}
	else if (FileSuffix == "igs" || FileSuffix == "iges" || FileSuffix == "IGS" || FileSuffix == "IGES") {
		return IGES;
	}
	else if (FileSuffix == "pvd") {
		return PVD;
	}
	else if (FileSuffix == "vts") {
		return VTS;
	}
	else if (FileSuffix == "vtu") {
		return VTU;
	}
	else if (FileSuffix == "vtm") {
		return VTM;
	}
	else if (FileSuffix == "e" || FileSuffix == "ex2" || FileSuffix == "EX2") {
		return EX2;
	}
	else if (FileSuffix == "cgns") { 	//type CGNS
		return CGNS;
	}
	else if (FileSuffix == "msh") {
		return MSH;
	}

	return	TYPEERROR;
}

std::string iGameFileIO::GetFileTypeAsString(int type)
{
	switch (type)
	{
	case TYPEERROR:return "TYPEERROR";
	case VTK:return "VTK";
	case OBJ:return "OBJ";
	case OFF:return "OFF";
	case MESH:return "MESH";
	case STL:return "STL";
	case PLY:return "PLY";
	case STEP:return "STEP";
	case IGES:return "IGES";
	case PVD:return "PVD";
	case VTS:return "VTS";
	case VTM:return "VTM";
	case VTU:return "VTU";
	case CGNS:return "CGNS"; //type CGNS
	case MSH:return "MSH";
	default:return "NONE";
	}
}

bool iGameFileIO::ReadFileToDataSet(iGameDataSet* DataSet, const std::string& file_name)
{
	FileType fileType = GetFileType(file_name);
	std::string out;
	out.append("Read file [type: ");
	out.append(GetFileTypeAsString(fileType));
	clock_t start, end;
	start = clock();
	bool success = true;
	switch (fileType)
	{
	case iGame::iGameFileIO::TYPEERROR:
	{
		success = false;
		break;
	}
	case iGame::iGameFileIO::VTK:
	{
		auto app = iGameVTKReader::New();
		app->SetDataSet(DataSet);
		success = app->ReadFileToMesh(file_name);
		delete app;
	}
	break;
	case iGame::iGameFileIO::OBJ:
	{
		auto app = iGameOBJReader::New();
		app->SetDataSet(DataSet);
		success = app->ReadFileToMesh(file_name);
		delete app;
	}
	break;
	case iGame::iGameFileIO::OFF:
	{
		auto app = iGameOFFReader::New();
		app->SetDataSet(DataSet);
		success = app->ReadFileToMesh(file_name);
		delete app;
	}
	break;
	case iGame::iGameFileIO::MESH:
	{
		auto app = iGameMESHReader::New();
		app->SetDataSet(DataSet);
		success = app->ReadFileToMesh(file_name);
		delete app;
	}
	break;
	case iGame::iGameFileIO::STL:
	{
		auto* io = iGameSTLReader::New();;
		std::cout << "******************" << std::endl;
		io->ReadStlFile(file_name);
		std::cout << "******************" << std::endl;
		io->ReadToDataSet(DataSet);
		delete io;
	}
		break;
	case iGame::iGameFileIO::PLY:
	{
		auto app = iGamePLYReader::New();
		app->SetDataSet(DataSet);
		success = app->ReadFileToMesh(file_name);
		delete app;
	}
	break;
	case iGame::iGameFileIO::STEP:
	case iGame::iGameFileIO::IGES:
	{
		iGameCADReader* io = new iGameCADReader();
		io->ReadCadFile(file_name);
		io->ReadToDateSet(DataSet);
		delete io;
	}
	break;
	case iGame::iGameFileIO::VTS:
	{
		auto app = iGameVTSReader();
		app.SetDataSet(DataSet);
		success = app.ReadFileToDataSet(file_name);
	}
	break;
	case iGame::iGameFileIO::VTU:
	{
		auto app = iGameVTUReader();
		app.SetDataSet(DataSet);
		success = app.ReadFileToDataSet(file_name);
	}
	break;
	case iGame::iGameFileIO::CGNS: //CNGS表面网格读入
	{
		iGameCGNSReader* io = new iGameCGNSReader();
		io->ReadCgnsFile(file_name);
		io->ReadToDataSet(DataSet);
		delete io;
	}
	break;
	case iGame::iGameFileIO::MSH:
	{
		iGameMSHReader* io = new iGameMSHReader();
		io->ReadMshFile(file_name);
		io->ReadToDateSet(DataSet);
		delete io;
	}
	break;
	default: success = false;
	}

	end = clock();
	out.append(", success: ");
	out.append(success ? "true" : "false");
	out.append(", time: ");
	out.append(FormatTime(end - start));
	out.append("]");
	igDebug(out);
	return success;
}

bool iGameFileIO::WriteDataSetToFile(iGameDataSet* DataSet, const std::string& file_name)
{
	iGameFileIO::FileType fileType = GetFileType(file_name);
	switch (fileType)
	{
	case iGame::iGameFileIO::TYPEERROR:
		printf("file type error!\n");
		break;
	case iGame::iGameFileIO::VTK:
	{
		auto app = iGameVTKReader::New();
		app->SetDataSet(DataSet);
		return app->WriteMeshToFile(file_name);
	}
	case iGame::iGameFileIO::OBJ:
	{
		auto app = iGameOBJReader::New();
		app->SetDataSet(DataSet);
		return app->WriteMeshToFile(file_name);
	}
	case iGame::iGameFileIO::OFF:
	{
		auto app = iGameOFFReader::New();
		app->SetDataSet(DataSet);
		return app->WriteMeshToFile(file_name);
	}
	case iGame::iGameFileIO::MESH:
	{
		auto app = iGameMESHReader::New();
		app->SetDataSet(DataSet);
		return app->WriteMeshToFile(file_name);
	}
	case iGame::iGameFileIO::STL:
	{
		//auto app = iGameSTLReader::New();
		//app->SetDataSet(DataSet);
		//return app->WriteMeshToFile(file_name);
	}
	break;
	case iGame::iGameFileIO::PLY:
	{
		auto app = iGamePLYReader::New();
		app->SetDataSet(DataSet);
		return app->WriteMeshToFile(file_name);
	}
	case iGame::iGameFileIO::STEP:
	{
		//auto app = iGameSTEPReader::New();
		//app->SetDataSet(DataSet);
		//return app->WriteMeshToFile(file_name);
	}
	case iGame::iGameFileIO::IGES:
	{
		//auto app = iGameIGESReader::New();
		//app->SetDataSet(DataSet);
		//return app->WriteMeshToFile(file_name);
	}
	break;
	default:
		break;
	}
	return false;
}

bool iGameFileIO::ReadAnimationFile(iGameAnimationData* aniData, const std::string& file_name) {
	FileType fileType = GetFileType(file_name);
	std::string out;
	out.append("Read file [type: ");
	out.append(GetFileTypeAsString(fileType));
	clock_t start, end;
	start = clock();
	bool success = false;

	//    switch (fileType)
	//    {
	//        case iGame::iGameFileIO::TYPEERROR:
	//        {
	//            success = false;
	//            break;
	//        }
	//        case iGame::iGameFileIO::VTK:
	//        {
	//            auto app = iGameVTKReader::New();
	//            app->SetDataSet(DataSet);
	//            success = app->ReadFileToMesh(file_name);
	//            delete app;
	//        }
	//            break;
	//        default: success = false;
	//    }

	switch (fileType)
	{
	case iGame::iGameFileIO::TYPEERROR:
	{
		success = false;
		break;
	}

	case iGame::iGameFileIO::PVD:
	{
		auto app = iGamePVDReader::New();
		app->setAnimationData(aniData);
		success = app->ReadFileToMesh(file_name);
		delete app;
		break;
	}

	case iGame::iGameFileIO::VTM:
	{
		auto app = iGameVTMReader::New();
		app->setAnimationData(aniData);
		success = app->ReadFileToMesh(file_name);
		delete app;
		break;

	}
	default: success = false;
	}

	end = clock();
	out.append(", success: ");
	out.append(success ? "true" : "false");
	out.append(", time: ");
	out.append(FormatTime(end - start));
	out.append("]");
	igDebug(out);
	return success;
}
IGAME_NAMESPACE_END
