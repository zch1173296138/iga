#pragma once
#include <QTreeView>
#include <IQCore/igQtExportModule.h>
#include <QString>
//#include <QStyledItemDelegate>
//#include <QPainter>

class QStandardItemModel;

class IG_QT_MODULE_EXPORT igQtModelListView : public QTreeView {
	Q_OBJECT

public:
	igQtModelListView(QWidget* parent);

	~igQtModelListView() override;
public:

public slots:
	void AddModel(QString modelName);

	void InsertModel(int idx, const QString& modelName);

	void DeleteCurrentFile();

    void ChangeSelected2NextItem();

    void ChangeSelected2LastItem();

signals:
	void ChangeModelVisible(int modelIdx, bool visible);

protected:
	int currentModelIdx{-1};

	QStandardItemModel* model;
	QList<bool> itemList;

protected:

    void selectSpecificItem(int rowIdx);
};


