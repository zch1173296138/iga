#include "iGameModelColorManager.h"
IGAME_NAMESPACE_BEGIN
iGameModelColorManager::iGameModelColorManager()
{
	this->manager = iGameManager::Instance();
	this->scalarData = iGameFloatArray::New();
	this->ColorMapper = iGameScalarsToColors::New();
	this->scalarItem = -1;
	this->colorData = iGameFloatArray::New();
	this->pointsDataWithCellType = iGameDoubleArray::New();
	this->pointsDataWithCellType->SetNumberOfComponents(3);
}
iGameModelColorManager::~iGameModelColorManager()
{
	delete	this->scalarData;
	delete	this->colorData;
	delete this->ColorMapper;
	delete this->pointsDataWithCellType;
}
void iGameModelColorManager::SetColorType(ColorType colorType)
{
	this->colorType = colorType;
	if (this->colorType == CELL) {
		GenDrawDataWithCellType();
	}
}
void iGameModelColorManager::SetScalarData(iGameDataArray* _scalarData, igIndex _scalarItem)
{
	this->scalarData = _scalarData;
	this->scalarItem = _scalarItem;
}
void iGameModelColorManager::InitScalarRange()
{
	if (this->scalarData == nullptr)return;
	if (scalarItem == -1) {
		this->ColorMapper->InitRange(scalarData);
	}
	else {
		this->ColorMapper->InitRange(scalarData, scalarItem);
	}
}

void iGameModelColorManager::UpdateDrawInfoWithColor()
{
	UpdateColorData();
	switch (colorType)
	{
	case iGame::iGameModelColorManager::POINT:
		UpdateModelColorWithPointType();
		break;
	case iGame::iGameModelColorManager::CELL:
		UpdateModelColorWithCellType();
		break;
	default:
		break;
	}
}
void iGameModelColorManager::UpdateColorData()
{
	if (this->colorData)delete this->colorData;
	if (this->scalarData == nullptr) {
		this->colorData = nullptr;
		return;
	}
	this->colorData = ColorMapper->MapScalars(this->scalarData, this->scalarItem);
}

void iGameModelColorManager::UpdateModelColorWithPointType()
{
	auto currentModel = manager->GetCurrentModel();
	if (currentModel == nullptr)return;
	if (this->colorData == nullptr) {
		currentModel->color = nullptr;
		currentModel->colorNum = 0;
	}
	else {
		currentModel->color = this->colorData->GetRawPointer();
		currentModel->colorNum = this->colorData->GetNumberOfTuples();
	}
	//	currentModel->points = currentModel->DataSet->GetPoints()->GetRawPointer();
	//	currentModel->pointNum = currentModel->DataSet->GetPoints()->GetNumberOfPoints();
	//	currentModel->RenderData = currentModel->Mesh->GetMappingData();
}
void iGameModelColorManager::UpdateModelColorWithCellType()
{
	auto currentModel = manager->GetCurrentModel();
	if (currentModel == nullptr)return;
	if (this->colorData == nullptr) {
		currentModel->color = nullptr;
		currentModel->colorNum = 0;
	}
	else {
		//需要将cell的颜色转化为用于渲染的面片的颜色
		//currentModel->color = this->colorData->GetRawPointer();
		//currentModel->colorNum = this->colorData->GetNumberOfTuples();
	}
	currentModel->points = this->pointsDataWithCellType->GetRawPointer();
	currentModel->pointNum = this->pointsNumWithCellType;
	currentModel->RenderData = this->renderDataWithCellType;
}

void iGameModelColorManager::GenDrawDataWithCellType()
{
	//not finished 
	auto currentModel = manager->GetCurrentModel();
	if (currentModel == nullptr)return;
	auto points = currentModel->DataSet->GetPoints();
	auto tris = currentModel->Mesh->GetMappingData()->Tris;
	auto triNum = currentModel->Mesh->GetMappingData()->NumTris;
	Point p;
	this->pointsNumWithCellType = 3 * triNum;
	this->pointsDataWithCellType->Reserve(this->pointsNumWithCellType);
	for (int i = 0; i < this->pointsNumWithCellType; i++) {
		p = points->GetPoint(tris[i]);
		this->pointsDataWithCellType->AddTuple3(p[0], p[1], p[2]);
	}

}
iGameFloatArray* iGameModelColorManager::GetColorData() {
	return colorData;
}

void iGameModelColorManager::SetCurrentSelectedScalarIdx(igIndex idx) {
	this->currentSelectedScalarIdx = idx;
}

void iGameModelColorManager::SetCurrentScalarComponentIdx(igIndex idx) {
	currentScalarComponentIdx = idx;
}

igIndex iGameModelColorManager::GetCurrentSelectedScalarIndex() {
	return currentSelectedScalarIdx;
}

igIndex iGameModelColorManager::GetCurrentScalarComponents() {
	return currentScalarComponentIdx;
}
IGAME_NAMESPACE_END