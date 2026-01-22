//#include "igQtModelListView.h"
#include <IQComponents/igQtModelListView.h>
#include <QStandardItemModel>
#include <QModelIndexList>
#include <qdebug.h>

igQtModelListView::igQtModelListView(QWidget* parent) : QTreeView(parent) {

    this->setHeaderHidden(true);

    // Create a QStandardItemModel to hold data
    model = new QStandardItemModel(this);
    // Populate the model with some data
    this->setModel(model);
    this->setStyleSheet("QTreeView::item:selected { background-color:  rgb(0, 115, 153); color: white; }");


    connect(this, &QTreeView::clicked, [this](const QModelIndex& index) {
        QStandardItem* item = model->itemFromIndex(index);
        if (item) {
            if (itemList[index.row()]) {
                item->setIcon(QIcon(":/Ticon/Icons/EyeballClosed.svg"));

            }
            else {
                item->setIcon(QIcon(":/Ticon/Icons/Eyeball.svg"));
            }
            itemList[index.row()] = !itemList[index.row()];
            this->currentModelIdx = index.row();
            Q_EMIT ChangeModelVisible(index.row(), itemList[index.row()]);
        }
        });
}

void igQtModelListView::AddModel(QString modelName) {
    QStandardItem* rootItem = model->invisibleRootItem();
    rootItem->appendRow(new QStandardItem(QIcon(":/Ticon/Icons/Eyeball.svg"), modelName));
    currentModelIdx = itemList.size();
    selectSpecificItem(currentModelIdx);
    itemList.push_back(true);
}

void igQtModelListView::DeleteCurrentFile() {
    //if (current_model_idx >= itemList.size()) return;
    QModelIndexList selectedIndexes = this->selectedIndexes();
//    this->Select
    int row = 0;
    if (!selectedIndexes.isEmpty()) {

        // 获取选定项的模型索引
        QModelIndex selectedIndex = selectedIndexes.first();

        // 获取选定项的 QStandardItem
        row = selectedIndex.row();

    }

    if (!itemList.empty())
    {
        model->removeRow(row);
        itemList.removeAt(row);
        currentModelIdx = itemList.size() - 1;
    }
    if(~currentModelIdx)
    {
        selectSpecificItem(currentModelIdx);
    }
}

void igQtModelListView::selectSpecificItem(int rowIdx) {
    QModelIndex indexToSelect = model->index(rowIdx, 0);
    if (indexToSelect.isValid()) {
        QItemSelectionModel* selectionModel = this->selectionModel();
        if (selectionModel) {
            // 清除之前的选择
            selectionModel->clearSelection();

            QItemSelection selection(indexToSelect, indexToSelect);
            selectionModel->select(selection, QItemSelectionModel::Select);
        }
    }
}

void igQtModelListView::ChangeSelected2NextItem() {
    if(itemList.empty()) return;
    currentModelIdx = (currentModelIdx + 1) % itemList.size();
    selectSpecificItem(currentModelIdx);
}

void igQtModelListView::ChangeSelected2LastItem() {
    if(itemList.empty()) return;
    currentModelIdx = (currentModelIdx + itemList.size() - 1) % itemList.size();
    selectSpecificItem(currentModelIdx);
}

void igQtModelListView::InsertModel(int idx, const QString& modelName) {
    QStandardItem* rootItem = model->invisibleRootItem();
    rootItem->insertRow(idx, new QStandardItem(QIcon(":/Ticon/Icons/Eyeball.svg"), modelName));
    itemList.insert(idx, true);
}

igQtModelListView::~igQtModelListView() = default;
