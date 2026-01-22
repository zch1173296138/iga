//
// Created by m_ky on 2024/4/22.
//
/**
 * @class   igQtFileLoader
 * @brief   igQtFileLoader's brief
 */
#include <cstring>

#include <IQCore/igQtFileLoader.h>
#include <iGameManager.h>
#include <iGameFileIO.h>
#include <QCoreApplication.h>
#include <qsettings.h>
#include <qdebug.h>
#include <qaction.h>
igQtFileLoader::igQtFileLoader(QObject* parent) : QObject(parent) {
	InitRecentFilePaths();
}

igQtFileLoader::~igQtFileLoader() {
}

void igQtFileLoader::LoadFile() {
	std::string filePath = QFileDialog::getOpenFileName(nullptr, "Load file", "", "ALL FIle(*.obj *.off *.stl *.ply *.vtk *.mesh *.pvd *.vts *.vtu *.vtm *.cgns *.msh *.igs *.iges *.stp *.step)").toStdString();
	//    qDebug() << QFileDialog::getOpenFileName(nullptr, "Load file", "", "ALL FIle(*.obj *.off *.stl *.vtk *.mesh *.pvd *.vts)");
	this->OpenFile(filePath);
}
void igQtFileLoader::OpenFile(std::string filePath)
{
	if (filePath.empty()) return;
	std::string fileSuffix;
	const char* pos = strrchr(filePath.data(), '.');
	if (pos != nullptr) {
		const char* fileEnd = filePath.data() + filePath.size();;
		fileSuffix = std::string(pos + 1, fileEnd);
	}
	else {
		std::cout << "Fail to Read this file without the fileSuffix.\n";
	}

	if (fileSuffix == "pvd" || fileSuffix == "vtm") {
		iGame::iGameAnimationData* animationData = iGame::iGameAnimationData::New();
		iGame::iGameFileIO::ReadAnimationFile(animationData, filePath);
		iGame::iGameManager::Instance()->Register(animationData);
		auto& timeValues = iGame::iGameManager::Instance()->GetCurrentModel()->ani_data->timeSteps;
		if (!timeValues.empty()) Q_EMIT LoadAnimationFile(timeValues);
	}
	else {
		iGame::iGameDataSet* DataSet = iGame::iGameDataSet::New();
		iGame::iGameFileIO::ReadFileToDataSet(DataSet, filePath);
		iGame::iGameManager::Instance()->Register(DataSet);
	}
	iGame::iGameManager::Instance()->GetCurrentModel()->filePath = filePath;
	this->SaveCurrentFileToRecentFile(QString::fromStdString(filePath));
	Q_EMIT FinishReading();
	Q_EMIT AddFileToModelList(QString(filePath.substr(filePath.find_last_of('/') + 1).c_str()));

}

void igQtFileLoader::SaveFile() {
	auto currentModel = iGame::iGameManager::Instance()->GetCurrentModel();
	if (currentModel == nullptr)return;
	if (!iGame::iGameFileIO::WriteDataSetToFile(currentModel->DataSet, currentModel->filePath)) {
		igDebug("Save File Error\n");
	}

}
void igQtFileLoader::SaveFileAs() {
	auto currentModel = iGame::iGameManager::Instance()->GetCurrentModel();
	if (currentModel == nullptr)return;
	std::string filePath = QFileDialog::getSaveFileName(nullptr, "Save file as ", "", "Surface Mesh(*.obj *.off *.stl *.vtk);;Volume Mesh(*.mesh *.vtk *.ex2 *.e *.pvd *.vts)").toStdString();
	if (filePath.empty()) {
		igDebug("Could not save file with error file path\n");
		return;
	}
	if (!iGame::iGameFileIO::WriteDataSetToFile(currentModel->DataSet, filePath)) {
		igDebug("Save File Error\n");
	}
}

void igQtFileLoader::SaveCurrentFileToRecentFile(QString path)
{
	if (path.isEmpty())
		return;
	for (int i = 0; i < recentFileActionList.size(); i++) {
		if (recentFileActionList.at(i)->data() == path) {
			delete recentFileActionList.at(i);
			recentFileActionList.removeAt(i);
			break;
		}
	}
	AddCurrentFileToRecentFilePath(path);
	UpdateIniFileInfo();
	return;
}
void igQtFileLoader::AddCurrentFileToRecentFilePath(QString filePath)
{
	auto recentFileActions = this->GetRecentActionList();
	QAction* recentFileAction = nullptr;
	recentFileAction = new QAction(this);
	recentFileAction->setText(filePath);
	recentFileAction->setData(filePath);
	recentFileAction->setVisible(true);
	connect(recentFileAction, &QAction::triggered, this, [=]() {
		this->OpenFile(filePath.toStdString());
		});
	this->recentFileActionList.append(recentFileAction);
	UpdateRecentActionList();
}
void igQtFileLoader::UpdateIniFileInfo()
{
	//为了能记住上次打开的路径
	QSettings setting(QCoreApplication::applicationDirPath() + "/config/savePath.ini", QSettings::IniFormat);
	int num = this->recentFileActionList.size();
	int idx = 0;
	for (int i = 0; i < num; i++) {
		if (recentFileActionList.at(i)->isVisible()) {
			idx++;
			QString name = "LastFilePath" + QString::fromStdString(std::to_string(idx));
			setting.setValue(name, this->recentFileActionList[i]->data());
		}
	}
}
void igQtFileLoader::InitRecentFilePaths()
{
	QString path = QCoreApplication::applicationDirPath() + "/config/savePath.ini";
	QFile* file = new QFile(this);
	std::vector<QString>FilePaths;
	file->setFileName(path);
	if (!file->open(QIODevice::ReadOnly)) {
		return;
	}
	while (!file->atEnd()) {
		QString str = file->readLine();
		//std::cout << str.toStdString()<< std::endl;
		if (str.toStdString().find('=') == std::string::npos)continue;
		QStringList list = str.split("=");
		if (!list.isEmpty()) {
			FilePaths.emplace_back(list.at(1).trimmed());
		}
	}
	file->close();
	delete file;
	InitRecentFileActions(FilePaths);
}


void igQtFileLoader::InitRecentFileActions(std::vector<QString> FilePaths)
{
	QAction* recentFileAction = nullptr;
	for (int i = 0; i < FilePaths.size(); i++) {
		recentFileAction = new QAction(this);
		recentFileAction->setText(FilePaths[i]);
		recentFileAction->setData(FilePaths[i]);
		recentFileAction->setVisible(false);
		connect(recentFileAction, &QAction::triggered, this, [=]() {
			this->OpenFile(FilePaths[i].toStdString());
			});
		this->recentFileActionList.append(recentFileAction);
	}
	UpdateRecentActionList();
	return;
}
void igQtFileLoader::UpdateRecentActionList() {
	int st = this->recentFileActionList.size() - 1;;
	int ed = std::max(st - maxFileNr + 1, 0);
	for (int i = st; i >= ed; i--) {
		this->recentFileActionList.at(i)->setVisible(true);

	}
	for (int i = ed - 1; i >= 0; i--) {
		this->recentFileActionList.at(i)->setVisible(false);
	}
	return;
}
