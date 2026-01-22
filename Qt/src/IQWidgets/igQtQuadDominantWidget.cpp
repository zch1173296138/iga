//
// Created by qjy on 2024/7/30.
//

#include <IQWidgets/igQtQuadDominantWidget.h>
#include <IQWidgets/igQtModelDrawWidget.h>

igQtQuadDominantWidget::igQtQuadDominantWidget(QWidget* parent) : QDockWidget(parent), ui(new Ui::quadDominantDialog) {

	ui->setupUi(this);
	info = iGame::iGameInformationMap::New();
	rendererWidget = dynamic_cast<igQtMainWindow*>(parent)->rendererWidget;

	connect(ui->cb_qd_do_ang, &QCheckBox::stateChanged, this, [&](int state) {
		switch (state)
		{
		case Qt::CheckState::Checked:
			re_do_ang = true;
			break;
		case Qt::CheckState::Unchecked:
			re_do_ang = false;
			break;
		default:
			break;
		}
		});

	connect(ui->cb_qd_keep_feature, &QCheckBox::stateChanged, this, [&](int state) {
		switch (state)
		{
		case Qt::CheckState::Checked:
			re_keep_feature = true;
			break;
		case Qt::CheckState::Unchecked:
			re_keep_feature = false;
			break;
		default:
			break;
		}
		});

	connect(ui->applyPushButton, &QPushButton::clicked, this, [&](bool checked) {
		qd_mode = ui->ed_qd_mode->text().toInt();
		tri_layer = ui->ed_qd_tri_layer->text().toInt();
		re_scale = ui->ed_qd_size->text().toDouble();
		crease_angle = ui->ed_qd_crease_ang->text().toDouble();
		size_mode = ui->ed_qd_size_mode->text().toInt();
		sf_inner_cons_th = ui->ed_qd_inner_size_cons->text().toDouble();
		avl_sizeK = ui->ed_qd_avlSizeK->text().toDouble();
		smooth_iter = ui->ed_qd_smooth_iter->text().toDouble();
		smooth_step = ui->ed_qd_smooth_step->text().toDouble();
		max_angle = ui->ed_qd_max_ang->text().toDouble();
		min_angle = ui->ed_qd_min_ang->text().toDouble();
		para_collision = ui->ed_qd_para_collision->text().toDouble();
		fixed_scale_mode = ui->ed_qd_scale_mode->text().toInt();
		info->Add("qd_mode", qd_mode);
		info->Add("tri_layer", tri_layer);
		info->Add("re_scale", re_scale);
		info->Add("crease_angle", crease_angle);
		info->Add("size_mode", size_mode);
		info->Add("sf_inner_cons_th", sf_inner_cons_th);
		info->Add("avl_sizeK", avl_sizeK);
		info->Add("smooth_iter", smooth_iter);
		info->Add("smooth_step", smooth_step);
		info->Add("max_angle", max_angle);
		info->Add("min_angle", min_angle);
		info->Add("para_collision", para_collision);
		info->Add("fixed_scale_mode", fixed_scale_mode);
		info->Add("re_do_ang", re_do_ang);
		info->Add("re_keep_feature", re_keep_feature);
		info->Add("para_axis", 1e-8);
		info->Add("para_point", 0.05);
		info->Add("para_edge", 0.05);
		info->Add("para_innerTri", 1e-4);
		iGame::iGameManager::Instance()->ExecuteAlgorithm(iGame::QuadDominant::New(), info);
		rendererWidget->deleteActor();
		rendererWidget->addRenderObject();
		this->close();
		});

	connect(ui->closePushButton, &QPushButton::clicked, this, [&](bool checked) {this->close(); });

}

igQtQuadDominantWidget::~igQtQuadDominantWidget() {
	delete ui;
	delete info;
}

