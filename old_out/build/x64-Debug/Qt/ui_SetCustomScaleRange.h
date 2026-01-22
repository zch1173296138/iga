/********************************************************************************
** Form generated from reading UI file 'SetCustomScaleRange.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SETCUSTOMSCALERANGE_H
#define UI_SETCUSTOMSCALERANGE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_SetCustomScaleRange
{
public:
    QGridLayout *gridLayout;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *btnRescale;
    QPushButton *btnCancle;
    QLabel *label;
    QHBoxLayout *horizontalLayout;
    QLineEdit *lineEdit_min;
    QLabel *label_2;
    QLineEdit *lineEdit_max;
    QSpacerItem *verticalSpacer;

    void setupUi(QWidget *SetCustomScaleRange)
    {
        if (SetCustomScaleRange->objectName().isEmpty())
            SetCustomScaleRange->setObjectName(QString::fromUtf8("SetCustomScaleRange"));
        SetCustomScaleRange->resize(564, 172);
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(SetCustomScaleRange->sizePolicy().hasHeightForWidth());
        SetCustomScaleRange->setSizePolicy(sizePolicy);
        SetCustomScaleRange->setMouseTracking(false);
        SetCustomScaleRange->setAcceptDrops(true);
        SetCustomScaleRange->setAutoFillBackground(false);
        gridLayout = new QGridLayout(SetCustomScaleRange);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalLayout_2->setSizeConstraint(QLayout::SetMinimumSize);
        horizontalLayout_2->setContentsMargins(-1, 0, -1, -1);
        btnRescale = new QPushButton(SetCustomScaleRange);
        btnRescale->setObjectName(QString::fromUtf8("btnRescale"));
        QSizePolicy sizePolicy1(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(btnRescale->sizePolicy().hasHeightForWidth());
        btnRescale->setSizePolicy(sizePolicy1);
        btnRescale->setLayoutDirection(Qt::LeftToRight);

        horizontalLayout_2->addWidget(btnRescale);

        btnCancle = new QPushButton(SetCustomScaleRange);
        btnCancle->setObjectName(QString::fromUtf8("btnCancle"));
        sizePolicy1.setHeightForWidth(btnCancle->sizePolicy().hasHeightForWidth());
        btnCancle->setSizePolicy(sizePolicy1);
        btnCancle->setLayoutDirection(Qt::LeftToRight);

        horizontalLayout_2->addWidget(btnCancle);


        gridLayout->addLayout(horizontalLayout_2, 3, 1, 1, 1);

        label = new QLabel(SetCustomScaleRange);
        label->setObjectName(QString::fromUtf8("label"));
        QSizePolicy sizePolicy2(QSizePolicy::Expanding, QSizePolicy::Fixed);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(label->sizePolicy().hasHeightForWidth());
        label->setSizePolicy(sizePolicy2);

        gridLayout->addWidget(label, 0, 0, 1, 1);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setSizeConstraint(QLayout::SetDefaultConstraint);
        horizontalLayout->setContentsMargins(-1, 0, -1, -1);
        lineEdit_min = new QLineEdit(SetCustomScaleRange);
        lineEdit_min->setObjectName(QString::fromUtf8("lineEdit_min"));
        lineEdit_min->setMinimumSize(QSize(0, 30));
        lineEdit_min->setMaximumSize(QSize(16777215, 30));

        horizontalLayout->addWidget(lineEdit_min);

        label_2 = new QLabel(SetCustomScaleRange);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        sizePolicy1.setHeightForWidth(label_2->sizePolicy().hasHeightForWidth());
        label_2->setSizePolicy(sizePolicy1);
        label_2->setMinimumSize(QSize(0, 10));

        horizontalLayout->addWidget(label_2);

        lineEdit_max = new QLineEdit(SetCustomScaleRange);
        lineEdit_max->setObjectName(QString::fromUtf8("lineEdit_max"));
        QSizePolicy sizePolicy3(QSizePolicy::Expanding, QSizePolicy::Fixed);
        sizePolicy3.setHorizontalStretch(0);
        sizePolicy3.setVerticalStretch(30);
        sizePolicy3.setHeightForWidth(lineEdit_max->sizePolicy().hasHeightForWidth());
        lineEdit_max->setSizePolicy(sizePolicy3);
        lineEdit_max->setMinimumSize(QSize(0, 30));

        horizontalLayout->addWidget(lineEdit_max);


        gridLayout->addLayout(horizontalLayout, 1, 0, 1, 2);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        gridLayout->addItem(verticalSpacer, 2, 1, 1, 1);

        gridLayout->setRowMinimumHeight(0, 30);
        gridLayout->setRowMinimumHeight(1, 40);
        gridLayout->setRowMinimumHeight(2, 30);

        retranslateUi(SetCustomScaleRange);

        QMetaObject::connectSlotsByName(SetCustomScaleRange);
    } // setupUi

    void retranslateUi(QWidget *SetCustomScaleRange)
    {
        SetCustomScaleRange->setWindowTitle(QCoreApplication::translate("SetCustomScaleRange", "Form", nullptr));
        btnRescale->setText(QCoreApplication::translate("SetCustomScaleRange", "Rescale", nullptr));
        btnCancle->setText(QCoreApplication::translate("SetCustomScaleRange", "Cancle", nullptr));
        label->setText(QCoreApplication::translate("SetCustomScaleRange", "Enter the range for the color map", nullptr));
        label_2->setText(QCoreApplication::translate("SetCustomScaleRange", "-", nullptr));
    } // retranslateUi

};

namespace Ui {
    class SetCustomScaleRange: public Ui_SetCustomScaleRange {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SETCUSTOMSCALERANGE_H
