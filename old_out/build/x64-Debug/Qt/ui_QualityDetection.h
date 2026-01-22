/********************************************************************************
** Form generated from reading UI file 'QualityDetection.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_QUALITYDETECTION_H
#define UI_QUALITYDETECTION_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_QualityDetection
{
public:
    QVBoxLayout *verticalLayout_2;
    QScrollArea *scrollArea;
    QWidget *scrollAreaWidgetContents;
    QVBoxLayout *verticalLayout;
    QGroupBox *groupBox_16;
    QVBoxLayout *verticalLayout_28;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_5;
    QComboBox *triMeshComboBox;
    QLabel *labelTriMetric;
    QGroupBox *groupBox_19;
    QVBoxLayout *verticalLayout_32;
    QHBoxLayout *horizontalLayout_9;
    QLabel *label_8;
    QComboBox *quadMeshComboBox;
    QLabel *labelQuadMetric;
    QGroupBox *groupBox_18;
    QVBoxLayout *verticalLayout_31;
    QHBoxLayout *horizontalLayout_8;
    QLabel *label_7;
    QComboBox *tetMeshComboBox;
    QLabel *labelTetMetric;
    QGroupBox *groupBox_17;
    QVBoxLayout *verticalLayout_30;
    QHBoxLayout *horizontalLayout_5;
    QLabel *label_6;
    QComboBox *hexMeshComboBox;
    QLabel *labelHexMetric;

    void setupUi(QWidget *QualityDetection)
    {
        if (QualityDetection->objectName().isEmpty())
            QualityDetection->setObjectName(QString::fromUtf8("QualityDetection"));
        QualityDetection->resize(327, 408);
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(QualityDetection->sizePolicy().hasHeightForWidth());
        QualityDetection->setSizePolicy(sizePolicy);
        verticalLayout_2 = new QVBoxLayout(QualityDetection);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setSizeConstraint(QLayout::SetDefaultConstraint);
        scrollArea = new QScrollArea(QualityDetection);
        scrollArea->setObjectName(QString::fromUtf8("scrollArea"));
        sizePolicy.setHeightForWidth(scrollArea->sizePolicy().hasHeightForWidth());
        scrollArea->setSizePolicy(sizePolicy);
        scrollArea->setLayoutDirection(Qt::LeftToRight);
        scrollArea->setMidLineWidth(0);
        scrollArea->setWidgetResizable(true);
        scrollArea->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName(QString::fromUtf8("scrollAreaWidgetContents"));
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 307, 388));
        verticalLayout = new QVBoxLayout(scrollAreaWidgetContents);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        groupBox_16 = new QGroupBox(scrollAreaWidgetContents);
        groupBox_16->setObjectName(QString::fromUtf8("groupBox_16"));
        verticalLayout_28 = new QVBoxLayout(groupBox_16);
        verticalLayout_28->setObjectName(QString::fromUtf8("verticalLayout_28"));
        verticalLayout_28->setContentsMargins(5, 5, 5, 5);
        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        label_5 = new QLabel(groupBox_16);
        label_5->setObjectName(QString::fromUtf8("label_5"));

        horizontalLayout_3->addWidget(label_5);

        triMeshComboBox = new QComboBox(groupBox_16);
        triMeshComboBox->addItem(QString());
        triMeshComboBox->addItem(QString());
        triMeshComboBox->addItem(QString());
        triMeshComboBox->addItem(QString());
        triMeshComboBox->addItem(QString());
        triMeshComboBox->addItem(QString());
        triMeshComboBox->addItem(QString());
        triMeshComboBox->setObjectName(QString::fromUtf8("triMeshComboBox"));

        horizontalLayout_3->addWidget(triMeshComboBox);


        verticalLayout_28->addLayout(horizontalLayout_3);

        labelTriMetric = new QLabel(groupBox_16);
        labelTriMetric->setObjectName(QString::fromUtf8("labelTriMetric"));

        verticalLayout_28->addWidget(labelTriMetric);


        verticalLayout->addWidget(groupBox_16);

        groupBox_19 = new QGroupBox(scrollAreaWidgetContents);
        groupBox_19->setObjectName(QString::fromUtf8("groupBox_19"));
        verticalLayout_32 = new QVBoxLayout(groupBox_19);
        verticalLayout_32->setObjectName(QString::fromUtf8("verticalLayout_32"));
        verticalLayout_32->setContentsMargins(5, 5, 5, 5);
        horizontalLayout_9 = new QHBoxLayout();
        horizontalLayout_9->setObjectName(QString::fromUtf8("horizontalLayout_9"));
        label_8 = new QLabel(groupBox_19);
        label_8->setObjectName(QString::fromUtf8("label_8"));

        horizontalLayout_9->addWidget(label_8);

        quadMeshComboBox = new QComboBox(groupBox_19);
        quadMeshComboBox->addItem(QString());
        quadMeshComboBox->addItem(QString());
        quadMeshComboBox->addItem(QString());
        quadMeshComboBox->addItem(QString());
        quadMeshComboBox->addItem(QString());
        quadMeshComboBox->addItem(QString());
        quadMeshComboBox->addItem(QString());
        quadMeshComboBox->addItem(QString());
        quadMeshComboBox->addItem(QString());
        quadMeshComboBox->addItem(QString());
        quadMeshComboBox->setObjectName(QString::fromUtf8("quadMeshComboBox"));

        horizontalLayout_9->addWidget(quadMeshComboBox);


        verticalLayout_32->addLayout(horizontalLayout_9);

        labelQuadMetric = new QLabel(groupBox_19);
        labelQuadMetric->setObjectName(QString::fromUtf8("labelQuadMetric"));

        verticalLayout_32->addWidget(labelQuadMetric);


        verticalLayout->addWidget(groupBox_19);

        groupBox_18 = new QGroupBox(scrollAreaWidgetContents);
        groupBox_18->setObjectName(QString::fromUtf8("groupBox_18"));
        verticalLayout_31 = new QVBoxLayout(groupBox_18);
        verticalLayout_31->setObjectName(QString::fromUtf8("verticalLayout_31"));
        verticalLayout_31->setContentsMargins(5, 5, 5, 5);
        horizontalLayout_8 = new QHBoxLayout();
        horizontalLayout_8->setObjectName(QString::fromUtf8("horizontalLayout_8"));
        label_7 = new QLabel(groupBox_18);
        label_7->setObjectName(QString::fromUtf8("label_7"));

        horizontalLayout_8->addWidget(label_7);

        tetMeshComboBox = new QComboBox(groupBox_18);
        tetMeshComboBox->addItem(QString());
        tetMeshComboBox->addItem(QString());
        tetMeshComboBox->addItem(QString());
        tetMeshComboBox->addItem(QString());
        tetMeshComboBox->addItem(QString());
        tetMeshComboBox->addItem(QString());
        tetMeshComboBox->addItem(QString());
        tetMeshComboBox->addItem(QString());
        tetMeshComboBox->addItem(QString());
        tetMeshComboBox->setObjectName(QString::fromUtf8("tetMeshComboBox"));

        horizontalLayout_8->addWidget(tetMeshComboBox);


        verticalLayout_31->addLayout(horizontalLayout_8);

        labelTetMetric = new QLabel(groupBox_18);
        labelTetMetric->setObjectName(QString::fromUtf8("labelTetMetric"));

        verticalLayout_31->addWidget(labelTetMetric);


        verticalLayout->addWidget(groupBox_18);

        groupBox_17 = new QGroupBox(scrollAreaWidgetContents);
        groupBox_17->setObjectName(QString::fromUtf8("groupBox_17"));
        sizePolicy.setHeightForWidth(groupBox_17->sizePolicy().hasHeightForWidth());
        groupBox_17->setSizePolicy(sizePolicy);
        verticalLayout_30 = new QVBoxLayout(groupBox_17);
        verticalLayout_30->setObjectName(QString::fromUtf8("verticalLayout_30"));
        verticalLayout_30->setContentsMargins(5, 5, 5, 5);
        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        label_6 = new QLabel(groupBox_17);
        label_6->setObjectName(QString::fromUtf8("label_6"));

        horizontalLayout_5->addWidget(label_6);

        hexMeshComboBox = new QComboBox(groupBox_17);
        hexMeshComboBox->addItem(QString());
        hexMeshComboBox->addItem(QString());
        hexMeshComboBox->addItem(QString());
        hexMeshComboBox->addItem(QString());
        hexMeshComboBox->addItem(QString());
        hexMeshComboBox->addItem(QString());
        hexMeshComboBox->addItem(QString());
        hexMeshComboBox->addItem(QString());
        hexMeshComboBox->addItem(QString());
        hexMeshComboBox->addItem(QString());
        hexMeshComboBox->setObjectName(QString::fromUtf8("hexMeshComboBox"));

        horizontalLayout_5->addWidget(hexMeshComboBox);


        verticalLayout_30->addLayout(horizontalLayout_5);

        labelHexMetric = new QLabel(groupBox_17);
        labelHexMetric->setObjectName(QString::fromUtf8("labelHexMetric"));

        verticalLayout_30->addWidget(labelHexMetric);


        verticalLayout->addWidget(groupBox_17);

        scrollArea->setWidget(scrollAreaWidgetContents);

        verticalLayout_2->addWidget(scrollArea);


        retranslateUi(QualityDetection);

        QMetaObject::connectSlotsByName(QualityDetection);
    } // setupUi

    void retranslateUi(QWidget *QualityDetection)
    {
        QualityDetection->setWindowTitle(QCoreApplication::translate("QualityDetection", "Form", nullptr));
        groupBox_16->setTitle(QCoreApplication::translate("QualityDetection", "\344\270\211\350\247\222\345\275\242\347\275\221\346\240\274\350\264\250\351\207\217", nullptr));
        label_5->setText(QCoreApplication::translate("QualityDetection", "\350\264\250\351\207\217\346\214\207\346\240\207", nullptr));
        triMeshComboBox->setItemText(0, QString());
        triMeshComboBox->setItemText(1, QCoreApplication::translate("QualityDetection", "\351\235\242\347\247\257", nullptr));
        triMeshComboBox->setItemText(2, QCoreApplication::translate("QualityDetection", "\346\234\200\345\244\247\345\206\205\350\247\222", nullptr));
        triMeshComboBox->setItemText(3, QCoreApplication::translate("QualityDetection", "\346\234\200\345\260\217\345\206\205\350\247\222", nullptr));
        triMeshComboBox->setItemText(4, QCoreApplication::translate("QualityDetection", "\351\233\205\345\205\213\346\257\224", nullptr));
        triMeshComboBox->setItemText(5, QCoreApplication::translate("QualityDetection", "\347\272\265\346\250\252\346\257\224", nullptr));
        triMeshComboBox->setItemText(6, QCoreApplication::translate("QualityDetection", "\351\225\277\345\256\275\346\257\224", nullptr));

        triMeshComboBox->setCurrentText(QString());
        labelTriMetric->setText(QString());
        groupBox_19->setTitle(QCoreApplication::translate("QualityDetection", "\345\233\233\350\276\271\345\275\242\347\275\221\346\240\274\350\264\250\351\207\217", nullptr));
        label_8->setText(QCoreApplication::translate("QualityDetection", "\350\264\250\351\207\217\346\214\207\346\240\207", nullptr));
        quadMeshComboBox->setItemText(0, QString());
        quadMeshComboBox->setItemText(1, QCoreApplication::translate("QualityDetection", "\351\235\242\347\247\257", nullptr));
        quadMeshComboBox->setItemText(2, QCoreApplication::translate("QualityDetection", "\346\234\200\345\244\247\345\206\205\350\247\222", nullptr));
        quadMeshComboBox->setItemText(3, QCoreApplication::translate("QualityDetection", "\346\234\200\345\260\217\345\206\205\350\247\222", nullptr));
        quadMeshComboBox->setItemText(4, QCoreApplication::translate("QualityDetection", "\351\233\205\345\205\213\346\257\224", nullptr));
        quadMeshComboBox->setItemText(5, QCoreApplication::translate("QualityDetection", "\347\272\265\346\250\252\346\257\224", nullptr));
        quadMeshComboBox->setItemText(6, QCoreApplication::translate("QualityDetection", "\351\225\277\345\256\275\346\257\224", nullptr));
        quadMeshComboBox->setItemText(7, QCoreApplication::translate("QualityDetection", "\347\277\230\346\233\262", nullptr));
        quadMeshComboBox->setItemText(8, QCoreApplication::translate("QualityDetection", "\351\224\245\345\272\246", nullptr));
        quadMeshComboBox->setItemText(9, QCoreApplication::translate("QualityDetection", "\346\255\252\346\226\234\345\272\246", nullptr));

        quadMeshComboBox->setCurrentText(QString());
        labelQuadMetric->setText(QString());
        groupBox_18->setTitle(QCoreApplication::translate("QualityDetection", "\345\233\233\351\235\242\344\275\223\347\275\221\346\240\274\350\264\250\351\207\217", nullptr));
        label_7->setText(QCoreApplication::translate("QualityDetection", "\350\264\250\351\207\217\346\214\207\346\240\207", nullptr));
        tetMeshComboBox->setItemText(0, QString());
        tetMeshComboBox->setItemText(1, QCoreApplication::translate("QualityDetection", "\344\275\223\347\247\257", nullptr));
        tetMeshComboBox->setItemText(2, QCoreApplication::translate("QualityDetection", "\347\272\265\346\250\252\346\257\224", nullptr));
        tetMeshComboBox->setItemText(3, QCoreApplication::translate("QualityDetection", "\351\233\205\345\205\213\346\257\224", nullptr));
        tetMeshComboBox->setItemText(4, QCoreApplication::translate("QualityDetection", "\345\241\214\351\231\267\347\216\207", nullptr));
        tetMeshComboBox->setItemText(5, QCoreApplication::translate("QualityDetection", "\346\255\252\346\226\234\345\272\246", nullptr));
        tetMeshComboBox->setItemText(6, QCoreApplication::translate("QualityDetection", "\345\206\205\350\247\222", nullptr));
        tetMeshComboBox->setItemText(7, QCoreApplication::translate("QualityDetection", "\351\225\277\345\256\275\346\257\224", nullptr));
        tetMeshComboBox->setItemText(8, QCoreApplication::translate("QualityDetection", "\347\255\211\350\247\222\346\226\234\347\216\207", nullptr));

        tetMeshComboBox->setCurrentText(QString());
        labelTetMetric->setText(QString());
        groupBox_17->setTitle(QCoreApplication::translate("QualityDetection", "\345\205\255\351\235\242\344\275\223\347\275\221\346\240\274\350\264\250\351\207\217", nullptr));
        label_6->setText(QCoreApplication::translate("QualityDetection", "\350\264\250\351\207\217\346\214\207\346\240\207", nullptr));
        hexMeshComboBox->setItemText(0, QString());
        hexMeshComboBox->setItemText(1, QCoreApplication::translate("QualityDetection", "\344\275\223\347\247\257", nullptr));
        hexMeshComboBox->setItemText(2, QCoreApplication::translate("QualityDetection", "\351\224\245\345\272\246", nullptr));
        hexMeshComboBox->setItemText(3, QCoreApplication::translate("QualityDetection", "\351\233\205\345\205\213\346\257\224", nullptr));
        hexMeshComboBox->setItemText(4, QCoreApplication::translate("QualityDetection", "\351\225\277\345\256\275\346\257\224", nullptr));
        hexMeshComboBox->setItemText(5, QCoreApplication::translate("QualityDetection", "\346\234\200\345\244\247\351\225\277\345\256\275\346\257\224", nullptr));
        hexMeshComboBox->setItemText(6, QCoreApplication::translate("QualityDetection", "\346\255\252\346\226\234\345\272\246", nullptr));
        hexMeshComboBox->setItemText(7, QCoreApplication::translate("QualityDetection", "\344\274\270\345\261\225\345\272\246", nullptr));
        hexMeshComboBox->setItemText(8, QCoreApplication::translate("QualityDetection", "\345\257\271\350\247\222\347\272\277\351\225\277\345\272\246\346\257\224\345\200\274", nullptr));
        hexMeshComboBox->setItemText(9, QCoreApplication::translate("QualityDetection", "\347\233\270\345\257\271\345\244\247\345\260\217\345\271\263\346\226\271", nullptr));

        hexMeshComboBox->setCurrentText(QString());
        labelHexMetric->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class QualityDetection: public Ui_QualityDetection {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_QUALITYDETECTION_H
