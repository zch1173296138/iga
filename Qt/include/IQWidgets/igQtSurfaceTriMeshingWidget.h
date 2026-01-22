//
// Created by qjy on 2024/7/30.
//
#pragma once

#include <ui_surfaceTriMeshingDialog.h>
#include <IQCore/igQtExportModule.h>
#include <IQCore/igQtMainWindow.h>

class IG_QT_MODULE_EXPORT igQtSurfaceTriMeshingWidget : public QDockWidget {

	Q_OBJECT
public:
	igQtSurfaceTriMeshingWidget(QWidget* parent = Q_NULLPTR);
	~igQtSurfaceTriMeshingWidget() override;

public:

public:
private slots:
private:
	Ui_surfaceTriMeshingDialog* ui;
	iGame::iGameInformationMap* info;
	igQtModelDrawWidget* rendererWidget;
	int meshAlgorithm;
	double meshSizeFactor;
	double meshSizeFromCurvature;
};

