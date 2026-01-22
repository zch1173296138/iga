/**
 * @class   igQtMainWindow
 * @brief   igQtMainWindow's brief
 */

#ifndef OPENIGAME_IGQTMAINWINDOW_H
#define OPENIGAME_IGQTMAINWINDOW_H
#include <ui_iGameQtMainWindow.h>
#if __linux__
#include <QtGui>
#include <QTabWidget>
#else
#include <QtGUI/QtGui>
#include <QtWidgets/Qtabwidget.h>
#endif
#include <QtWidgets/QMainWindow>

#include <IQCore/igQtExportModule.h>

class igQtModelDrawWidget;
class igQtFileLoader;

class igQtColorManagerWidget;
class igQtFilterDialogDockWidget;
class igQtProgressBarWidget;
class IG_QT_MODULE_EXPORT igQtMainWindow : public QMainWindow {
	Q_OBJECT
public:
	igQtMainWindow(QWidget* parent = Q_NULLPTR);
	~igQtMainWindow() override;

public:
	void initToolbarComponent();
	void initAllComponents();
	void initAllDockWidgetConnectWithAction();
	void initAllMySignalConnections();
	void initAllFilters();


public:
	igQtModelDrawWidget* rendererWidget;
	igQtFileLoader* fileLoader;

	igQtColorManagerWidget* ColorManagerWidget;
	igQtFilterDialogDockWidget* filterDialogDockWidget;

	igQtProgressBarWidget* progressBarWidget;
	QComboBox* viewStyleCombox;

private slots:
	void updateRecentFilePaths();
	void updateColorBarShow();
	void ChangeViewStyle();

private:
	Ui::MainWindow* ui;

};


#endif //OPENIGAME_IGQTMAINWINDOW_H

