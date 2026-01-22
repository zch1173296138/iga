/********************************************************************************
** Form generated from reading UI file 'ScalarView.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SCALARVIEW_H
#define UI_SCALARVIEW_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "IQComponents/igqtdatarangeslider.h"

QT_BEGIN_NAMESPACE

class Ui_ScalarView
{
public:
    QGridLayout *gridLayout;
    QScrollArea *scrollArea;
    QWidget *scrollAreaWidgetContents_2;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout_5;
    QLabel *label_10;
    QComboBox *scalarInfoComboBox;
    QComboBox *scalarItemComboBox;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label;
    QComboBox *DataInfoCombox;
    QComboBox *DataInfoItemCombox;
    QFrame *line;
    QHBoxLayout *horizontalLayout;
    QPushButton *btn_EditColorMap;
    QPushButton *btn_RescaleRange;
    QPushButton *btn_SetRange;
    QPushButton *btn_IsShowColorLegend;
    igQtDataRangeSlider *widget_DataRangeSlider;
    QLabel *labelScalarInfo;

    void setupUi(QWidget *ScalarView)
    {
        if (ScalarView->objectName().isEmpty())
            ScalarView->setObjectName(QString::fromUtf8("ScalarView"));
        ScalarView->resize(466, 452);
        gridLayout = new QGridLayout(ScalarView);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(0, 0, 0, 0);
        scrollArea = new QScrollArea(ScalarView);
        scrollArea->setObjectName(QString::fromUtf8("scrollArea"));
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(scrollArea->sizePolicy().hasHeightForWidth());
        scrollArea->setSizePolicy(sizePolicy);
        scrollArea->setWidgetResizable(true);
        scrollAreaWidgetContents_2 = new QWidget();
        scrollAreaWidgetContents_2->setObjectName(QString::fromUtf8("scrollAreaWidgetContents_2"));
        scrollAreaWidgetContents_2->setGeometry(QRect(0, 0, 464, 450));
        verticalLayout = new QVBoxLayout(scrollAreaWidgetContents_2);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(0, 1, 0, 1);
        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        label_10 = new QLabel(scrollAreaWidgetContents_2);
        label_10->setObjectName(QString::fromUtf8("label_10"));
        label_10->setAlignment(Qt::AlignCenter);

        horizontalLayout_5->addWidget(label_10);

        scalarInfoComboBox = new QComboBox(scrollAreaWidgetContents_2);
        scalarInfoComboBox->setObjectName(QString::fromUtf8("scalarInfoComboBox"));

        horizontalLayout_5->addWidget(scalarInfoComboBox);

        scalarItemComboBox = new QComboBox(scrollAreaWidgetContents_2);
        scalarItemComboBox->setObjectName(QString::fromUtf8("scalarItemComboBox"));

        horizontalLayout_5->addWidget(scalarItemComboBox);

        horizontalLayout_5->setStretch(0, 1);
        horizontalLayout_5->setStretch(1, 3);
        horizontalLayout_5->setStretch(2, 2);

        verticalLayout->addLayout(horizontalLayout_5);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        label = new QLabel(scrollAreaWidgetContents_2);
        label->setObjectName(QString::fromUtf8("label"));
        label->setAlignment(Qt::AlignCenter);

        horizontalLayout_2->addWidget(label);

        DataInfoCombox = new QComboBox(scrollAreaWidgetContents_2);
        DataInfoCombox->setObjectName(QString::fromUtf8("DataInfoCombox"));

        horizontalLayout_2->addWidget(DataInfoCombox);

        DataInfoItemCombox = new QComboBox(scrollAreaWidgetContents_2);
        DataInfoItemCombox->setObjectName(QString::fromUtf8("DataInfoItemCombox"));

        horizontalLayout_2->addWidget(DataInfoItemCombox);

        horizontalLayout_2->setStretch(0, 1);
        horizontalLayout_2->setStretch(1, 3);
        horizontalLayout_2->setStretch(2, 2);

        verticalLayout->addLayout(horizontalLayout_2);

        line = new QFrame(scrollAreaWidgetContents_2);
        line->setObjectName(QString::fromUtf8("line"));
        line->setFrameShape(QFrame::HLine);
        line->setFrameShadow(QFrame::Sunken);

        verticalLayout->addWidget(line);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        btn_EditColorMap = new QPushButton(scrollAreaWidgetContents_2);
        btn_EditColorMap->setObjectName(QString::fromUtf8("btn_EditColorMap"));

        horizontalLayout->addWidget(btn_EditColorMap);

        btn_RescaleRange = new QPushButton(scrollAreaWidgetContents_2);
        btn_RescaleRange->setObjectName(QString::fromUtf8("btn_RescaleRange"));
        QSizePolicy sizePolicy1(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(btn_RescaleRange->sizePolicy().hasHeightForWidth());
        btn_RescaleRange->setSizePolicy(sizePolicy1);
        btn_RescaleRange->setContextMenuPolicy(Qt::CustomContextMenu);
        btn_RescaleRange->setAutoFillBackground(false);
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/Ticon/Icons/ResetScaleRange.svg"), QSize(), QIcon::Normal, QIcon::Off);
        btn_RescaleRange->setIcon(icon);

        horizontalLayout->addWidget(btn_RescaleRange);

        btn_SetRange = new QPushButton(scrollAreaWidgetContents_2);
        btn_SetRange->setObjectName(QString::fromUtf8("btn_SetRange"));
        sizePolicy1.setHeightForWidth(btn_SetRange->sizePolicy().hasHeightForWidth());
        btn_SetRange->setSizePolicy(sizePolicy1);
        btn_SetRange->setContextMenuPolicy(Qt::NoContextMenu);
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/Ticon/Icons/setScaleRange.svg"), QSize(), QIcon::Normal, QIcon::Off);
        btn_SetRange->setIcon(icon1);

        horizontalLayout->addWidget(btn_SetRange);

        btn_IsShowColorLegend = new QPushButton(scrollAreaWidgetContents_2);
        btn_IsShowColorLegend->setObjectName(QString::fromUtf8("btn_IsShowColorLegend"));
        sizePolicy1.setHeightForWidth(btn_IsShowColorLegend->sizePolicy().hasHeightForWidth());
        btn_IsShowColorLegend->setSizePolicy(sizePolicy1);
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/Ticon/Icons/ScalarBar.svg"), QSize(), QIcon::Normal, QIcon::Off);
        btn_IsShowColorLegend->setIcon(icon2);

        horizontalLayout->addWidget(btn_IsShowColorLegend);

        horizontalLayout->setStretch(0, 1);

        verticalLayout->addLayout(horizontalLayout);

        widget_DataRangeSlider = new igQtDataRangeSlider(scrollAreaWidgetContents_2);
        widget_DataRangeSlider->setObjectName(QString::fromUtf8("widget_DataRangeSlider"));
        widget_DataRangeSlider->setMinimumSize(QSize(0, 50));

        verticalLayout->addWidget(widget_DataRangeSlider);

        labelScalarInfo = new QLabel(scrollAreaWidgetContents_2);
        labelScalarInfo->setObjectName(QString::fromUtf8("labelScalarInfo"));
        labelScalarInfo->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignTop);

        verticalLayout->addWidget(labelScalarInfo);

        verticalLayout->setStretch(5, 1);
        scrollArea->setWidget(scrollAreaWidgetContents_2);

        gridLayout->addWidget(scrollArea, 0, 0, 1, 1);


        retranslateUi(ScalarView);

        QMetaObject::connectSlotsByName(ScalarView);
    } // setupUi

    void retranslateUi(QWidget *ScalarView)
    {
        ScalarView->setWindowTitle(QCoreApplication::translate("ScalarView", "Form", nullptr));
        label_10->setText(QCoreApplication::translate("ScalarView", "\346\225\260\346\215\256\346\235\245\346\272\220", nullptr));
        label->setText(QCoreApplication::translate("ScalarView", "\347\211\271\345\276\201\346\225\260\346\215\256", nullptr));
        btn_EditColorMap->setText(QCoreApplication::translate("ScalarView", "Edit Color Map", nullptr));
#if QT_CONFIG(tooltip)
        btn_RescaleRange->setToolTip(QCoreApplication::translate("ScalarView", "<html><head/><body><p>Rescale Range</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
        btn_RescaleRange->setText(QString());
#if QT_CONFIG(tooltip)
        btn_SetRange->setToolTip(QCoreApplication::translate("ScalarView", "<html><head/><body><p>Set Range</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
        btn_SetRange->setText(QString());
#if QT_CONFIG(tooltip)
        btn_IsShowColorLegend->setToolTip(QCoreApplication::translate("ScalarView", "<html><head/><body><p>Show/Hide color legend</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
        btn_IsShowColorLegend->setText(QString());
        labelScalarInfo->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class ScalarView: public Ui_ScalarView {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SCALARVIEW_H
