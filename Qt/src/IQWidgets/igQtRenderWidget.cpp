//
// Created by m_ky on 2024/4/18.
//

/**
 * @class   iGameQtGLFWWindow
 * @brief   iGameQtGLFWWindow's brief
 */
#include <IQWidgets/igQtRenderWidget.h>
#include <iGameRenderer.h>
#include <qdebug.h>
igQtRenderWidget::igQtRenderWidget(QWidget* parent) : QOpenGLWidget(parent) {
	igOpenGLRenderer = new iGameRenderer::OpenGLRenderer();
}

igQtRenderWidget::~igQtRenderWidget() {
	makeCurrent();
	igOpenGLRenderer->clean();
	delete igOpenGLRenderer;
	doneCurrent();
}

void igQtRenderWidget::initializeGL() {
	igOpenGLRenderer->initialize();


	//    float pointPosition[6] = {1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f};
	//    float linePosition[12] = {0.0f, 0.5f, 0.0f, 0.0f, -0.5f, 0.0f,
	//                              0.5f, 0.0f, 0.0f, 0.0f, 0.5f,  0.0f};
	//    float lineColor[12] = {1.0f, 0.5f, 0.0f, 0.5f, 0.2f, 0.0f,
	//                              0.5f, 0.0f, 0.0f, 0.0f, 0.5f,  0.0f};
	//    float triPosition[12] = {0.0f, 0.5f, 0.0f, -0.5f, 0.0f,  0.0f,
	//                             0.5f, 0.0f, 0.0f, 0.0f,  -0.5f, 0.0f};
	////    float
	//
	//
	//    uint32_t pointIndices[2] = {0, 1};
	//    uint32_t lineIndices[2] = {0, 1};
	//    uint32_t triIndices[3] = {0, 1, 2};
	//    uint32_t quadIndices[4] = {0, 1, 3, 2};
	//    //  iGameRenderer::PointInputStateInfo pointInfo;
	//    //  pointInfo.dataType = iGameRenderer::DataType::POSITION_ARRAY;
	//    //  pointInfo.positions = pointPosition;
	//    //  pointInfo.positionSize = 6;
	//
	//    iGameRenderer::PointInputStateInfo pointInfo;
	//    pointInfo.dataType = iGameRenderer::DataType::POSITION_ELEMENT;
	//    pointInfo.positions = pointPosition;
	//    pointInfo.positionSize = 6;
	//    pointInfo.indices = pointIndices;
	//    pointInfo.indexSize = 2;
	//
	//    //  iGameRenderer::LineInputStateInfo lineInfo;
	//    //  lineInfo.dataType = iGameRenderer::DataType::POSITION_ARRAY;
	//    //  lineInfo.positions = linePosition;
	//    //  lineInfo.positionSize = 6;
	//    iGameRenderer::LineInputStateInfo lineInfo;
	//    lineInfo.dataType = iGameRenderer::DataType::POSITION_ELEMENT;
	//    lineInfo.positions = linePosition;
	//    lineInfo.colors = lineColor;
	//    lineInfo.positionSize = 6;
	//    lineInfo.indices = lineIndices;
	//    lineInfo.indexSize = 2;
	//
	//    //  iGameRenderer::TriangleInputStateInfo triInfo;
	//    //  triInfo.dataType = iGameRenderer::DataType::POSITION_ARRAY;
	//    //  triInfo.positions = triPosition;
	//    //  triInfo.positionSize = 9;
	//    iGameRenderer::TriangleInputStateInfo triInfo;
	//    triInfo.positions = triPosition;
	//    triInfo.positionSize = 12;
	//    //  triInfo.dataType = iGameRenderer::DataType::POSITION_ELEMENT;
	//    //  triInfo.indices = triIndices;
	//    //  triInfo.indexSize = 3;
	//    triInfo.quadDataType = iGameRenderer::DataType::POSITION_ARRAY;
	//    triInfo.quadIndices = quadIndices;
	//    triInfo.quadIndexSize = 4;
	//
	//    iGameRenderer::VertexInputStateInfo info;
	////    info.pointInfo = pointInfo;
	//    info.lineInfo = lineInfo;
	////    info.triangleInfo = triInfo;
	//
	//    AddRendererData(info);
	//
	////    makeCurrent();
	//////      auto pointIndex = igOpenGLRenderer->addPointSet(0, pointInfo);
	////    //  igOpenGLRenderer->removePointSet(0, pointIndex);
	////
	////    //  auto lineIndex = igOpenGLRenderer->addLineSet(0, lineInfo);
	////    //  igOpenGLRenderer->removeLineSet(0, lineIndex);
	////
	////    //  auto triIndex = igOpenGLRenderer->addTriangleSet(0, triInfo);
	////    //  igOpenGLRenderer->removeTriangleSet(0, triIndex);
	////    doneCurrent();

	update();

}

void igQtRenderWidget::resizeGL(int w, int h) {
	auto ratio = this->devicePixelRatio();
	//  qDebug() << "ratio " << ratio;
	  // OpenGL need resize viewport and draw new frame
	igOpenGLRenderer->resize(width(), height(), ratio);
}

void igQtRenderWidget::paintGL() { igOpenGLRenderer->draw(); }

void igQtRenderWidget::AddRendererData(const iGameRenderer::VertexInputStateInfo& info) {
	makeCurrent();
	//  std::cout << info.triangleInfo.has_value() << ' ' << info.pointInfo.has_value() << ' ' << info.lineInfo.has_value()  << '\n';
	bool useColor = false;
	if ((info.triangleInfo.has_value() && info.triangleInfo->colors != nullptr) ||
		(info.pointInfo.has_value() && info.pointInfo->colors != nullptr) ||
		(info.lineInfo.has_value() && info.lineInfo->colors != nullptr)) useColor = true;
	else useColor = false;
	igOpenGLRenderer->addActor(info, true, useColor);
	doneCurrent();
	update();
}

void igQtRenderWidget::UpdateRendererData(
	int idx, const iGameRenderer::VertexInputStateInfo& info) {
	makeCurrent();
	igOpenGLRenderer->updateActorData(idx, info);
	if ((info.triangleInfo.has_value() && info.triangleInfo->colors != nullptr) ||
		(info.pointInfo.has_value() && info.pointInfo->colors != nullptr) ||
		(info.lineInfo.has_value() && info.lineInfo->colors != nullptr)) igOpenGLRenderer->changeActorColorMode(idx, true);
	else igOpenGLRenderer->changeActorColorMode(idx, false);
	doneCurrent();
	update();
}

void igQtRenderWidget::AddRendererData(
	float* pos_point, int pos_num, float* color_point, int color_num,
	float* normal_point, int normal_num, float* texture_point, int texture_num,
	float* singlePoint_point, int singlePointsNum, float* singleLines_point,
	int singleLinesNum, uint32_t* triIndices_point, int triIndices_num,
	uint32_t* quadIndices_point, int quadIndices_num,
	uint32_t* LinesIndices_point, int LinesIndices_num) {

	iGameRenderer::PointInputStateInfo pointInfo;
	if (singlePoint_point == nullptr) {
		pointInfo.dataType = iGameRenderer::DataType::POSITION_NULL;
	}
	else {
		pointInfo.dataType = iGameRenderer::DataType::POSITION_ARRAY;
		pointInfo.positions = singlePoint_point;
		pointInfo.positionSize = singlePointsNum;
	}

	iGameRenderer::LineInputStateInfo lineInfo;

	if (LinesIndices_point != nullptr) {
		lineInfo.dataType = iGameRenderer::DataType::POSITION_ELEMENT;
		lineInfo.positions = pos_point;
		lineInfo.positionSize = pos_num;
		lineInfo.indices = LinesIndices_point;
		lineInfo.indexSize = LinesIndices_num;
	}
	if (singleLines_point != nullptr) {
		lineInfo.dataType = iGameRenderer::DataType::POSITION_ARRAY;
		lineInfo.positions = singleLines_point;
		lineInfo.positionSize = singleLinesNum;
	}
	//if (singleLines_point == nullptr) {
	//  lineInfo.dataType = iGameRenderer::DataType::POSITION_NULL;
	//} else {
	//  lineInfo.positions = singleLines_point;
	//  lineInfo.positionSize = singleLinesNum;
	//  if (LinesIndices_point != nullptr) {
	//    lineInfo.dataType = iGameRenderer::DataType::POSITION_ELEMENT;
	//    lineInfo.indices = LinesIndices_point;
	//    lineInfo.indexSize = LinesIndices_num;
	//  } else {
	//    lineInfo.dataType = iGameRenderer::DataType::POSITION_ARRAY;
	//  }
	//}

	iGameRenderer::TriangleInputStateInfo triInfo;
	if (pos_point == nullptr) {
		triInfo.dataType = iGameRenderer::DataType::POSITION_NULL;
		triInfo.quadDataType = iGameRenderer::DataType::POSITION_NULL;
	}
	else {
		triInfo.positions = pos_point;
		triInfo.positionSize = pos_num;
		triInfo.colors = color_point;
		triInfo.normals = normal_point;
		triInfo.textures = texture_point;
		if (triIndices_point != nullptr) {
			triInfo.dataType = iGameRenderer::DataType::POSITION_ELEMENT;
			triInfo.indices = triIndices_point;
			triInfo.indexSize = triIndices_num;
		}
		else {
			// has a bug in this, can not use POSITION_ARRAY
			triInfo.dataType = iGameRenderer::DataType::POSITION_NULL;
		}

		// quad
		if (quadIndices_point != nullptr) {
			triInfo.quadDataType = iGameRenderer::DataType::POSITION_ELEMENT;
			triInfo.quadIndices = quadIndices_point;
			triInfo.quadIndexSize = quadIndices_num;
		}
		else {
			// has a bug in this, can not use POSITION_ARRAY
			triInfo.quadDataType = iGameRenderer::DataType::POSITION_NULL;
		};
	}

	iGameRenderer::VertexInputStateInfo vertexInputInfo{};
	vertexInputInfo.pointInfo = pointInfo;
	vertexInputInfo.lineInfo = lineInfo;
	vertexInputInfo.triangleInfo = triInfo;

	makeCurrent();
	igOpenGLRenderer->addActor(vertexInputInfo, true);
	doneCurrent();
	update();
}

void igQtRenderWidget::UpdateRendererData(
	int idx, float* pos_point, int pos_num, float* color_point, int color_num,
	float* normal_point, int normal_num, float* texture_point, int texture_num,
	float* singlePoint_point, int singlePointsNum, float* singleLines_point,
	int singleLinesNum, uint32_t* triIndices_point, int triIndices_num,
	uint32_t* quadIndices_point, int quadIndices_num,
	uint32_t* LinesIndices_point, int LinesIndices_num) {
	iGameRenderer::PointInputStateInfo pointInfo{};
	bool useColor = color_num;

	if (singlePoint_point == nullptr) {
		pointInfo.dataType = iGameRenderer::DataType::POSITION_NULL;
	}
	else {
		pointInfo.dataType = iGameRenderer::DataType::POSITION_ARRAY;
		pointInfo.positions = singlePoint_point;
		pointInfo.positionSize = singlePointsNum;
	}

	iGameRenderer::LineInputStateInfo lineInfo{};
	if (singleLines_point == nullptr) {
		lineInfo.dataType = iGameRenderer::DataType::POSITION_NULL;
	}
	else {
		lineInfo.positions = singleLines_point;
		lineInfo.positionSize = singleLinesNum;
		if (lineInfo.indices != nullptr) {
			lineInfo.dataType = iGameRenderer::DataType::POSITION_ELEMENT;
			lineInfo.indices = LinesIndices_point;
			lineInfo.indexSize = LinesIndices_num;
		}
		else {
			lineInfo.dataType = iGameRenderer::DataType::POSITION_ARRAY;
		}
	}

	iGameRenderer::TriangleInputStateInfo triInfo{};
	if (pos_point == nullptr) {
		triInfo.dataType = iGameRenderer::DataType::POSITION_NULL;
		triInfo.quadDataType = iGameRenderer::DataType::POSITION_NULL;
	}
	else {
		triInfo.positions = pos_point;
		triInfo.positionSize = pos_num;
		triInfo.colors = color_point;
		triInfo.normals = normal_point;
		triInfo.textures = texture_point;
		if (triIndices_point != nullptr) {
			triInfo.dataType = iGameRenderer::DataType::POSITION_ELEMENT;
			triInfo.indices = triIndices_point;
			triInfo.indexSize = triIndices_num;
		}
		else {
			// has a bug in this, can not use POSITION_ARRAY
			triInfo.dataType = iGameRenderer::DataType::POSITION_NULL;
		}

		// quad
		if (quadIndices_point != nullptr) {
			triInfo.quadDataType = iGameRenderer::DataType::POSITION_ELEMENT;
			triInfo.quadIndices = quadIndices_point;
			triInfo.quadIndexSize = quadIndices_num;
		}
		else {
			// has a bug in this, can not use POSITION_ARRAY
			triInfo.quadDataType = iGameRenderer::DataType::POSITION_NULL;
		};
	}

	iGameRenderer::VertexInputStateInfo vertexInputInfo{};
	vertexInputInfo.pointInfo = pointInfo;
	vertexInputInfo.lineInfo = lineInfo;
	vertexInputInfo.triangleInfo = triInfo;

	makeCurrent();
	igOpenGLRenderer->updateActorData(idx, vertexInputInfo);
	igOpenGLRenderer->changeActorColorMode(idx, useColor);
	doneCurrent();
	update();
}
void igQtRenderWidget::AddRendererData(float* single_points_point, int points_num) {
	AddRendererData(nullptr, 0,
		nullptr, 0,
		nullptr, 0,
		nullptr, 0,
		single_points_point, points_num,
		nullptr, 0,
		nullptr, 0,
		nullptr, 0,
		nullptr, 0);
}


void igQtRenderWidget::AddRendererData(float* pos_point, int pos_num,
	uint32_t* triIndices_point,
	int triIndices_num) {
	AddRendererData(pos_point, pos_num,
		nullptr, 0,
		nullptr, 0,
		nullptr, 0,
		nullptr, 0,
		nullptr, 0,
		triIndices_point, triIndices_num,
		nullptr, 0,
		nullptr, 0);
}

void igQtRenderWidget::AddRendererData(float* pos_point, int pos_num,
	uint32_t* triIndices_point,
	int triIndices_num,
	uint32_t* quadIndices_point,
	int quadIndices_num) {
	AddRendererData(pos_point, pos_num, nullptr, 0, nullptr, 0, nullptr, 0,
		nullptr, 0, nullptr, 0, triIndices_point, triIndices_num,
		quadIndices_point, quadIndices_num, nullptr, 0);
}

void igQtRenderWidget::AddRendererData(float* pos_point, int pos_num,
	float* color_point, int color_num,
	uint32_t* triIndices_point,
	int triIndices_num,
	uint32_t* quadIndices_point,
	int quadIndices_num) {
	AddRendererData(pos_point, pos_num, color_point, color_num, nullptr, 0,
		nullptr, 0, nullptr, 0, nullptr, 0, triIndices_point,
		triIndices_num, quadIndices_point, quadIndices_num, nullptr,
		0);
}

void igQtRenderWidget::AddRendererData(
	float* pos_point, int pos_num, float* color_point, int color_num,
	float* normal_point, int normal_num, uint32_t* triIndices_point,
	int triIndices_num, uint32_t* quadIndices_point, int quadIndices_num) {
	AddRendererData(pos_point, pos_num, color_point, color_num, normal_point,
		normal_num, nullptr, 0, nullptr, 0, nullptr, 0,
		triIndices_point, triIndices_num, quadIndices_point,
		quadIndices_num, nullptr, 0);
}

void igQtRenderWidget::AddRendererData(
	float* pos_point, int pos_num, float* color_point, int color_num,
	float* normal_point, int normal_num, float* texture_point, int texture_num,
	uint32_t* triIndices_point, int triIndices_num, uint32_t* quadIndices_point,
	int quadIndices_num) {
	AddRendererData(pos_point, pos_num, color_point, color_num, normal_point,
		normal_num, texture_point, texture_num, nullptr, 0, nullptr,
		0, triIndices_point, triIndices_num, quadIndices_point,
		quadIndices_num, nullptr, 0);
}

void igQtRenderWidget::AddRendererData(float* pos_point, int pos_num,
	float* singlePoints, int singlePointsNum,
	uint32_t* triIndices_point,
	int triIndices_num) {
	AddRendererData(pos_point, pos_num, nullptr, 0, nullptr, 0, nullptr, 0,
		singlePoints, singlePointsNum, nullptr, 0, triIndices_point,
		triIndices_num, nullptr, 0, nullptr, 0);
}

void igQtRenderWidget::UpdateActorColorMode(int idx, bool drawColor) {
	igOpenGLRenderer->changeActorColorMode(idx, drawColor);
}


