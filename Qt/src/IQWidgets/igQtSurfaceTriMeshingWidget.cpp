//
// Created by qjy on 2024/7/30.
//

#include <IQWidgets/igQtSurfaceTriMeshingWidget.h>
#include <IQWidgets/igQtModelDrawWidget.h>

igQtSurfaceTriMeshingWidget::igQtSurfaceTriMeshingWidget(QWidget* parent) : QDockWidget(parent), ui(new Ui::surfaceTriMeshingDialog) {

	ui->setupUi(this);
	info = iGame::iGameInformationMap::New();
	rendererWidget = dynamic_cast<igQtMainWindow*>(parent)->rendererWidget;

	connect(ui->applyPushButton, &QPushButton::clicked, this, [&](bool checked) {
		meshAlgorithm = ui->ed_meshAlgorithm->text().toInt();
		if (meshAlgorithm <= 0)
			meshAlgorithm = 6;
		meshSizeFactor = ui->ed_meshSize->text().toDouble();
		if (meshSizeFactor <= 0)
			meshSizeFactor = 0.2;
		meshSizeFromCurvature = ui->ed_meshCurvature->text().toDouble();
		info->Add("MeshAlgorithm", meshAlgorithm);
		info->Add("MeshSizeFactor", meshSizeFactor);
		info->Add("MeshSizeFromCurvature", meshSizeFromCurvature);
		iGame::iGameManager::Instance()->ExecuteAlgorithm(iGame::iGameSurfaceTriMeshing::New(), info);
		rendererWidget->deleteActor();
		rendererWidget->addRenderObject();
		this->close();
		});

	connect(ui->closePushButton, &QPushButton::clicked, this, [&](bool checked) {this->close(); });

}

igQtSurfaceTriMeshingWidget::~igQtSurfaceTriMeshingWidget() {
	delete ui;
	delete info;
}

