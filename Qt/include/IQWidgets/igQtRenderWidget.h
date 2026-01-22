/**
 * @class   iGameQtGLFWWindow
 * @brief   Provides Qt window and context support  for external renderers
 */

#pragma once

#include <IQCore/igQtExportModule.h>

#include <QOpenGLExtraFunctions>
#include <QOpenGLWidget>

namespace iGameRenderer {
	class OpenGLRenderer;
	struct VertexInputStateInfo;
} // namespace iGameRenderer
class IG_QT_MODULE_EXPORT igQtRenderWidget : public QOpenGLWidget,
	protected QOpenGLExtraFunctions {

	Q_OBJECT
protected:
	void initializeGL() override;

	void resizeGL(int w, int h) override;

	void paintGL() override;

public:
	igQtRenderWidget(QWidget* parent = nullptr);

	~igQtRenderWidget() override;

public:
public slots:

	void AddRendererData(const iGameRenderer::VertexInputStateInfo& info);

	void UpdateRendererData(int idx, const iGameRenderer::VertexInputStateInfo& info);

	void AddRendererData(float* pos_point, int pos_num, float* color_point,
		int color_num, float* normal_point, int normal_num,
		float* texture_point, int texture_num,
		float* singlePoint_point, int singlePointsNum,
		float* singleLines_point, int singleLinesNum,
		uint32_t* triIndices_point, int triIndices_num,
		uint32_t* quadIndices_point, int quadIndices_num,
		uint32_t* LinesIndices_point, int LinesIndices_num);

	void UpdateActorColorMode(int idx, bool drawColor);

	void UpdateRendererData(
		int idx, float* pos_point, int pos_num, float* color_point = nullptr,
		int color_num = 0, float* normal_point = nullptr, int normal_num = 0,
		float* texture_point = nullptr, int texture_num = 0,
		float* singlePoint_point = nullptr, int singlePointsNum = 0,
		float* singleLines_point = nullptr, int singleLinesNum = 0,
		uint32_t* triIndices_point = nullptr, int triIndices_num = 0,
		uint32_t* quadIndices_point = nullptr, int quadIndices_num = 0,
		uint32_t* LinesIndices_point = nullptr, int LinesIndices_num = 0);
	void AddRendererData(float* single_points_point, int points_num);

	void AddRendererData(float* pos_point, int pos_num,
		uint32_t* triIndices_point, int triIndices_num);

	void AddRendererData(float* pos_point, int pos_num,
		uint32_t* triIndices_point, int triIndices_num,
		uint32_t* quadIndices_point, int quadIndices_num);

	void AddRendererData(float* pos_point, int pos_num, float* color_point,
		int color_num, uint32_t* triIndices_point,
		int triIndices_num, uint32_t* quadIndices_point,
		int quadIndices_num);

	void AddRendererData(float* pos_point, int pos_num, float* color_point,
		int color_num, float* normal_point, int normal_num,
		uint32_t* triIndices_point, int triIndices_num,
		uint32_t* quadIndices_point, int quadIndices_num);

	void AddRendererData(float* pos_point, int pos_num, float* color_point,
		int color_num, float* normal_point, int normal_num,
		float* texture_point, int texture_num,
		uint32_t* triIndices_point, int triIndices_num,
		uint32_t* quadIndices_point, int quadIndices_num);

	void AddRendererData(float* pos_point, int pos_num, float* singlePoints,
		int singlePointsNum, uint32_t* triIndices_point,
		int triIndices_num);

protected:
public:
	QOpenGLContext* glContext = nullptr;
	iGameRenderer::OpenGLRenderer* igOpenGLRenderer = nullptr;

};
