/********************************************************************************
** Form generated from reading UI file 'igVector.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_IGVECTOR_H
#define UI_IGVECTOR_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSlider>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_igVector
{
public:
    QLabel *label;
    QLabel *label_2;
    QLabel *label_3;
    QLabel *label_4;
    QSlider *horizontalSlider;
    QSlider *horizontalSlider_2;
    QSlider *horizontalSlider_3;
    QLabel *label_5;
    QSlider *horizontalSlider_4;

    void setupUi(QWidget *igVector)
    {
        if (igVector->objectName().isEmpty())
            igVector->setObjectName(QString::fromUtf8("igVector"));
        igVector->resize(248, 177);
        label = new QLabel(igVector);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(20, 0, 161, 61));
        label_2 = new QLabel(igVector);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(20, 65, 54, 12));
        label_3 = new QLabel(igVector);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setGeometry(QRect(20, 95, 54, 12));
        label_4 = new QLabel(igVector);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        label_4->setGeometry(QRect(20, 125, 54, 12));
        horizontalSlider = new QSlider(igVector);
        horizontalSlider->setObjectName(QString::fromUtf8("horizontalSlider"));
        horizontalSlider->setGeometry(QRect(80, 60, 140, 20));
        horizontalSlider->setOrientation(Qt::Horizontal);
        horizontalSlider_2 = new QSlider(igVector);
        horizontalSlider_2->setObjectName(QString::fromUtf8("horizontalSlider_2"));
        horizontalSlider_2->setGeometry(QRect(80, 90, 140, 20));
        horizontalSlider_2->setOrientation(Qt::Horizontal);
        horizontalSlider_3 = new QSlider(igVector);
        horizontalSlider_3->setObjectName(QString::fromUtf8("horizontalSlider_3"));
        horizontalSlider_3->setGeometry(QRect(80, 120, 140, 20));
        horizontalSlider_3->setOrientation(Qt::Horizontal);
        label_5 = new QLabel(igVector);
        label_5->setObjectName(QString::fromUtf8("label_5"));
        label_5->setGeometry(QRect(20, 155, 54, 12));
        horizontalSlider_4 = new QSlider(igVector);
        horizontalSlider_4->setObjectName(QString::fromUtf8("horizontalSlider_4"));
        horizontalSlider_4->setGeometry(QRect(80, 150, 140, 20));
        horizontalSlider_4->setOrientation(Qt::Horizontal);

        retranslateUi(igVector);

        QMetaObject::connectSlotsByName(igVector);
    } // setupUi

    void retranslateUi(QWidget *igVector)
    {
        igVector->setWindowTitle(QCoreApplication::translate("igVector", "Form", nullptr));
        label->setText(QCoreApplication::translate("igVector", "\347\237\242\351\207\217\345\217\257\350\247\206\345\214\226", nullptr));
        label_2->setText(QCoreApplication::translate("igVector", "\345\244\264\351\203\250\347\233\264\345\276\204", nullptr));
        label_3->setText(QCoreApplication::translate("igVector", "\345\244\264\351\203\250\351\225\277\345\272\246", nullptr));
        label_4->setText(QCoreApplication::translate("igVector", "\345\260\276\351\203\250\347\233\264\345\276\204", nullptr));
        label_5->setText(QCoreApplication::translate("igVector", "\345\260\276\351\203\250\351\225\277\345\272\246", nullptr));
    } // retranslateUi

};

namespace Ui {
    class igVector: public Ui_igVector {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_IGVECTOR_H
