/**
 * @class   igQtModelDrawWidget
 * @brief   igQtModelDrawWidget's brief
 */

#pragma once

#include "igQtRenderWidget.h"
#include "iGameVectorD.h"
namespace iGame {
	class iGameManager;
	class iGameFloatArray;
}
class igQtColorBarWidget;
class igQtModelDrawWidget : public igQtRenderWidget {

	Q_OBJECT


		iGame::iGameManager* manager;
public:
	igQtModelDrawWidget(QWidget* parent = nullptr);
public:
	~igQtModelDrawWidget() override;

public:
	// igQtModelDrawWidget(QWidget *parent = nullptr);

	igQtColorBarWidget* getColorBarWidget() { return this->colorBarWidget; }
	void drawScene();

	void updateModelView();

	enum ViewStyle {
		SURFACEWITHEDGE,
		SURFACE,
		VOLUMEWITHEDGE,
		VOLUME,
		ALLPOINT,
		ALLEDGE,
		SURFACEPOINT,
		SURFACEEDGE
	};

public slots:
	void addRenderObject();

	void ChangeViewStyle(ViewStyle);

	void changeTargetModelVisible(int model_idx, bool visible);

	void changeCurrentModel2Next();

	void changeCurrentModel2Last();

	void PlayAnimation_snap(int keyframe);

	void PlayAnimation_interpolate(int keyframe_0, float t);

	void DrawSelectedPoint(iGame::iGameFloatArray*);

	void DrawStreamline();

	void DrawStreamFace();

	void UpdateStreamline();

	void DrawEllipsoidGlyph();

	void UpdateEllipsoidGlyph();

	void UpdateCurrentModel();

	void UpdateCutPlane(QVector<QVector4D>&);

	void UpdataOpenglCutMode();

	void UpdateCutFlag(bool);

	void UpdateEditModeToModelView();

	void UpdateEditModeToPickItem();

	void UpdateCurrentModelColorMode(bool useColor);

	void SaveScreenShoot();

	void SetPointSize(float) {

	}

	void SetLineSize(float) {

	}

	/*  P means positive, N means negative. */
	void UpdateCurrentViewToXP();
	void UpdateCurrentViewToXN();
	void UpdateCurrentViewToYP();
	void UpdateCurrentViewToYN();
	void UpdateCurrentViewToZP();
	void UpdateCurrentViewToZN();
protected:

	void mousePressEvent(QMouseEvent* event) override;

	void mouseReleaseEvent(QMouseEvent* event) override;

	void mouseMoveEvent(QMouseEvent* event) override;

	void wheelEvent(QWheelEvent* event) override;

public:

	void deleteModel();
	void deleteActor();
signals:
	void updateSelectedFramePlane();
	void updatePickRay(iGame::Vector3f, iGame::Vector3f);
	void insertToModelListView(int insertIdx, const QString& modelName);
private:
	igQtColorBarWidget* colorBarWidget;
	bool cutFlag = false;
	ViewStyle viewStyle;
};
