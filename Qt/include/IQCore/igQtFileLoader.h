/**
 * @class   igQtFileLoader
 * @brief   igQtFileLoader's brief
 */

#pragma once
#include <QFileDialog>
#include <QString>
#include <IQCore/igQtExportModule.h>
class IG_QT_MODULE_EXPORT igQtFileLoader : public QObject {
	Q_OBJECT

public:
	igQtFileLoader(QObject* parent = nullptr);

	~igQtFileLoader() override;

public:
	void LoadFile();
	void OpenFile(std::string fileName);
	void SaveFile(); //保存
	void SaveFileAs();//另存为
	void SaveCurrentFileToRecentFile(QString file_name);
	void AddCurrentFileToRecentFilePath(QString lastPath);
	void InitRecentFilePaths();
	void InitRecentFileActions(std::vector<QString>);
	void UpdateRecentActionList();
	void UpdateIniFileInfo();
	QList<QAction*> GetRecentActionList() { return this->recentFileActionList; };
signals:

	void FinishReading();

	void AddFileToModelList(QString file_name);

	void LoadAnimationFile(std::vector<float>& timeValues);
protected:
	QList<QAction*> recentFileActionList;
	int maxFileNr = 10;
};
