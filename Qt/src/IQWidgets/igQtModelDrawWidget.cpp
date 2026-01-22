//
// Created by m_ky on 2024/4/22.
//

/**
 * @class   igQtModelDrawWidget
 * @brief   igQtModelDrawWidget's brief
 */

#include "iGameRenderer.h"

#include <Core/iGameRendererInteractor.h>
#include <IQWidgets/igQtColorBarWidget.h>
#include <IQWidgets/igQtModelDrawWidget.h>
#include <QtGui/QtGui>
#include <iGameManager.h>
#include <iGameModelColorManager.h>

igQtModelDrawWidget::igQtModelDrawWidget(QWidget* parent)
	: igQtRenderWidget(parent), manager(iGame::iGameManager::Instance()) {

	setMinimumHeight(185);
	setMinimumWidth(320);

	colorBarWidget = new igQtColorBarWidget(this);

	colorBarWidget->setWindowFlag(Qt::WindowStaysOnTopHint);
	colorBarWidget->hide();
	connect(this, &igQtModelDrawWidget::resized, this, [&]() {
		QRect tmp = this->geometry();
		this->colorBarWidget->setLimitPosition(0, 0, tmp.width(), tmp.height());
		});

	manager->AddObserver(iGame::iGameCommand::UpdateEvent, [&]() -> void {
		this->UpdateCurrentModel();
		this->update();
		});
}

igQtModelDrawWidget::~igQtModelDrawWidget() {}

void igQtModelDrawWidget::addRenderObject() {
	auto currentModel = manager->GetCurrentModel();
	std::vector<float> points(currentModel->pointNum * 3);
	for (size_t i = 0; i < points.size(); i++)
		points[i] = float(currentModel->points[i]);
	if (currentModel->Mesh == nullptr) {
		AddRendererData(points.data(), currentModel->pointNum * 3);
	}
	else {
		//AddRendererData(currentModel->points, currentModel->pointNum * 3,
		//	currentModel->color, currentModel->colorNum * 3,
		//	reinterpret_cast<uint32_t*>(currentModel->RenderData->Tris),
		//	currentModel->RenderData->NumTris * 3,
		//	reinterpret_cast<uint32_t*>(currentModel->RenderData->Quads),
		//	currentModel->RenderData->NumQuads * 4);
		AddRendererData(points.data(), currentModel->pointNum * 3, nullptr, 0, nullptr, 0, nullptr, 0,
			nullptr, 0, nullptr, 0,
			reinterpret_cast<uint32_t*>(currentModel->RenderData->Tris),
			currentModel->RenderData->NumTris * 3,
			reinterpret_cast<uint32_t*>(currentModel->RenderData->Quads),
			currentModel->RenderData->NumQuads * 4,
			reinterpret_cast<uint32_t*>(currentModel->edges), currentModel->edgeNum * 2);
	}

}

void igQtModelDrawWidget::deleteModel() {

	auto& currentModel = manager->GetCurrentModel();
	auto& modelList = manager->GetModelList();
	if (modelList.empty() || currentModel == nullptr)
		return;
	int currentIdx = manager->GetCurrentModelIdx();
	manager->deleteCurrentModel();
	igOpenGLRenderer->removeActor(currentIdx);
	update();
}

void igQtModelDrawWidget::deleteActor() {
	int currentIdx = manager->GetCurrentModelIdx();
	igOpenGLRenderer->removeActor(currentIdx);
	update();
}

void igQtModelDrawWidget::drawScene() {}
void igQtModelDrawWidget::ChangeViewStyle(ViewStyle viewStyle)
{
	this->viewStyle = viewStyle;
	uint32_t drawMode;
	switch (viewStyle)
	{
	case igQtModelDrawWidget::SURFACEWITHEDGE:
		drawMode = iGameRenderer::DrawMode::DRAW_TRIANGLE | iGameRenderer::DrawMode::DRAW_LINE;
		igOpenGLRenderer->setDrawMode(drawMode);
		break;
	case igQtModelDrawWidget::SURFACE:
		drawMode = iGameRenderer::DrawMode::DRAW_TRIANGLE;
		igOpenGLRenderer->setDrawMode(drawMode);
		break;
	case igQtModelDrawWidget::VOLUMEWITHEDGE:
		drawMode = iGameRenderer::DrawMode::DRAW_TRIANGLE | iGameRenderer::DrawMode::DRAW_LINE;
		igOpenGLRenderer->setDrawMode(drawMode);
		break;
	case igQtModelDrawWidget::VOLUME:
		drawMode = iGameRenderer::DrawMode::DRAW_TRIANGLE;
		igOpenGLRenderer->setDrawMode(drawMode);
		break;
	case igQtModelDrawWidget::ALLPOINT:
		drawMode = iGameRenderer::DrawMode::DRAW_POINT;
		igOpenGLRenderer->setDrawMode(drawMode);
		break;
	case igQtModelDrawWidget::ALLEDGE:
		drawMode = iGameRenderer::DrawMode::DRAW_LINE;
		igOpenGLRenderer->setDrawMode(drawMode);
		break;
	case igQtModelDrawWidget::SURFACEPOINT:
		drawMode = iGameRenderer::DrawMode::DRAW_POINT;
		igOpenGLRenderer->setDrawMode(drawMode);
		break;
	case igQtModelDrawWidget::SURFACEEDGE:
		drawMode = iGameRenderer::DrawMode::DRAW_LINE;
		igOpenGLRenderer->setDrawMode(drawMode);
		break;
	default:
		break;
	}
	update();
}

void igQtModelDrawWidget::mousePressEvent(QMouseEvent* event) {
	// qDebug() << "press : "  << event->pos();
	iGameRenderer::MouseButton button = iGameRenderer::NoButton;
	switch (event->button()) {
	case Qt::NoButton:
		button = iGameRenderer::MouseButton::NoButton;
		break;
	case Qt::LeftButton:
		button = iGameRenderer::MouseButton::LeftButton;
		break;
	case Qt::RightButton:
		button = iGameRenderer::MouseButton::RightButton;
		break;
	default:
		break;
	}
	igOpenGLRenderer->processMousePress(event->pos().x(), event->pos().y(),
		button);
	update();
}

void igQtModelDrawWidget::mouseMoveEvent(QMouseEvent* event) {
	// qDebug() << "move : " << event->pos();
	igOpenGLRenderer->processMouseMovement(event->pos().x(), event->pos().y());
	update();
}

void igQtModelDrawWidget::mouseReleaseEvent(QMouseEvent* event) {
	// qDebug() << "release : " << event->pos();
	igOpenGLRenderer->processMouseRelease(event->pos().x(), event->pos().y());
	if (this->igOpenGLRenderer->getInterActor()->getEditMode() ==
		iGameRenderer::PICKITEM) {
		if (this->igOpenGLRenderer->getInterActor()->getIsFramePick()) {
			if (this->cutFlag)
				UpdataOpenglCutMode();
			Q_EMIT updateSelectedFramePlane();
		}
		else {
			auto p = this->igOpenGLRenderer->getInterActor()->getRayStartPoint();
			auto dir = this->igOpenGLRenderer->getInterActor()->getRayDir();
			Q_EMIT updatePickRay(iGame::Vector3f(p[0], p[1], p[2]),
				iGame::Vector3f(dir[0], dir[1], dir[2]));
		}
	}
	update();
}

void igQtModelDrawWidget::wheelEvent(QWheelEvent* event) {
	igOpenGLRenderer->processMouseScroll(event->delta());
	update();
}

void igQtModelDrawWidget::updateModelView() {
	//    // 只在加载第一个模型的时候才重置视角
	//    SetScenePosition(Vector3d(centerX, centerY, centerZ), 2.0f * radius);
}

void igQtModelDrawWidget::changeTargetModelVisible(int model_idx,
	bool visible) {
	igOpenGLRenderer->changeActorVisible(model_idx, visible);
	manager->SetCurrentModel(model_idx);
	update();
}

void igQtModelDrawWidget::changeCurrentModel2Next() {
	auto& modelList = manager->GetModelList();
	int size = static_cast<int>(modelList.size());
	if (size == 0) return;
	manager->SetCurrentModel((manager->GetCurrentModelIdx() + 1) % size);
}

void igQtModelDrawWidget::changeCurrentModel2Last() {
	auto& modelList = manager->GetModelList();
	int size = static_cast<int>(modelList.size());
	if (size == 0) return;
	manager->SetCurrentModel((manager->GetCurrentModelIdx() + size - 1) % size);
}

void igQtModelDrawWidget::PlayAnimation_snap(int keyframe_idx) {
	auto& currentModel = manager->GetCurrentModel();
	if (currentModel == nullptr || !currentModel->haveTimeStep ||
		currentModel->ani_data->timeStepNum <= keyframe_idx)
		return;
	auto& anidata = currentModel->ani_data;
	currentModel->DataSet = anidata->dataSets[keyframe_idx];
	currentModel->points = currentModel->DataSet->GetPoints()->GetRawPointer();
	currentModel->pointNum = currentModel->DataSet->GetNumberOfPoints();
	iGameRenderer::VertexInputStateInfo info{};

	std::vector<float> points(currentModel->pointNum * 3);
	for (size_t i = 0; i < points.size(); i++)
		points[i] = float(currentModel->points[i]);

	if (currentModel->Mesh) {
		iGameRenderer::TriangleInputStateInfo triInfo{};
		triInfo.positions = points.data();
		triInfo.positionSize = currentModel->pointNum * 3;
		const auto& colorManager = iGame::iGameModelColorManager::Instance();
		igIndex currentScalarIdx = colorManager->GetCurrentSelectedScalarIndex();
		//  if the current model has selected a scalar to show (idx != -1) , update
		//  the corresponding color data.
		if (~currentScalarIdx) {
			colorManager->SetScalarData(
				currentModel->DataSet->GetPointData()->GetScalars(currentScalarIdx),
				colorManager->GetCurrentScalarComponents());
			colorManager->InitScalarRange();
			colorManager->UpdateColorData();
			triInfo.colors = colorManager->GetColorData()->GetRawPointer();
		}
		else {
			UpdateCurrentModelColorMode(false);
		}
		info.triangleInfo = triInfo;
	}
	else {
		iGameRenderer::PointInputStateInfo pointInfo{};
		pointInfo.positions = points.data();
		pointInfo.positionSize = currentModel->pointNum * 3;
		const auto& colorManager = iGame::iGameModelColorManager::Instance();
		igIndex currentScalarIdx = colorManager->GetCurrentSelectedScalarIndex();
		//  if the current model has selected a scalar to show (idx != -1) , update
		//  the corresponding color data.
		if (~currentScalarIdx) {
			colorManager->SetScalarData(
				currentModel->DataSet->GetPointData()->GetScalars(currentScalarIdx),
				colorManager->GetCurrentScalarComponents());
			colorManager->InitScalarRange();
			colorManager->UpdateColorData();
			pointInfo.colors = colorManager->GetColorData()->GetRawPointer();
		}
		else {
			UpdateCurrentModelColorMode(false);
		}
		info.pointInfo = pointInfo;
	}

	UpdateRendererData(manager->GetCurrentModelIdx(), info);
}


void igQtModelDrawWidget::PlayAnimation_interpolate(int keyframe_0, float t) {
	auto& currentModel = manager->GetCurrentModel();
	if (currentModel == nullptr || !currentModel->haveTimeStep ||
		currentModel->ani_data->timeStepNum <= keyframe_0 + 1)
		return;
	auto& anidata = currentModel->ani_data;
	currentModel->DataSet = anidata->dataSets[keyframe_0];
	const auto& colorManager = iGame::iGameModelColorManager::Instance();
	igIndex currentScalarIdx = colorManager->GetCurrentSelectedScalarIndex();
	anidata->ProcessInterpolate(keyframe_0, t, currentScalarIdx);
	currentModel->points = anidata->interpolate_Points->GetRawPointer();
	iGameRenderer::TriangleInputStateInfo triInfo{};
	std::vector<float> points(currentModel->pointNum * 3);
	for (size_t i = 0; i < points.size(); i++)
		points[i] = float(currentModel->points[i]);
	triInfo.positions = points.data();
	triInfo.positionSize = currentModel->pointNum * 3;
	//  if the current model has selected a scalar to show (idx != -1) , update
	//  the corresponding color data.
	if (~currentScalarIdx) {
		colorManager->SetScalarData(anidata->interpolate_Scalar,
			colorManager->GetCurrentScalarComponents());
		colorManager->InitScalarRange();
		colorManager->UpdateColorData();
		triInfo.colors = colorManager->GetColorData()->GetRawPointer();
		//    info.colorSize = colorManager->GetColorData()->GetNumberOfValues();
	}
	else
		UpdateCurrentModelColorMode(false);

	iGameRenderer::VertexInputStateInfo info;
	info.triangleInfo = triInfo;
	UpdateRendererData(manager->GetCurrentModelIdx(), info);
}
void igQtModelDrawWidget::DrawSelectedPoint(iGame::iGameFloatArray* points) {
	auto _info = iGameRenderer::VertexInputStateInfo{};
	iGameRenderer::PointInputStateInfo pointInfo{};
	pointInfo.positions = points->GetRawPointer();
	pointInfo.positionSize = points->GetNumberOfValues();

	pointInfo.unifiedColor[0] = 1.0f;
	pointInfo.unifiedColor[1] = 0.2f;
	pointInfo.unifiedColor[2] = 0.8f;

	_info.pointInfo = pointInfo;
	UpdateRendererData(manager->GetCurrentModelIdx(), _info);
	//	AddRendererData(_info);
}

void igQtModelDrawWidget::DrawStreamline() {
	iGame::iGameDataSet* temSet = iGame::iGameDataSet::New();
	iGame::iGamePoints* temPoints = iGame::iGamePoints::New();
	iGame::iGamePointData* temData = iGame::iGamePointData::New();
	iGame::iGameFloatArray* ScalarData = iGame::iGameFloatArray::New();
	ScalarData->SetName("V");
	ScalarData->SetNumberOfComponents(3);
	temData->AddScalars(ScalarData);

	int numOfLines = manager->GetCurrentModel()->streamline.size();
	int numOfPoints = 0;
	int minOfPoints = 0;
	for (int i = 0; i < numOfLines; i++) {
		numOfPoints += manager->GetCurrentModel()->streamline[i].size();
		minOfPoints = std::min(minOfPoints, (int)manager->GetCurrentModel()->streamline[i].size());
	}
	float* streamline = new float[numOfPoints];
	int tem = 0;
	for (int i = 0; i < numOfLines; i++) {
		auto numOfPoints_tem = manager->GetCurrentModel()->streamline[i].size();
		for (int j = 0; j < numOfPoints_tem; j++) {

			streamline[tem] = manager->GetCurrentModel()->streamline[i][j];
			tem++;
			ScalarData->AddValue(manager->GetCurrentModel()->streamlineColor[i][j]);
			if (tem % 3 == 2)
			{
				temPoints->AddPoint(streamline[tem - 2], streamline[tem - 1], streamline[tem]);
			}
		}
	}
	iGameRenderer::PointInputStateInfo pointInfo;
	pointInfo.positions = manager->GetCurrentModel()->seedPointsOfstreamline;
	pointInfo.dataType = iGameRenderer::POSITION_ARRAY;
	pointInfo.positionSize = numOfLines * 3;
	pointInfo.unifiedColor[0] = 1.0f;
	pointInfo.unifiedColor[1] = 0.2f;
	pointInfo.unifiedColor[2] = 0.8f;

	iGameRenderer::LineInputStateInfo lineInfo;
	lineInfo.dataType = iGameRenderer::POSITION_ARRAY;
	lineInfo.positions = streamline;
	lineInfo.positionSize = numOfPoints;

	makeCurrent();
	glPointSize(100);
	doneCurrent();
	temSet->SetPoints(temPoints);
	temSet->SetPointData(temData);
	manager->InsertModel(manager->GetCurrentModelIdx() + 1);
	changeCurrentModel2Next();
	manager->GetCurrentModel()->DataSet = temSet;
	const auto& colorManager = iGame::iGameModelColorManager::Instance();
	colorManager->SetCurrentSelectedScalarIdx(0);
	igIndex currentScalarIdx = colorManager->GetCurrentSelectedScalarIndex();
	if (~currentScalarIdx) {
		colorManager->SetScalarData(temSet->GetPointData()->GetScalars(), 0);
		colorManager->InitScalarRange();
		//std::cout << colorManager->GetColorMapper()->GetRange()[0] << " " << colorManager->GetColorMapper()->GetRange()[1] << std::endl;
		colorManager->UpdateColorData();
		lineInfo.colors = colorManager->GetColorData()->GetRawPointer();
		//    info.colorSize = colorManager->GetColorData()->GetNumberOfValues();
	}
	else
		UpdateCurrentModelColorMode(false);
	changeCurrentModel2Last();
	iGameRenderer::VertexInputStateInfo info{};
	//iGameRenderer::TriangleInputStateInfo triInfo;
	info.pointInfo = pointInfo;
	info.lineInfo = lineInfo;
	//info.triangleInfo = triInfo;
	AddRendererData(info);
	Q_EMIT insertToModelListView(manager->GetCurrentModelIdx() + 1,
		QString("StreamTracer_0"));
}
void igQtModelDrawWidget::DrawStreamFace() {
	iGame::iGameDataSet* temSet = iGame::iGameDataSet::New();
	iGame::iGamePoints* temPoints = iGame::iGamePoints::New();
	iGame::iGamePointData* temData = iGame::iGamePointData::New();
	iGame::iGameFloatArray* ScalarData = iGame::iGameFloatArray::New();
	ScalarData->SetName("V");
	ScalarData->SetNumberOfComponents(3);
	temData->AddScalars(ScalarData);

	int numOfLines = manager->GetCurrentModel()->streamline.size();
	int numOfPoints = 0;
	int minOfPoints = 0;
	for (int i = 0; i < numOfLines - 1; i++) {
		numOfPoints += std::min(manager->GetCurrentModel()->streamline[i].size(), manager->GetCurrentModel()->streamline[i + 1].size());
	}
	float* streamline = new float[numOfPoints * 3];
	float* streamlineColor = new float[numOfPoints * 3];
	int tem1 = 0, tem2 = 0;
	for (int i = 0; i < numOfLines - 1; i++) {
		auto numOfPoints_tem = manager->GetCurrentModel()->streamline[i].size();
		minOfPoints = std::min(manager->GetCurrentModel()->streamline[i].size(), manager->GetCurrentModel()->streamline[i + 1].size());
		for (int j = 0; j < minOfPoints; j++) {

			if (j % 6 == 5) {
				streamlineColor[tem2++] = manager->GetCurrentModel()->streamlineColor[i][j - 5];
				streamlineColor[tem2++] = manager->GetCurrentModel()->streamlineColor[i][j - 4];
				streamlineColor[tem2++] = manager->GetCurrentModel()->streamlineColor[i][j - 3];
				streamline[tem1++] = manager->GetCurrentModel()->streamline[i][j - 5];
				streamline[tem1++] = manager->GetCurrentModel()->streamline[i][j - 4];
				streamline[tem1++] = manager->GetCurrentModel()->streamline[i][j - 3];

				streamlineColor[tem2++] = manager->GetCurrentModel()->streamlineColor[i + 1][j - 5];
				streamlineColor[tem2++] = manager->GetCurrentModel()->streamlineColor[i + 1][j - 4];
				streamlineColor[tem2++] = manager->GetCurrentModel()->streamlineColor[i + 1][j - 3];
				streamline[tem1++] = manager->GetCurrentModel()->streamline[i + 1][j - 5];
				streamline[tem1++] = manager->GetCurrentModel()->streamline[i + 1][j - 4];
				streamline[tem1++] = manager->GetCurrentModel()->streamline[i + 1][j - 3];

				streamlineColor[tem2++] = manager->GetCurrentModel()->streamlineColor[i][j - 2];
				streamlineColor[tem2++] = manager->GetCurrentModel()->streamlineColor[i][j - 1];
				streamlineColor[tem2++] = manager->GetCurrentModel()->streamlineColor[i][j];
				streamline[tem1++] = manager->GetCurrentModel()->streamline[i][j - 2];
				streamline[tem1++] = manager->GetCurrentModel()->streamline[i][j - 1];
				streamline[tem1++] = manager->GetCurrentModel()->streamline[i][j];

				streamlineColor[tem2++] = manager->GetCurrentModel()->streamlineColor[i][j - 2];
				streamlineColor[tem2++] = manager->GetCurrentModel()->streamlineColor[i][j - 1];
				streamlineColor[tem2++] = manager->GetCurrentModel()->streamlineColor[i][j];
				streamline[tem1++] = manager->GetCurrentModel()->streamline[i][j - 2];
				streamline[tem1++] = manager->GetCurrentModel()->streamline[i][j - 1];
				streamline[tem1++] = manager->GetCurrentModel()->streamline[i][j];

				streamlineColor[tem2++] = manager->GetCurrentModel()->streamlineColor[i + 1][j - 2];
				streamlineColor[tem2++] = manager->GetCurrentModel()->streamlineColor[i + 1][j - 1];
				streamlineColor[tem2++] = manager->GetCurrentModel()->streamlineColor[i + 1][j];
				streamline[tem1++] = manager->GetCurrentModel()->streamline[i + 1][j - 2];
				streamline[tem1++] = manager->GetCurrentModel()->streamline[i + 1][j - 1];
				streamline[tem1++] = manager->GetCurrentModel()->streamline[i + 1][j];

				streamlineColor[tem2++] = manager->GetCurrentModel()->streamlineColor[i + 1][j - 5];
				streamlineColor[tem2++] = manager->GetCurrentModel()->streamlineColor[i + 1][j - 4];
				streamlineColor[tem2++] = manager->GetCurrentModel()->streamlineColor[i + 1][j - 3];
				streamline[tem1++] = manager->GetCurrentModel()->streamline[i + 1][j - 5];
				streamline[tem1++] = manager->GetCurrentModel()->streamline[i + 1][j - 4];
				streamline[tem1++] = manager->GetCurrentModel()->streamline[i + 1][j - 3];
			}
			ScalarData->AddValue(manager->GetCurrentModel()->streamlineColor[i][j]);

		}
	}
	iGameRenderer::PointInputStateInfo pointInfo;
	pointInfo.positions = manager->GetCurrentModel()->seedPointsOfstreamline;
	pointInfo.dataType = iGameRenderer::POSITION_ARRAY;
	pointInfo.positionSize = numOfLines * 3;
	pointInfo.unifiedColor[0] = 1.0f;
	pointInfo.unifiedColor[1] = 0.2f;
	pointInfo.unifiedColor[2] = 0.8f;

	iGameRenderer::TriangleInputStateInfo TriInfo;
	TriInfo.dataType = iGameRenderer::POSITION_ARRAY;
	TriInfo.positions = streamline;
	TriInfo.positionSize = tem2;
	TriInfo.colors = streamlineColor;

	makeCurrent();
	glPointSize(100);
	doneCurrent();
	temSet->SetPoints(temPoints);
	temSet->SetPointData(temData);
	manager->InsertModel(manager->GetCurrentModelIdx() + 1);
	changeCurrentModel2Next();
	manager->GetCurrentModel()->DataSet = temSet;
	const auto& colorManager = iGame::iGameModelColorManager::Instance();
	colorManager->SetCurrentSelectedScalarIdx(0);
	igIndex currentScalarIdx = colorManager->GetCurrentSelectedScalarIndex();
	if (~currentScalarIdx) {
		colorManager->SetScalarData(temSet->GetPointData()->GetScalars(), 3);
		colorManager->InitScalarRange();
		colorManager->UpdateColorData();
		//lineInfo.colors = colorManager->GetColorData()->GetRawPointer();
		//    info.colorSize = colorManager->GetColorData()->GetNumberOfValues();
	}
	else
		UpdateCurrentModelColorMode(false);
	changeCurrentModel2Last();
	iGameRenderer::VertexInputStateInfo info;
	info.pointInfo = pointInfo;
	info.triangleInfo = TriInfo;
	AddRendererData(info);
	Q_EMIT insertToModelListView(manager->GetCurrentModelIdx() + 1,
		QString("StreamTracer_0"));
}
void igQtModelDrawWidget::UpdateStreamline() {
	iGame::iGameDataSet* temSet = iGame::iGameDataSet::New();
	iGame::iGamePoints* temPoints = iGame::iGamePoints::New();
	iGame::iGamePointData* temData = iGame::iGamePointData::New();
	iGame::iGameFloatArray* ScalarData = iGame::iGameFloatArray::New();
	ScalarData->SetName("V");
	ScalarData->SetNumberOfComponents(3);
	temData->AddScalars(ScalarData);

	int numOfLines = manager->GetCurrentModel()->streamline.size();
	int numOfPoints = 0;
	int minOfPoints = 0;
	for (int i = 0; i < numOfLines; i++) {
		numOfPoints += manager->GetCurrentModel()->streamline[i].size();
		minOfPoints = std::min(minOfPoints, (int)manager->GetCurrentModel()->streamline[i].size());
	}
	float* streamline = new float[numOfPoints];
	int tem = 0;
	for (int i = 0; i < numOfLines; i++) {
		auto numOfPoints_tem = manager->GetCurrentModel()->streamline[i].size();
		for (int j = 0; j < numOfPoints_tem; j++) {

			streamline[tem] = manager->GetCurrentModel()->streamline[i][j];
			tem++;
			ScalarData->AddValue(manager->GetCurrentModel()->streamlineColor[i][j]);
			if (tem % 3 == 2)
			{
				temPoints->AddPoint(streamline[tem - 2], streamline[tem - 1], streamline[tem]);
			}
		}
	}
	iGameRenderer::PointInputStateInfo pointInfo;
	pointInfo.positions = manager->GetCurrentModel()->seedPointsOfstreamline;
	pointInfo.dataType = iGameRenderer::POSITION_ARRAY;
	pointInfo.positionSize = numOfLines * 3;
	pointInfo.unifiedColor[0] = 1.0f;
	pointInfo.unifiedColor[1] = 0.2f;
	pointInfo.unifiedColor[2] = 0.8f;

	iGameRenderer::LineInputStateInfo lineInfo;
	lineInfo.dataType = iGameRenderer::POSITION_ARRAY;
	lineInfo.positions = streamline;
	lineInfo.positionSize = numOfPoints;

	makeCurrent();
	glPointSize(100);
	doneCurrent();
	temSet->SetPoints(temPoints);
	temSet->SetPointData(temData);
	manager->InsertModel(manager->GetCurrentModelIdx() + 1);
	changeCurrentModel2Next();
	manager->GetCurrentModel()->DataSet = temSet;
	const auto& colorManager = iGame::iGameModelColorManager::Instance();
	colorManager->SetCurrentSelectedScalarIdx(0);
	igIndex currentScalarIdx = colorManager->GetCurrentSelectedScalarIndex();
	if (~currentScalarIdx) {
		colorManager->SetScalarData(temSet->GetPointData()->GetScalars(), 3);
		colorManager->InitScalarRange();
		colorManager->UpdateColorData();
		lineInfo.colors = colorManager->GetColorData()->GetRawPointer();
		//    info.colorSize = colorManager->GetColorData()->GetNumberOfValues();
	}
	else
		UpdateCurrentModelColorMode(false);
	changeCurrentModel2Last();
	iGameRenderer::VertexInputStateInfo info;
	info.pointInfo = pointInfo;
	info.lineInfo = lineInfo;
	UpdateRendererData(manager->GetCurrentModelIdx() + 1, info);
}
void igQtModelDrawWidget::DrawEllipsoidGlyph()
{
	auto drawPoints = manager->GetCurrentModel()->EllipsoidGlyphPoints;
	auto drawIndices = manager->GetCurrentModel()->EllipsoidGlyphPointOrders;
	auto drawColors = manager->GetCurrentModel()->EllipsoidGlyphColors;
	iGameRenderer::TriangleInputStateInfo triangleInfo{};
	triangleInfo.dataType = iGameRenderer::POSITION_ELEMENT;
	triangleInfo.positions = drawPoints->GetRawPointer();
	triangleInfo.positionSize = drawPoints->GetNumberOfValues();
	triangleInfo.indices = reinterpret_cast<uint32_t*>(drawIndices->GetRawPointer());
	triangleInfo.indexSize = drawIndices->GetNumberOfValues();
	if (drawColors->GetNumberOfValues()) {
		triangleInfo.colors = drawColors->GetRawPointer();
	}
	else {
		UpdateCurrentModelColorMode(false);
	}
	iGameRenderer::VertexInputStateInfo info;
	info.triangleInfo = triangleInfo;
	AddRendererData(info);
}

void igQtModelDrawWidget::UpdateEllipsoidGlyph()
{
	auto drawPoints = manager->GetCurrentModel()->EllipsoidGlyphPoints;
	auto drawIndices = manager->GetCurrentModel()->EllipsoidGlyphPointOrders;
	auto drawColors = manager->GetCurrentModel()->EllipsoidGlyphColors;
	iGameRenderer::TriangleInputStateInfo triangleInfo{};
	triangleInfo.dataType = iGameRenderer::POSITION_ELEMENT;
	triangleInfo.positions = drawPoints->GetRawPointer();
	triangleInfo.positionSize = drawPoints->GetNumberOfValues();
	triangleInfo.indices = reinterpret_cast<uint32_t*>(drawIndices->GetRawPointer());
	triangleInfo.indexSize = drawIndices->GetNumberOfValues();
	if (drawColors->GetNumberOfValues()) {
		triangleInfo.colors = drawColors->GetRawPointer();
	}
	else {
		UpdateCurrentModelColorMode(false);
	}
	iGameRenderer::VertexInputStateInfo info;
	info.triangleInfo = triangleInfo;
	UpdateRendererData(manager->GetCurrentModelIdx() + 1, info);
}
void igQtModelDrawWidget::UpdateCurrentModel() {
	auto& currentModel = manager->GetCurrentModel();
	if (currentModel == nullptr)
		return;

	iGameRenderer::TriangleInputStateInfo triInfo{};
	triInfo.dataType = iGameRenderer::POSITION_ELEMENT;
	std::vector<float> points(currentModel->pointNum * 3);
	for (size_t i = 0; i < points.size(); i++)
		points[i] = float(currentModel->points[i]);
	triInfo.positions = points.data();
	triInfo.positionSize = currentModel->pointNum * 3;
	triInfo.colors = currentModel->color;
	triInfo.indices =
		reinterpret_cast<uint32_t*>(currentModel->RenderData->Tris),
		triInfo.indexSize = currentModel->RenderData->NumTris * 3;
	triInfo.quadDataType = iGameRenderer::POSITION_ELEMENT;
	triInfo.quadIndices =
		reinterpret_cast<uint32_t*>(currentModel->RenderData->Quads),
		triInfo.quadIndexSize = currentModel->RenderData->NumQuads * 4;

	iGameRenderer::VertexInputStateInfo info{};
	info.triangleInfo = triInfo;

	//  if user press (Solid Color) combo box, set the model 's color mode to
	//  false.
	if (iGame::iGameModelColorManager::Instance()
		->GetCurrentSelectedScalarIndex() == -1)
		UpdateCurrentModelColorMode(false);
	else {
		igOpenGLRenderer->changeActorColorMode(manager->GetCurrentModelIdx(), true);
	}

	UpdateRendererData(manager->GetCurrentModelIdx(), info);
}
void igQtModelDrawWidget::UpdataOpenglCutMode() {
	makeCurrent();
	QOpenGLFunctions* f = QOpenGLContext::currentContext()->functions();
	if (this->cutFlag) {
		auto planeData = igOpenGLRenderer->getInterActor()->getPlane();
		int planeNum = igOpenGLRenderer->getInterActor()->getPlaneSize();
		std::string name = "plane[0]";
		for (int i = 0; i < planeNum; i++) {
			name[6] = i + '0';
			igOpenGLRenderer->setShaderUnifomValue(name, planeData[i][0],
				planeData[i][1], planeData[i][2],
				planeData[i][3]);
			f->glEnable(GL_CLIP_DISTANCE0 + i);
		}
	}
	else {
		for (int i = 0; i < 6; i++) {
			f->glDisable(GL_CLIP_DISTANCE0 + i);
		}
	}
	doneCurrent();
}
void igQtModelDrawWidget::UpdateCutPlane(QVector<QVector4D>& _plane) {
	auto plane = this->igOpenGLRenderer->getInterActor()->getPlane();
	for (int i = 0; i < _plane.size(); i++) {
		plane[i] =
			igm::vec4(_plane[i][0], _plane[i][1], _plane[i][2], _plane[i][3]);
	}
	this->igOpenGLRenderer->getInterActor()->setPlaneSize(_plane.size());
	UpdataOpenglCutMode();
	update();
}

void igQtModelDrawWidget::UpdateCutFlag(bool flag) {
	this->cutFlag = flag;
	UpdataOpenglCutMode();
	update();
}
void igQtModelDrawWidget::UpdateEditModeToModelView() {
	this->igOpenGLRenderer->getInterActor()->setEditMode(
		iGameRenderer::EditMode::MODELVIEW);
}

void igQtModelDrawWidget::UpdateEditModeToPickItem() {
	this->igOpenGLRenderer->getInterActor()->setEditMode(
		iGameRenderer::EditMode::PICKITEM);
}

void igQtModelDrawWidget::UpdateCurrentModelColorMode(bool useColor) {
	UpdateActorColorMode(manager->GetCurrentModelIdx(), useColor);
}

void igQtModelDrawWidget::UpdateCurrentViewToXP() {
	igOpenGLRenderer->lookAtPositiveX();
	update();
}

void igQtModelDrawWidget::UpdateCurrentViewToXN() {
	igOpenGLRenderer->lookAtNegativeX();
	update();
}

void igQtModelDrawWidget::UpdateCurrentViewToYP() {
	igOpenGLRenderer->lookAtPositiveY();
	update();
}

void igQtModelDrawWidget::UpdateCurrentViewToYN() {
	igOpenGLRenderer->lookAtNegativeY();
	update();
}

void igQtModelDrawWidget::UpdateCurrentViewToZP() {
	igOpenGLRenderer->lookAtPositiveZ();
	update();
}

void igQtModelDrawWidget::UpdateCurrentViewToZN() {
	igOpenGLRenderer->lookAtNegativeZ();
	update();
}

#include <QFileDialog>
void igQtModelDrawWidget::SaveScreenShoot() {
	QImage currentFrameBufferImage = grabFramebuffer();
	QString path =
		QFileDialog::getExistingDirectory(this, "Choose directory to save.", "",
			QFileDialog::ShowDirsOnly |
			QFileDialog::DontResolveSymlinks) +
		'/' + QDateTime::currentDateTime().toString("yyyyMMddHHmmsszzz") +
		QString(".png");
	if (currentFrameBufferImage.save(path))
		std::cout << "Save path to " << path.toStdString() << '\n';
}