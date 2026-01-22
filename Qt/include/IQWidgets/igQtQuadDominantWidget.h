//
// Created by qjy on 2024/7/30.
//
#pragma once

#include <ui_quadDominantDialog.h>
#include <IQCore/igQtExportModule.h>
#include <IQCore/igQtMainWindow.h>

class IG_QT_MODULE_EXPORT igQtQuadDominantWidget : public QDockWidget {

	Q_OBJECT
public:
	igQtQuadDominantWidget(QWidget* parent = Q_NULLPTR);
	~igQtQuadDominantWidget() override;

public:

public:
private slots:
private:
	Ui_quadDominantDialog* ui;
	iGame::iGameInformationMap* info;
	igQtModelDrawWidget* rendererWidget;
	int qd_mode;
	int tri_layer;
	bool re_do_ang = false;
	bool re_keep_feature = true;
	double re_scale;
	double crease_angle;
	int size_mode;
	int fixed_scale_mode;
	double sf_inner_cons_th;
	double avl_sizeK;
	int smooth_iter;
	double smooth_step;
	double max_angle;
	double min_angle;
	double para_collision;
};

