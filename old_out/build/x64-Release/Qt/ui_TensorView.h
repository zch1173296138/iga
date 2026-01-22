/********************************************************************************
** Form generated from reading UI file 'TensorView.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_TENSORVIEW_H
#define UI_TENSORVIEW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSlider>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_TensorView
{
public:
    QGridLayout *gridLayout;
    QScrollArea *scrollArea;
    QWidget *scrollAreaWidgetContents_2;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout_5;
    QLabel *label_10;
    QComboBox *TensorInfoComboBox;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_2;
    QComboBox *GlyphTypeComboBox;
    QPushButton *btn_Apply;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_ColorFrom;
    QComboBox *ScalarInfoComboBox;
    QHBoxLayout *horizontalLayout;
    QLabel *label_ScaleData;
    QSlider *horizontalSlider_ScaleSlider;
    QLineEdit *lineEdit_TensorScale;
    QHBoxLayout *horizontalLayout_4;
    QPushButton *btn_GenerateVector;
    QSpacerItem *verticalSpacer;

    void setupUi(QWidget *TensorView)
    {
        if (TensorView->objectName().isEmpty())
            TensorView->setObjectName(QString::fromUtf8("TensorView"));
        TensorView->resize(574, 282);
        gridLayout = new QGridLayout(TensorView);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        scrollArea = new QScrollArea(TensorView);
        scrollArea->setObjectName(QString::fromUtf8("scrollArea"));
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(scrollArea->sizePolicy().hasHeightForWidth());
        scrollArea->setSizePolicy(sizePolicy);
        scrollArea->setWidgetResizable(true);
        scrollAreaWidgetContents_2 = new QWidget();
        scrollAreaWidgetContents_2->setObjectName(QString::fromUtf8("scrollAreaWidgetContents_2"));
        scrollAreaWidgetContents_2->setGeometry(QRect(0, 0, 554, 262));
        verticalLayout = new QVBoxLayout(scrollAreaWidgetContents_2);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(5, 1, 5, 1);
        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        horizontalLayout_5->setSizeConstraint(QLayout::SetFixedSize);
        horizontalLayout_5->setContentsMargins(-1, -1, 0, -1);
        label_10 = new QLabel(scrollAreaWidgetContents_2);
        label_10->setObjectName(QString::fromUtf8("label_10"));
        QSizePolicy sizePolicy1(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(label_10->sizePolicy().hasHeightForWidth());
        label_10->setSizePolicy(sizePolicy1);
        label_10->setMaximumSize(QSize(100, 20));
        label_10->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);

        horizontalLayout_5->addWidget(label_10);

        TensorInfoComboBox = new QComboBox(scrollAreaWidgetContents_2);
        TensorInfoComboBox->setObjectName(QString::fromUtf8("TensorInfoComboBox"));
        sizePolicy1.setHeightForWidth(TensorInfoComboBox->sizePolicy().hasHeightForWidth());
        TensorInfoComboBox->setSizePolicy(sizePolicy1);
        TensorInfoComboBox->setMaximumSize(QSize(16777215, 20));

        horizontalLayout_5->addWidget(TensorInfoComboBox);

        horizontalLayout_5->setStretch(0, 1);
        horizontalLayout_5->setStretch(1, 3);

        verticalLayout->addLayout(horizontalLayout_5);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalLayout_2->setContentsMargins(-1, -1, 0, -1);
        label_2 = new QLabel(scrollAreaWidgetContents_2);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        sizePolicy1.setHeightForWidth(label_2->sizePolicy().hasHeightForWidth());
        label_2->setSizePolicy(sizePolicy1);
        label_2->setMinimumSize(QSize(0, 0));
        label_2->setMaximumSize(QSize(100, 20));
        label_2->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);

        horizontalLayout_2->addWidget(label_2);

        GlyphTypeComboBox = new QComboBox(scrollAreaWidgetContents_2);
        GlyphTypeComboBox->addItem(QString());
        GlyphTypeComboBox->setObjectName(QString::fromUtf8("GlyphTypeComboBox"));
        GlyphTypeComboBox->setMaximumSize(QSize(16777215, 20));

        horizontalLayout_2->addWidget(GlyphTypeComboBox);

        btn_Apply = new QPushButton(scrollAreaWidgetContents_2);
        btn_Apply->setObjectName(QString::fromUtf8("btn_Apply"));

        horizontalLayout_2->addWidget(btn_Apply);

        horizontalLayout_2->setStretch(0, 2);
        horizontalLayout_2->setStretch(1, 5);
        horizontalLayout_2->setStretch(2, 1);

        verticalLayout->addLayout(horizontalLayout_2);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        label_ColorFrom = new QLabel(scrollAreaWidgetContents_2);
        label_ColorFrom->setObjectName(QString::fromUtf8("label_ColorFrom"));
        sizePolicy1.setHeightForWidth(label_ColorFrom->sizePolicy().hasHeightForWidth());
        label_ColorFrom->setSizePolicy(sizePolicy1);
        label_ColorFrom->setMaximumSize(QSize(100, 20));

        horizontalLayout_3->addWidget(label_ColorFrom);

        ScalarInfoComboBox = new QComboBox(scrollAreaWidgetContents_2);
        ScalarInfoComboBox->setObjectName(QString::fromUtf8("ScalarInfoComboBox"));

        horizontalLayout_3->addWidget(ScalarInfoComboBox);

        horizontalLayout_3->setStretch(0, 1);
        horizontalLayout_3->setStretch(1, 3);

        verticalLayout->addLayout(horizontalLayout_3);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setSizeConstraint(QLayout::SetFixedSize);
        horizontalLayout->setContentsMargins(-1, -1, 0, -1);
        label_ScaleData = new QLabel(scrollAreaWidgetContents_2);
        label_ScaleData->setObjectName(QString::fromUtf8("label_ScaleData"));
        sizePolicy1.setHeightForWidth(label_ScaleData->sizePolicy().hasHeightForWidth());
        label_ScaleData->setSizePolicy(sizePolicy1);
        label_ScaleData->setMaximumSize(QSize(100, 20));
        label_ScaleData->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);

        horizontalLayout->addWidget(label_ScaleData);

        horizontalSlider_ScaleSlider = new QSlider(scrollAreaWidgetContents_2);
        horizontalSlider_ScaleSlider->setObjectName(QString::fromUtf8("horizontalSlider_ScaleSlider"));
        sizePolicy1.setHeightForWidth(horizontalSlider_ScaleSlider->sizePolicy().hasHeightForWidth());
        horizontalSlider_ScaleSlider->setSizePolicy(sizePolicy1);
        horizontalSlider_ScaleSlider->setMaximumSize(QSize(16777215, 20));
        horizontalSlider_ScaleSlider->setOrientation(Qt::Horizontal);

        horizontalLayout->addWidget(horizontalSlider_ScaleSlider);

        lineEdit_TensorScale = new QLineEdit(scrollAreaWidgetContents_2);
        lineEdit_TensorScale->setObjectName(QString::fromUtf8("lineEdit_TensorScale"));

        horizontalLayout->addWidget(lineEdit_TensorScale);

        horizontalLayout->setStretch(0, 2);
        horizontalLayout->setStretch(1, 5);
        horizontalLayout->setStretch(2, 2);

        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        btn_GenerateVector = new QPushButton(scrollAreaWidgetContents_2);
        btn_GenerateVector->setObjectName(QString::fromUtf8("btn_GenerateVector"));

        horizontalLayout_4->addWidget(btn_GenerateVector);


        verticalLayout->addLayout(horizontalLayout_4);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer);

        scrollArea->setWidget(scrollAreaWidgetContents_2);

        gridLayout->addWidget(scrollArea, 0, 0, 1, 1);


        retranslateUi(TensorView);

        QMetaObject::connectSlotsByName(TensorView);
    } // setupUi

    void retranslateUi(QWidget *TensorView)
    {
        TensorView->setWindowTitle(QCoreApplication::translate("TensorView", "Form", nullptr));
        label_10->setText(QCoreApplication::translate("TensorView", "\345\274\240\351\207\217\346\225\260\346\215\256\346\235\245\346\272\220", nullptr));
        label_2->setText(QCoreApplication::translate("TensorView", "\345\233\276\345\205\203\347\247\215\347\261\273  ", nullptr));
        GlyphTypeComboBox->setItemText(0, QCoreApplication::translate("TensorView", "\346\244\255\347\220\203", nullptr));

        btn_Apply->setText(QCoreApplication::translate("TensorView", "\345\272\224\347\224\250", nullptr));
        label_ColorFrom->setText(QCoreApplication::translate("TensorView", "\351\242\234\350\211\262\346\235\245\346\272\220", nullptr));
        label_ScaleData->setText(QCoreApplication::translate("TensorView", "\347\274\251\346\224\276\346\257\224\344\276\213", nullptr));
        btn_GenerateVector->setText(QCoreApplication::translate("TensorView", "\347\237\251\351\230\265\347\211\271\345\276\201\347\224\237\346\210\220\347\237\242\351\207\217\345\234\272", nullptr));
    } // retranslateUi

};

namespace Ui {
    class TensorView: public Ui_TensorView {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_TENSORVIEW_H
