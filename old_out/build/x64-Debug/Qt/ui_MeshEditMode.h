/********************************************************************************
** Form generated from reading UI file 'MeshEditMode.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MESHEDITMODE_H
#define UI_MESHEDITMODE_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "IQComponents/igqtdatarangeslider.h"

QT_BEGIN_NAMESPACE

class Ui_MeshEditMode
{
public:
    QVBoxLayout *verticalLayout;
    QScrollArea *scrollArea_4;
    QWidget *scrollAreaWidgetContents_4;
    QVBoxLayout *verticalLayout_22;
    QGroupBox *groupBox_15;
    QVBoxLayout *verticalLayout_27;
    QHBoxLayout *horizontalLayout_3;
    QPushButton *btnLastMesh;
    QPushButton *btnNextMesh;
    QGroupBox *groupBox_6;
    QVBoxLayout *verticalLayout_8;
    QHBoxLayout *horizontalLayout_4;
    QPushButton *btnInfoClear;
    QPushButton *btnInfoCopy;
    QGroupBox *groupBox_13;
    QHBoxLayout *horizontalLayout;
    QGroupBox *groupBox_5;
    QVBoxLayout *verticalLayout_13;
    QRadioButton *rtnModelView;
    QRadioButton *rtnModelEdit;
    QSpacerItem *verticalSpacer_4;
    QRadioButton *rtnPickItem;
    QSpacerItem *verticalSpacer_5;
    QRadioButton *rtnModelCut;
    QSpacerItem *verticalSpacer_8;
    QGroupBox *groupBox_11;
    QVBoxLayout *verticalLayout_9;
    QSpacerItem *verticalSpacer_10;
    QVBoxLayout *verticalLayout_12;
    QHBoxLayout *horizontalLayout_7;
    QGroupBox *groupBox_8;
    QVBoxLayout *verticalLayout_3;
    QHBoxLayout *horizontalLayout_13;
    QRadioButton *rtnPickPoint;
    QRadioButton *rtnPickEdge;
    QHBoxLayout *horizontalLayout_14;
    QRadioButton *rtnPickFace;
    QRadioButton *rtnPickCell;
    QPushButton *btnPickRemoveAll;
    QSpacerItem *verticalSpacer_6;
    QVBoxLayout *verticalLayout_14;
    QPushButton *btnToCut;
    QPushButton *btnRemoveLine;
    QGroupBox *groupBox_10;
    QVBoxLayout *verticalLayout_15;
    QCheckBox *ckbCutPlane;
    QVBoxLayout *verticalLayout_16;
    QHBoxLayout *horizontalLayout_12;
    QLabel *label_2;
    igQtDataRangeSlider *cutPlaneX;
    QHBoxLayout *horizontalLayout_15;
    QLabel *label_3;
    igQtDataRangeSlider *cutPlaneY;
    QHBoxLayout *horizontalLayout_16;
    QLabel *label_4;
    igQtDataRangeSlider *cutPlaneZ;

    void setupUi(QWidget *MeshEditMode)
    {
        if (MeshEditMode->objectName().isEmpty())
            MeshEditMode->setObjectName(QString::fromUtf8("MeshEditMode"));
        MeshEditMode->resize(672, 600);
        verticalLayout = new QVBoxLayout(MeshEditMode);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        scrollArea_4 = new QScrollArea(MeshEditMode);
        scrollArea_4->setObjectName(QString::fromUtf8("scrollArea_4"));
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(scrollArea_4->sizePolicy().hasHeightForWidth());
        scrollArea_4->setSizePolicy(sizePolicy);
        scrollArea_4->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        scrollArea_4->setWidgetResizable(true);
        scrollAreaWidgetContents_4 = new QWidget();
        scrollAreaWidgetContents_4->setObjectName(QString::fromUtf8("scrollAreaWidgetContents_4"));
        scrollAreaWidgetContents_4->setGeometry(QRect(0, 0, 652, 580));
        verticalLayout_22 = new QVBoxLayout(scrollAreaWidgetContents_4);
        verticalLayout_22->setObjectName(QString::fromUtf8("verticalLayout_22"));
        groupBox_15 = new QGroupBox(scrollAreaWidgetContents_4);
        groupBox_15->setObjectName(QString::fromUtf8("groupBox_15"));
        verticalLayout_27 = new QVBoxLayout(groupBox_15);
        verticalLayout_27->setObjectName(QString::fromUtf8("verticalLayout_27"));
        verticalLayout_27->setContentsMargins(5, 5, 5, 5);
        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        btnLastMesh = new QPushButton(groupBox_15);
        btnLastMesh->setObjectName(QString::fromUtf8("btnLastMesh"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/Ticon/Resources/arrow_click_cursor_pointer_icon.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnLastMesh->setIcon(icon);
        btnLastMesh->setIconSize(QSize(30, 30));

        horizontalLayout_3->addWidget(btnLastMesh);

        btnNextMesh = new QPushButton(groupBox_15);
        btnNextMesh->setObjectName(QString::fromUtf8("btnNextMesh"));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/Ticon/Resources/arrow_click_cursor_pointer_icon (1).png"), QSize(), QIcon::Normal, QIcon::Off);
        btnNextMesh->setIcon(icon1);
        btnNextMesh->setIconSize(QSize(30, 30));

        horizontalLayout_3->addWidget(btnNextMesh);


        verticalLayout_27->addLayout(horizontalLayout_3);


        verticalLayout_22->addWidget(groupBox_15);

        groupBox_6 = new QGroupBox(scrollAreaWidgetContents_4);
        groupBox_6->setObjectName(QString::fromUtf8("groupBox_6"));
        verticalLayout_8 = new QVBoxLayout(groupBox_6);
        verticalLayout_8->setObjectName(QString::fromUtf8("verticalLayout_8"));
        verticalLayout_8->setContentsMargins(5, 5, 5, 5);
        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        btnInfoClear = new QPushButton(groupBox_6);
        btnInfoClear->setObjectName(QString::fromUtf8("btnInfoClear"));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/Ticon/Resources/\346\270\205\347\251\272.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnInfoClear->setIcon(icon2);

        horizontalLayout_4->addWidget(btnInfoClear);

        btnInfoCopy = new QPushButton(groupBox_6);
        btnInfoCopy->setObjectName(QString::fromUtf8("btnInfoCopy"));
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/Ticon/Resources/icon (2).png"), QSize(), QIcon::Normal, QIcon::Off);
        btnInfoCopy->setIcon(icon3);
        btnInfoCopy->setIconSize(QSize(18, 18));

        horizontalLayout_4->addWidget(btnInfoCopy);


        verticalLayout_8->addLayout(horizontalLayout_4);


        verticalLayout_22->addWidget(groupBox_6);

        groupBox_13 = new QGroupBox(scrollAreaWidgetContents_4);
        groupBox_13->setObjectName(QString::fromUtf8("groupBox_13"));
        horizontalLayout = new QHBoxLayout(groupBox_13);
        horizontalLayout->setSpacing(0);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setSizeConstraint(QLayout::SetDefaultConstraint);
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        groupBox_5 = new QGroupBox(groupBox_13);
        groupBox_5->setObjectName(QString::fromUtf8("groupBox_5"));
        verticalLayout_13 = new QVBoxLayout(groupBox_5);
        verticalLayout_13->setObjectName(QString::fromUtf8("verticalLayout_13"));
        rtnModelView = new QRadioButton(groupBox_5);
        rtnModelView->setObjectName(QString::fromUtf8("rtnModelView"));
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/Ticon/Resources/6610 - View.png"), QSize(), QIcon::Normal, QIcon::Off);
        rtnModelView->setIcon(icon4);
        rtnModelView->setChecked(true);

        verticalLayout_13->addWidget(rtnModelView);

        rtnModelEdit = new QRadioButton(groupBox_5);
        rtnModelEdit->setObjectName(QString::fromUtf8("rtnModelEdit"));
        QIcon icon5;
        icon5.addFile(QString::fromUtf8(":/Ticon/Resources/Setting.png"), QSize(), QIcon::Normal, QIcon::Off);
        rtnModelEdit->setIcon(icon5);
        rtnModelEdit->setChecked(false);

        verticalLayout_13->addWidget(rtnModelEdit);

        verticalSpacer_4 = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Minimum);

        verticalLayout_13->addItem(verticalSpacer_4);

        rtnPickItem = new QRadioButton(groupBox_5);
        rtnPickItem->setObjectName(QString::fromUtf8("rtnPickItem"));
        QIcon icon6;
        icon6.addFile(QString::fromUtf8(":/Ticon/Resources/arrow_click_cursor_pointer_icon .png"), QSize(), QIcon::Normal, QIcon::Off);
        rtnPickItem->setIcon(icon6);

        verticalLayout_13->addWidget(rtnPickItem);

        verticalSpacer_5 = new QSpacerItem(20, 50, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_13->addItem(verticalSpacer_5);

        rtnModelCut = new QRadioButton(groupBox_5);
        rtnModelCut->setObjectName(QString::fromUtf8("rtnModelCut"));
        QIcon icon7;
        icon7.addFile(QString::fromUtf8(":/Ticon/Resources/knife_cutter_cut_cutlery_cutting_icon.png"), QSize(), QIcon::Normal, QIcon::Off);
        rtnModelCut->setIcon(icon7);
        rtnModelCut->setIconSize(QSize(14, 14));

        verticalLayout_13->addWidget(rtnModelCut);

        verticalSpacer_8 = new QSpacerItem(20, 20, QSizePolicy::Minimum, QSizePolicy::Minimum);

        verticalLayout_13->addItem(verticalSpacer_8);


        horizontalLayout->addWidget(groupBox_5);

        groupBox_11 = new QGroupBox(groupBox_13);
        groupBox_11->setObjectName(QString::fromUtf8("groupBox_11"));
        verticalLayout_9 = new QVBoxLayout(groupBox_11);
        verticalLayout_9->setObjectName(QString::fromUtf8("verticalLayout_9"));
        verticalLayout_9->setContentsMargins(5, 5, 5, 5);
        verticalSpacer_10 = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_9->addItem(verticalSpacer_10);

        verticalLayout_12 = new QVBoxLayout();
        verticalLayout_12->setObjectName(QString::fromUtf8("verticalLayout_12"));
        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setObjectName(QString::fromUtf8("horizontalLayout_7"));
        groupBox_8 = new QGroupBox(groupBox_11);
        groupBox_8->setObjectName(QString::fromUtf8("groupBox_8"));
        verticalLayout_3 = new QVBoxLayout(groupBox_8);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        horizontalLayout_13 = new QHBoxLayout();
        horizontalLayout_13->setObjectName(QString::fromUtf8("horizontalLayout_13"));
        rtnPickPoint = new QRadioButton(groupBox_8);
        rtnPickPoint->setObjectName(QString::fromUtf8("rtnPickPoint"));
        rtnPickPoint->setChecked(true);

        horizontalLayout_13->addWidget(rtnPickPoint);

        rtnPickEdge = new QRadioButton(groupBox_8);
        rtnPickEdge->setObjectName(QString::fromUtf8("rtnPickEdge"));

        horizontalLayout_13->addWidget(rtnPickEdge);


        verticalLayout_3->addLayout(horizontalLayout_13);

        horizontalLayout_14 = new QHBoxLayout();
        horizontalLayout_14->setObjectName(QString::fromUtf8("horizontalLayout_14"));
        rtnPickFace = new QRadioButton(groupBox_8);
        rtnPickFace->setObjectName(QString::fromUtf8("rtnPickFace"));

        horizontalLayout_14->addWidget(rtnPickFace);

        rtnPickCell = new QRadioButton(groupBox_8);
        rtnPickCell->setObjectName(QString::fromUtf8("rtnPickCell"));

        horizontalLayout_14->addWidget(rtnPickCell);


        verticalLayout_3->addLayout(horizontalLayout_14);


        horizontalLayout_7->addWidget(groupBox_8);


        verticalLayout_12->addLayout(horizontalLayout_7);

        btnPickRemoveAll = new QPushButton(groupBox_11);
        btnPickRemoveAll->setObjectName(QString::fromUtf8("btnPickRemoveAll"));

        verticalLayout_12->addWidget(btnPickRemoveAll);


        verticalLayout_9->addLayout(verticalLayout_12);

        verticalSpacer_6 = new QSpacerItem(20, 20, QSizePolicy::Minimum, QSizePolicy::Minimum);

        verticalLayout_9->addItem(verticalSpacer_6);

        verticalLayout_14 = new QVBoxLayout();
        verticalLayout_14->setObjectName(QString::fromUtf8("verticalLayout_14"));
        btnToCut = new QPushButton(groupBox_11);
        btnToCut->setObjectName(QString::fromUtf8("btnToCut"));

        verticalLayout_14->addWidget(btnToCut);

        btnRemoveLine = new QPushButton(groupBox_11);
        btnRemoveLine->setObjectName(QString::fromUtf8("btnRemoveLine"));

        verticalLayout_14->addWidget(btnRemoveLine);


        verticalLayout_9->addLayout(verticalLayout_14);


        horizontalLayout->addWidget(groupBox_11);


        verticalLayout_22->addWidget(groupBox_13);

        groupBox_10 = new QGroupBox(scrollAreaWidgetContents_4);
        groupBox_10->setObjectName(QString::fromUtf8("groupBox_10"));
        verticalLayout_15 = new QVBoxLayout(groupBox_10);
        verticalLayout_15->setObjectName(QString::fromUtf8("verticalLayout_15"));
        verticalLayout_15->setContentsMargins(5, 5, 5, 5);
        ckbCutPlane = new QCheckBox(groupBox_10);
        ckbCutPlane->setObjectName(QString::fromUtf8("ckbCutPlane"));
        ckbCutPlane->setChecked(false);

        verticalLayout_15->addWidget(ckbCutPlane);

        verticalLayout_16 = new QVBoxLayout();
        verticalLayout_16->setObjectName(QString::fromUtf8("verticalLayout_16"));
        horizontalLayout_12 = new QHBoxLayout();
        horizontalLayout_12->setObjectName(QString::fromUtf8("horizontalLayout_12"));
        label_2 = new QLabel(groupBox_10);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        QSizePolicy sizePolicy1(QSizePolicy::Fixed, QSizePolicy::Preferred);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(label_2->sizePolicy().hasHeightForWidth());
        label_2->setSizePolicy(sizePolicy1);
        label_2->setMinimumSize(QSize(10, 0));

        horizontalLayout_12->addWidget(label_2);

        cutPlaneX = new igQtDataRangeSlider(groupBox_10);
        cutPlaneX->setObjectName(QString::fromUtf8("cutPlaneX"));

        horizontalLayout_12->addWidget(cutPlaneX);


        verticalLayout_16->addLayout(horizontalLayout_12);

        horizontalLayout_15 = new QHBoxLayout();
        horizontalLayout_15->setObjectName(QString::fromUtf8("horizontalLayout_15"));
        label_3 = new QLabel(groupBox_10);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        sizePolicy1.setHeightForWidth(label_3->sizePolicy().hasHeightForWidth());
        label_3->setSizePolicy(sizePolicy1);

        horizontalLayout_15->addWidget(label_3);

        cutPlaneY = new igQtDataRangeSlider(groupBox_10);
        cutPlaneY->setObjectName(QString::fromUtf8("cutPlaneY"));

        horizontalLayout_15->addWidget(cutPlaneY);


        verticalLayout_16->addLayout(horizontalLayout_15);

        horizontalLayout_16 = new QHBoxLayout();
        horizontalLayout_16->setObjectName(QString::fromUtf8("horizontalLayout_16"));
        label_4 = new QLabel(groupBox_10);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        sizePolicy1.setHeightForWidth(label_4->sizePolicy().hasHeightForWidth());
        label_4->setSizePolicy(sizePolicy1);

        horizontalLayout_16->addWidget(label_4);

        cutPlaneZ = new igQtDataRangeSlider(groupBox_10);
        cutPlaneZ->setObjectName(QString::fromUtf8("cutPlaneZ"));

        horizontalLayout_16->addWidget(cutPlaneZ);


        verticalLayout_16->addLayout(horizontalLayout_16);


        verticalLayout_15->addLayout(verticalLayout_16);


        verticalLayout_22->addWidget(groupBox_10);

        scrollArea_4->setWidget(scrollAreaWidgetContents_4);

        verticalLayout->addWidget(scrollArea_4);


        retranslateUi(MeshEditMode);

        QMetaObject::connectSlotsByName(MeshEditMode);
    } // setupUi

    void retranslateUi(QWidget *MeshEditMode)
    {
        MeshEditMode->setWindowTitle(QCoreApplication::translate("MeshEditMode", "Form", nullptr));
        groupBox_15->setTitle(QCoreApplication::translate("MeshEditMode", "Mesh Choose", nullptr));
        btnLastMesh->setText(QCoreApplication::translate("MeshEditMode", "\344\270\212\344\270\200\347\275\221\346\240\274", nullptr));
        btnNextMesh->setText(QCoreApplication::translate("MeshEditMode", "\344\270\213\344\270\200\347\275\221\346\240\274", nullptr));
        groupBox_6->setTitle(QCoreApplication::translate("MeshEditMode", "Information", nullptr));
        btnInfoClear->setText(QCoreApplication::translate("MeshEditMode", "Clear", nullptr));
        btnInfoCopy->setText(QCoreApplication::translate("MeshEditMode", "Copy", nullptr));
        groupBox_13->setTitle(QString());
        groupBox_5->setTitle(QCoreApplication::translate("MeshEditMode", "Edit Mode", nullptr));
        rtnModelView->setText(QCoreApplication::translate("MeshEditMode", "\350\247\202\345\257\237\346\250\241\345\274\217", nullptr));
        rtnModelEdit->setText(QCoreApplication::translate("MeshEditMode", "\347\274\226\350\276\221\346\250\241\345\274\217", nullptr));
        rtnPickItem->setText(QCoreApplication::translate("MeshEditMode", "\347\202\271\351\200\211\346\250\241\345\274\217", nullptr));
        rtnModelCut->setText(QCoreApplication::translate("MeshEditMode", "\345\210\207\345\211\262\346\250\241\345\274\217", nullptr));
        groupBox_11->setTitle(QCoreApplication::translate("MeshEditMode", "Edit", nullptr));
        groupBox_8->setTitle(QCoreApplication::translate("MeshEditMode", "PickItem", nullptr));
        rtnPickPoint->setText(QCoreApplication::translate("MeshEditMode", "\347\202\271", nullptr));
        rtnPickEdge->setText(QCoreApplication::translate("MeshEditMode", "\347\272\277", nullptr));
        rtnPickFace->setText(QCoreApplication::translate("MeshEditMode", "\351\235\242", nullptr));
        rtnPickCell->setText(QCoreApplication::translate("MeshEditMode", "\344\275\223", nullptr));
        btnPickRemoveAll->setText(QCoreApplication::translate("MeshEditMode", "\347\247\273\351\231\244\346\211\200\346\234\211\347\202\271\351\200\211", nullptr));
        btnToCut->setText(QCoreApplication::translate("MeshEditMode", "\345\210\207\345\211\262", nullptr));
        btnRemoveLine->setText(QCoreApplication::translate("MeshEditMode", "\347\247\273\351\231\244\345\210\207\345\211\262\347\272\277", nullptr));
        groupBox_10->setTitle(QCoreApplication::translate("MeshEditMode", "\345\210\207\347\211\207", nullptr));
        ckbCutPlane->setText(QCoreApplication::translate("MeshEditMode", "\345\210\207\347\211\207\346\250\241\345\274\217", nullptr));
        label_2->setText(QCoreApplication::translate("MeshEditMode", "X", nullptr));
        label_3->setText(QCoreApplication::translate("MeshEditMode", "Y", nullptr));
        label_4->setText(QCoreApplication::translate("MeshEditMode", "Z", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MeshEditMode: public Ui_MeshEditMode {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MESHEDITMODE_H
