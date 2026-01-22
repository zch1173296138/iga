/********************************************************************************
** Form generated from reading UI file 'ColorManager.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_COLORMANAGER_H
#define UI_COLORMANAGER_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "IQWidgets/ColorManager/igqtbasiccolorareawidget.h"
#include "IQWidgets/ColorManager/igqtcolorrangeslider.h"
#include "IQWidgets/ColorManager/igqtcustomcolorareawidget.h"
#include "IQWidgets/ColorManager/igqthcolorareawidget.h"
#include "IQWidgets/ColorManager/igqtpreviewcolorareawidget.h"
#include "IQWidgets/ColorManager/igqtsvcolorareawidget.h"

QT_BEGIN_NAMESPACE

class Ui_ColorManager
{
public:
    QWidget *layoutWidget;
    QHBoxLayout *horizontalLayout_3;
    QVBoxLayout *verticalLayout_2;
    QGroupBox *groupBox;
    igQtBasicColorAreaWidget *widget_BasicColorArea;
    QGroupBox *groupBox_2;
    QWidget *verticalLayoutWidget;
    QVBoxLayout *verticalLayout;
    igQtCustomColorAreaWidget *widget_CustomColorArea;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QLineEdit *lineEdit_CustomColor;
    QPushButton *btnCustom;
    QVBoxLayout *verticalLayout_3;
    QGroupBox *groupBox_3;
    igQtSVColorAreaWidget *widget_MapColorArea;
    igQtHColorAreaWidget *widget_HColorArea;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_3;
    igQtPreviewColorAreaWidget *widget_PreviewColorArea;
    QLabel *label_2;
    QVBoxLayout *verticalLayout_4;
    QGridLayout *gridLayout;
    QSpinBox *spinBox_H;
    QLabel *label_7;
    QLabel *label_6;
    QLabel *label_4;
    QSpinBox *spinBox_S;
    QSpinBox *spinBox_G;
    QSpinBox *spinBox_B;
    QSpinBox *spinBox_R;
    QLabel *label_9;
    QLabel *label_5;
    QSpinBox *spinBox_V;
    QLabel *label_8;
    QHBoxLayout *horizontalLayout_5;
    QPushButton *btnSetTmpHSVToColor;
    QPushButton *btnSetTmpRGBToColor;
    QPushButton *btnOk;
    QVBoxLayout *verticalLayout_5;
    QHBoxLayout *horizontalLayout_4;
    QCheckBox *checkBox_UpdateInRealTime;
    QComboBox *comboBox_ColorMode;
    igQtColorRangeSlider *widget_ColorRangeSlider;
    QPushButton *btnCancle;
    QPushButton *btnSubmit;

    void setupUi(QWidget *ColorManager)
    {
        if (ColorManager->objectName().isEmpty())
            ColorManager->setObjectName(QString::fromUtf8("ColorManager"));
        ColorManager->resize(780, 487);
        layoutWidget = new QWidget(ColorManager);
        layoutWidget->setObjectName(QString::fromUtf8("layoutWidget"));
        layoutWidget->setGeometry(QRect(10, 10, 741, 371));
        horizontalLayout_3 = new QHBoxLayout(layoutWidget);
        horizontalLayout_3->setSpacing(5);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        horizontalLayout_3->setContentsMargins(0, 0, 0, 0);
        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        groupBox = new QGroupBox(layoutWidget);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        widget_BasicColorArea = new igQtBasicColorAreaWidget(groupBox);
        widget_BasicColorArea->setObjectName(QString::fromUtf8("widget_BasicColorArea"));
        widget_BasicColorArea->setGeometry(QRect(25, 30, 200, 181));
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(widget_BasicColorArea->sizePolicy().hasHeightForWidth());
        widget_BasicColorArea->setSizePolicy(sizePolicy);

        verticalLayout_2->addWidget(groupBox);

        groupBox_2 = new QGroupBox(layoutWidget);
        groupBox_2->setObjectName(QString::fromUtf8("groupBox_2"));
        QSizePolicy sizePolicy1(QSizePolicy::Expanding, QSizePolicy::Preferred);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(groupBox_2->sizePolicy().hasHeightForWidth());
        groupBox_2->setSizePolicy(sizePolicy1);
        groupBox_2->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
        verticalLayoutWidget = new QWidget(groupBox_2);
        verticalLayoutWidget->setObjectName(QString::fromUtf8("verticalLayoutWidget"));
        verticalLayoutWidget->setGeometry(QRect(30, 30, 192, 88));
        verticalLayout = new QVBoxLayout(verticalLayoutWidget);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setSizeConstraint(QLayout::SetDefaultConstraint);
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        widget_CustomColorArea = new igQtCustomColorAreaWidget(verticalLayoutWidget);
        widget_CustomColorArea->setObjectName(QString::fromUtf8("widget_CustomColorArea"));
        widget_CustomColorArea->setEnabled(true);
        QSizePolicy sizePolicy2(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(widget_CustomColorArea->sizePolicy().hasHeightForWidth());
        widget_CustomColorArea->setSizePolicy(sizePolicy2);
        widget_CustomColorArea->setMinimumSize(QSize(190, 50));
        widget_CustomColorArea->setMaximumSize(QSize(16777215, 16777211));

        verticalLayout->addWidget(widget_CustomColorArea);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        label = new QLabel(verticalLayoutWidget);
        label->setObjectName(QString::fromUtf8("label"));
        label->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        horizontalLayout->addWidget(label);

        lineEdit_CustomColor = new QLineEdit(verticalLayoutWidget);
        lineEdit_CustomColor->setObjectName(QString::fromUtf8("lineEdit_CustomColor"));
        sizePolicy.setHeightForWidth(lineEdit_CustomColor->sizePolicy().hasHeightForWidth());
        lineEdit_CustomColor->setSizePolicy(sizePolicy);

        horizontalLayout->addWidget(lineEdit_CustomColor);

        btnCustom = new QPushButton(verticalLayoutWidget);
        btnCustom->setObjectName(QString::fromUtf8("btnCustom"));
        sizePolicy.setHeightForWidth(btnCustom->sizePolicy().hasHeightForWidth());
        btnCustom->setSizePolicy(sizePolicy);

        horizontalLayout->addWidget(btnCustom);

        horizontalLayout->setStretch(0, 1);
        horizontalLayout->setStretch(1, 8);
        horizontalLayout->setStretch(2, 6);

        verticalLayout->addLayout(horizontalLayout);

        verticalLayout->setStretch(1, 1);

        verticalLayout_2->addWidget(groupBox_2);

        verticalLayout_2->setStretch(0, 18);
        verticalLayout_2->setStretch(1, 10);

        horizontalLayout_3->addLayout(verticalLayout_2);

        verticalLayout_3 = new QVBoxLayout();
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        groupBox_3 = new QGroupBox(layoutWidget);
        groupBox_3->setObjectName(QString::fromUtf8("groupBox_3"));
        sizePolicy.setHeightForWidth(groupBox_3->sizePolicy().hasHeightForWidth());
        groupBox_3->setSizePolicy(sizePolicy);
        groupBox_3->setMinimumSize(QSize(280, 280));
        widget_MapColorArea = new igQtSVColorAreaWidget(groupBox_3);
        widget_MapColorArea->setObjectName(QString::fromUtf8("widget_MapColorArea"));
        widget_MapColorArea->setGeometry(QRect(10, 20, 256, 256));
        sizePolicy2.setHeightForWidth(widget_MapColorArea->sizePolicy().hasHeightForWidth());
        widget_MapColorArea->setSizePolicy(sizePolicy2);
        widget_MapColorArea->setMinimumSize(QSize(256, 256));
        widget_HColorArea = new igQtHColorAreaWidget(groupBox_3);
        widget_HColorArea->setObjectName(QString::fromUtf8("widget_HColorArea"));
        widget_HColorArea->setGeometry(QRect(270, 10, 33, 289));

        verticalLayout_3->addWidget(groupBox_3);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        label_3 = new QLabel(layoutWidget);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        horizontalLayout_2->addWidget(label_3);

        widget_PreviewColorArea = new igQtPreviewColorAreaWidget(layoutWidget);
        widget_PreviewColorArea->setObjectName(QString::fromUtf8("widget_PreviewColorArea"));
        widget_PreviewColorArea->setMaximumSize(QSize(16777215, 80));

        horizontalLayout_2->addWidget(widget_PreviewColorArea);

        label_2 = new QLabel(layoutWidget);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        horizontalLayout_2->addWidget(label_2);


        verticalLayout_3->addLayout(horizontalLayout_2);

        verticalLayout_3->setStretch(0, 5);
        verticalLayout_3->setStretch(1, 1);

        horizontalLayout_3->addLayout(verticalLayout_3);

        verticalLayout_4 = new QVBoxLayout();
        verticalLayout_4->setObjectName(QString::fromUtf8("verticalLayout_4"));
        gridLayout = new QGridLayout();
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setSizeConstraint(QLayout::SetDefaultConstraint);
        spinBox_H = new QSpinBox(layoutWidget);
        spinBox_H->setObjectName(QString::fromUtf8("spinBox_H"));
        spinBox_H->setMaximum(255);

        gridLayout->addWidget(spinBox_H, 0, 1, 1, 1);

        label_7 = new QLabel(layoutWidget);
        label_7->setObjectName(QString::fromUtf8("label_7"));
        sizePolicy.setHeightForWidth(label_7->sizePolicy().hasHeightForWidth());
        label_7->setSizePolicy(sizePolicy);
        label_7->setMinimumSize(QSize(66, 26));
        label_7->setLayoutDirection(Qt::LeftToRight);
        label_7->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);
        label_7->setMargin(0);

        gridLayout->addWidget(label_7, 3, 0, 1, 1);

        label_6 = new QLabel(layoutWidget);
        label_6->setObjectName(QString::fromUtf8("label_6"));
        sizePolicy.setHeightForWidth(label_6->sizePolicy().hasHeightForWidth());
        label_6->setSizePolicy(sizePolicy);
        label_6->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        gridLayout->addWidget(label_6, 2, 0, 1, 1);

        label_4 = new QLabel(layoutWidget);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        sizePolicy.setHeightForWidth(label_4->sizePolicy().hasHeightForWidth());
        label_4->setSizePolicy(sizePolicy);
        label_4->setMinimumSize(QSize(70, 20));
        label_4->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        gridLayout->addWidget(label_4, 0, 0, 1, 1);

        spinBox_S = new QSpinBox(layoutWidget);
        spinBox_S->setObjectName(QString::fromUtf8("spinBox_S"));
        spinBox_S->setMaximum(255);

        gridLayout->addWidget(spinBox_S, 1, 1, 1, 1);

        spinBox_G = new QSpinBox(layoutWidget);
        spinBox_G->setObjectName(QString::fromUtf8("spinBox_G"));
        spinBox_G->setMaximum(255);

        gridLayout->addWidget(spinBox_G, 4, 1, 1, 1);

        spinBox_B = new QSpinBox(layoutWidget);
        spinBox_B->setObjectName(QString::fromUtf8("spinBox_B"));
        spinBox_B->setMaximum(255);

        gridLayout->addWidget(spinBox_B, 5, 1, 1, 1);

        spinBox_R = new QSpinBox(layoutWidget);
        spinBox_R->setObjectName(QString::fromUtf8("spinBox_R"));
        spinBox_R->setMaximum(255);

        gridLayout->addWidget(spinBox_R, 3, 1, 1, 1);

        label_9 = new QLabel(layoutWidget);
        label_9->setObjectName(QString::fromUtf8("label_9"));
        label_9->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        gridLayout->addWidget(label_9, 5, 0, 1, 1);

        label_5 = new QLabel(layoutWidget);
        label_5->setObjectName(QString::fromUtf8("label_5"));
        sizePolicy.setHeightForWidth(label_5->sizePolicy().hasHeightForWidth());
        label_5->setSizePolicy(sizePolicy);
        label_5->setMinimumSize(QSize(66, 26));
        label_5->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        gridLayout->addWidget(label_5, 1, 0, 1, 1);

        spinBox_V = new QSpinBox(layoutWidget);
        spinBox_V->setObjectName(QString::fromUtf8("spinBox_V"));
        spinBox_V->setMaximum(255);

        gridLayout->addWidget(spinBox_V, 2, 1, 1, 1);

        label_8 = new QLabel(layoutWidget);
        label_8->setObjectName(QString::fromUtf8("label_8"));
        label_8->setLayoutDirection(Qt::LeftToRight);
        label_8->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        gridLayout->addWidget(label_8, 4, 0, 1, 1);


        verticalLayout_4->addLayout(gridLayout);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        btnSetTmpHSVToColor = new QPushButton(layoutWidget);
        btnSetTmpHSVToColor->setObjectName(QString::fromUtf8("btnSetTmpHSVToColor"));
        sizePolicy2.setHeightForWidth(btnSetTmpHSVToColor->sizePolicy().hasHeightForWidth());
        btnSetTmpHSVToColor->setSizePolicy(sizePolicy2);
        btnSetTmpHSVToColor->setMinimumSize(QSize(80, 40));

        horizontalLayout_5->addWidget(btnSetTmpHSVToColor);

        btnSetTmpRGBToColor = new QPushButton(layoutWidget);
        btnSetTmpRGBToColor->setObjectName(QString::fromUtf8("btnSetTmpRGBToColor"));
        sizePolicy2.setHeightForWidth(btnSetTmpRGBToColor->sizePolicy().hasHeightForWidth());
        btnSetTmpRGBToColor->setSizePolicy(sizePolicy2);
        btnSetTmpRGBToColor->setMinimumSize(QSize(80, 40));

        horizontalLayout_5->addWidget(btnSetTmpRGBToColor);


        verticalLayout_4->addLayout(horizontalLayout_5);

        btnOk = new QPushButton(layoutWidget);
        btnOk->setObjectName(QString::fromUtf8("btnOk"));
        QSizePolicy sizePolicy3(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy3.setHorizontalStretch(0);
        sizePolicy3.setVerticalStretch(0);
        sizePolicy3.setHeightForWidth(btnOk->sizePolicy().hasHeightForWidth());
        btnOk->setSizePolicy(sizePolicy3);
        btnOk->setMinimumSize(QSize(80, 40));
        btnOk->setLayoutDirection(Qt::RightToLeft);

        verticalLayout_4->addWidget(btnOk);

        verticalLayout_5 = new QVBoxLayout();
        verticalLayout_5->setObjectName(QString::fromUtf8("verticalLayout_5"));
        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        checkBox_UpdateInRealTime = new QCheckBox(layoutWidget);
        checkBox_UpdateInRealTime->setObjectName(QString::fromUtf8("checkBox_UpdateInRealTime"));

        horizontalLayout_4->addWidget(checkBox_UpdateInRealTime);

        comboBox_ColorMode = new QComboBox(layoutWidget);
        comboBox_ColorMode->addItem(QString());
        comboBox_ColorMode->addItem(QString());
        comboBox_ColorMode->addItem(QString());
        comboBox_ColorMode->addItem(QString());
        comboBox_ColorMode->addItem(QString());
        comboBox_ColorMode->setObjectName(QString::fromUtf8("comboBox_ColorMode"));

        horizontalLayout_4->addWidget(comboBox_ColorMode);


        verticalLayout_5->addLayout(horizontalLayout_4);


        verticalLayout_4->addLayout(verticalLayout_5);

        verticalLayout_4->setStretch(0, 4);

        horizontalLayout_3->addLayout(verticalLayout_4);

        horizontalLayout_3->setStretch(0, 19);
        horizontalLayout_3->setStretch(1, 26);
        horizontalLayout_3->setStretch(2, 10);
        widget_ColorRangeSlider = new igQtColorRangeSlider(ColorManager);
        widget_ColorRangeSlider->setObjectName(QString::fromUtf8("widget_ColorRangeSlider"));
        widget_ColorRangeSlider->setGeometry(QRect(30, 390, 511, 41));
        widget_ColorRangeSlider->setMinimumSize(QSize(0, 20));
        btnCancle = new QPushButton(ColorManager);
        btnCancle->setObjectName(QString::fromUtf8("btnCancle"));
        btnCancle->setGeometry(QRect(660, 385, 80, 40));
        btnCancle->setMinimumSize(QSize(80, 40));
        btnSubmit = new QPushButton(ColorManager);
        btnSubmit->setObjectName(QString::fromUtf8("btnSubmit"));
        btnSubmit->setGeometry(QRect(550, 385, 80, 40));
        sizePolicy2.setHeightForWidth(btnSubmit->sizePolicy().hasHeightForWidth());
        btnSubmit->setSizePolicy(sizePolicy2);
        btnSubmit->setMinimumSize(QSize(80, 40));

        retranslateUi(ColorManager);

        QMetaObject::connectSlotsByName(ColorManager);
    } // setupUi

    void retranslateUi(QWidget *ColorManager)
    {
        ColorManager->setWindowTitle(QCoreApplication::translate("ColorManager", "Form", nullptr));
        groupBox->setTitle(QCoreApplication::translate("ColorManager", "\345\237\272\346\234\254\351\242\234\350\211\262", nullptr));
        groupBox_2->setTitle(QCoreApplication::translate("ColorManager", "\350\207\252\345\256\232\344\271\211\351\242\234\350\211\262", nullptr));
        label->setText(QCoreApplication::translate("ColorManager", "#", nullptr));
        btnCustom->setText(QCoreApplication::translate("ColorManager", "\346\267\273\345\212\240", nullptr));
        groupBox_3->setTitle(QCoreApplication::translate("ColorManager", "\350\207\252\351\200\211\351\242\234\350\211\262", nullptr));
        label_3->setText(QCoreApplication::translate("ColorManager", "\345\275\223\345\211\215\351\242\234\350\211\262", nullptr));
        label_2->setText(QCoreApplication::translate("ColorManager", "\346\226\260\347\232\204\351\242\234\350\211\262", nullptr));
        label_7->setText(QCoreApplication::translate("ColorManager", "\347\272\242(R):", nullptr));
        label_6->setText(QCoreApplication::translate("ColorManager", "\344\272\256\345\272\246(V):", nullptr));
        label_4->setText(QCoreApplication::translate("ColorManager", "\350\211\262\350\260\203(H):", nullptr));
        label_9->setText(QCoreApplication::translate("ColorManager", "\350\223\235(B):", nullptr));
        label_5->setText(QCoreApplication::translate("ColorManager", "\351\245\261\345\222\214\345\272\246(S):", nullptr));
        label_8->setText(QCoreApplication::translate("ColorManager", "\347\273\277(G):", nullptr));
        btnSetTmpHSVToColor->setText(QCoreApplication::translate("ColorManager", "HSV\351\242\234\350\211\262", nullptr));
        btnSetTmpRGBToColor->setText(QCoreApplication::translate("ColorManager", "RGB\351\242\234\350\211\262", nullptr));
        btnOk->setText(QCoreApplication::translate("ColorManager", "\347\241\256\345\256\232", nullptr));
        checkBox_UpdateInRealTime->setText(QCoreApplication::translate("ColorManager", "\345\256\236\346\227\266\346\233\264\346\226\260", nullptr));
        comboBox_ColorMode->setItemText(0, QCoreApplication::translate("ColorManager", "\350\207\252\345\256\232\344\271\211", nullptr));
        comboBox_ColorMode->setItemText(1, QCoreApplication::translate("ColorManager", "\347\201\260\345\272\246", nullptr));
        comboBox_ColorMode->setItemText(2, QCoreApplication::translate("ColorManager", "\350\223\235\347\272\242", nullptr));
        comboBox_ColorMode->setItemText(3, QCoreApplication::translate("ColorManager", "\350\223\235\347\273\277\351\273\204\347\272\242", nullptr));
        comboBox_ColorMode->setItemText(4, QCoreApplication::translate("ColorManager", "\350\223\235\347\273\277\351\273\204\347\272\242\347\264\253", nullptr));

        btnCancle->setText(QCoreApplication::translate("ColorManager", "\345\217\226\346\266\210", nullptr));
        btnSubmit->setText(QCoreApplication::translate("ColorManager", "\345\272\224\347\224\250", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ColorManager: public Ui_ColorManager {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_COLORMANAGER_H
