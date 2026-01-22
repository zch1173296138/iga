/********************************************************************************
** Form generated from reading UI file 'igStreamTracer.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_IGSTREAMTRACER_H
#define UI_IGSTREAMTRACER_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSlider>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_SteamLineTracer
{
public:
    QGridLayout *gridLayout;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_2;
    QPushButton *pushButton_2;
    QSlider *proportion_Slider;
    QPushButton *pushButton;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_3;
    QLineEdit *numOfSeedLineEdit;
    QLabel *label_5;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QComboBox *control_comboBox;
    QLabel *label_10;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_6;
    QLineEdit *lengthOfStep;
    QPushButton *generate_streamline_btn;
    QHBoxLayout *horizontalLayout_6;
    QLabel *label_4;
    QLineEdit *lengthOfStreamLine;
    QLabel *label_7;
    QHBoxLayout *horizontalLayout_5;
    QLabel *label_8;
    QLineEdit *terminalSpeed;
    QLabel *label_9;

    void setupUi(QWidget *SteamLineTracer)
    {
        if (SteamLineTracer->objectName().isEmpty())
            SteamLineTracer->setObjectName(QString::fromUtf8("SteamLineTracer"));
        SteamLineTracer->resize(331, 277);
        gridLayout = new QGridLayout(SteamLineTracer);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        label_2 = new QLabel(SteamLineTracer);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setLayoutDirection(Qt::LeftToRight);
        label_2->setAlignment(Qt::AlignCenter);

        horizontalLayout_4->addWidget(label_2);

        pushButton_2 = new QPushButton(SteamLineTracer);
        pushButton_2->setObjectName(QString::fromUtf8("pushButton_2"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/Ticon/Icons/VcrReverse.svg"), QSize(), QIcon::Normal, QIcon::Off);
        pushButton_2->setIcon(icon);

        horizontalLayout_4->addWidget(pushButton_2);

        proportion_Slider = new QSlider(SteamLineTracer);
        proportion_Slider->setObjectName(QString::fromUtf8("proportion_Slider"));
        proportion_Slider->setSingleStep(0);
        proportion_Slider->setValue(0);
        proportion_Slider->setOrientation(Qt::Horizontal);

        horizontalLayout_4->addWidget(proportion_Slider);

        pushButton = new QPushButton(SteamLineTracer);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/Ticon/Icons/VcrPlay.svg"), QSize(), QIcon::Normal, QIcon::Off);
        pushButton->setIcon(icon1);

        horizontalLayout_4->addWidget(pushButton);

        horizontalLayout_4->setStretch(0, 6);
        horizontalLayout_4->setStretch(1, 1);
        horizontalLayout_4->setStretch(2, 6);
        horizontalLayout_4->setStretch(3, 1);

        gridLayout->addLayout(horizontalLayout_4, 1, 0, 1, 1);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        label_3 = new QLabel(SteamLineTracer);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setAlignment(Qt::AlignCenter);

        horizontalLayout_2->addWidget(label_3);

        numOfSeedLineEdit = new QLineEdit(SteamLineTracer);
        numOfSeedLineEdit->setObjectName(QString::fromUtf8("numOfSeedLineEdit"));

        horizontalLayout_2->addWidget(numOfSeedLineEdit);

        label_5 = new QLabel(SteamLineTracer);
        label_5->setObjectName(QString::fromUtf8("label_5"));

        horizontalLayout_2->addWidget(label_5);

        horizontalLayout_2->setStretch(0, 1);
        horizontalLayout_2->setStretch(1, 1);

        gridLayout->addLayout(horizontalLayout_2, 2, 0, 1, 1);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        label = new QLabel(SteamLineTracer);
        label->setObjectName(QString::fromUtf8("label"));
        label->setAlignment(Qt::AlignCenter);

        horizontalLayout->addWidget(label);

        control_comboBox = new QComboBox(SteamLineTracer);
        control_comboBox->addItem(QString());
        control_comboBox->addItem(QString());
        control_comboBox->addItem(QString());
        control_comboBox->setObjectName(QString::fromUtf8("control_comboBox"));

        horizontalLayout->addWidget(control_comboBox);

        label_10 = new QLabel(SteamLineTracer);
        label_10->setObjectName(QString::fromUtf8("label_10"));

        horizontalLayout->addWidget(label_10);

        horizontalLayout->setStretch(0, 1);
        horizontalLayout->setStretch(1, 1);

        gridLayout->addLayout(horizontalLayout, 0, 0, 1, 1);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        label_6 = new QLabel(SteamLineTracer);
        label_6->setObjectName(QString::fromUtf8("label_6"));
        label_6->setAlignment(Qt::AlignCenter);

        horizontalLayout_3->addWidget(label_6);

        lengthOfStep = new QLineEdit(SteamLineTracer);
        lengthOfStep->setObjectName(QString::fromUtf8("lengthOfStep"));

        horizontalLayout_3->addWidget(lengthOfStep);

        generate_streamline_btn = new QPushButton(SteamLineTracer);
        generate_streamline_btn->setObjectName(QString::fromUtf8("generate_streamline_btn"));
        generate_streamline_btn->setEnabled(true);
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/Ticon/Icons/check.png"), QSize(), QIcon::Normal, QIcon::Off);
        generate_streamline_btn->setIcon(icon2);

        horizontalLayout_3->addWidget(generate_streamline_btn);

        horizontalLayout_3->setStretch(0, 1);
        horizontalLayout_3->setStretch(1, 1);

        gridLayout->addLayout(horizontalLayout_3, 5, 0, 1, 1);

        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        label_4 = new QLabel(SteamLineTracer);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        label_4->setLayoutDirection(Qt::LeftToRight);
        label_4->setTextFormat(Qt::AutoText);
        label_4->setAlignment(Qt::AlignCenter);

        horizontalLayout_6->addWidget(label_4);

        lengthOfStreamLine = new QLineEdit(SteamLineTracer);
        lengthOfStreamLine->setObjectName(QString::fromUtf8("lengthOfStreamLine"));

        horizontalLayout_6->addWidget(lengthOfStreamLine);

        label_7 = new QLabel(SteamLineTracer);
        label_7->setObjectName(QString::fromUtf8("label_7"));

        horizontalLayout_6->addWidget(label_7);

        horizontalLayout_6->setStretch(0, 1);
        horizontalLayout_6->setStretch(1, 1);

        gridLayout->addLayout(horizontalLayout_6, 3, 0, 1, 1);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        label_8 = new QLabel(SteamLineTracer);
        label_8->setObjectName(QString::fromUtf8("label_8"));
        label_8->setAlignment(Qt::AlignCenter);

        horizontalLayout_5->addWidget(label_8);

        terminalSpeed = new QLineEdit(SteamLineTracer);
        terminalSpeed->setObjectName(QString::fromUtf8("terminalSpeed"));

        horizontalLayout_5->addWidget(terminalSpeed);

        label_9 = new QLabel(SteamLineTracer);
        label_9->setObjectName(QString::fromUtf8("label_9"));

        horizontalLayout_5->addWidget(label_9);

        horizontalLayout_5->setStretch(0, 1);
        horizontalLayout_5->setStretch(1, 1);

        gridLayout->addLayout(horizontalLayout_5, 4, 0, 1, 1);


        retranslateUi(SteamLineTracer);

        control_comboBox->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(SteamLineTracer);
    } // setupUi

    void retranslateUi(QWidget *SteamLineTracer)
    {
        SteamLineTracer->setWindowTitle(QCoreApplication::translate("SteamLineTracer", "Form", nullptr));
        label_2->setText(QCoreApplication::translate("SteamLineTracer", "\346\210\252\351\235\242\351\200\211\346\213\251", nullptr));
        pushButton_2->setText(QString());
        pushButton->setText(QString());
        label_3->setText(QCoreApplication::translate("SteamLineTracer", "\347\247\215\345\255\220\347\202\271\346\225\260\351\207\217", nullptr));
        numOfSeedLineEdit->setInputMask(QString());
        label_5->setText(QCoreApplication::translate("SteamLineTracer", "<html><head/><body><p><span style=\" color:#f0f0f0;\">11111</span></p></body></html>", nullptr));
        label->setText(QCoreApplication::translate("SteamLineTracer", "\347\247\215\345\255\220\347\202\271\345\271\263\351\235\242", nullptr));
        control_comboBox->setItemText(0, QCoreApplication::translate("SteamLineTracer", "X", nullptr));
        control_comboBox->setItemText(1, QCoreApplication::translate("SteamLineTracer", "Y", nullptr));
        control_comboBox->setItemText(2, QCoreApplication::translate("SteamLineTracer", "Z", nullptr));

        label_10->setText(QCoreApplication::translate("SteamLineTracer", "<html><head/><body><p><span style=\" color:#f0f0f0;\">11111</span></p></body></html>", nullptr));
        label_6->setText(QCoreApplication::translate("SteamLineTracer", "\346\265\201\347\272\277\350\277\255\344\273\243\346\255\245\351\225\277", nullptr));
        generate_streamline_btn->setText(QString());
        label_4->setText(QCoreApplication::translate("SteamLineTracer", "\346\265\201\347\272\277\346\234\200\345\244\247\351\225\277\345\272\246", nullptr));
        label_7->setText(QCoreApplication::translate("SteamLineTracer", "<html><head/><body><p><span style=\" color:#f0f0f0;\">11111</span></p></body></html>", nullptr));
        label_8->setText(QCoreApplication::translate("SteamLineTracer", "\346\265\201\347\272\277\347\273\210\346\255\242\351\200\237\345\272\246", nullptr));
        label_9->setText(QCoreApplication::translate("SteamLineTracer", "<html><head/><body><p><span style=\" color:#f0f0f0;\">11111</span></p></body></html>", nullptr));
    } // retranslateUi

};

namespace Ui {
    class SteamLineTracer: public Ui_SteamLineTracer {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_IGSTREAMTRACER_H
