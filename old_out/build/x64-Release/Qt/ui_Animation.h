/********************************************************************************
** Form generated from reading UI file 'Animation.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ANIMATION_H
#define UI_ANIMATION_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QSlider>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "IQComponents/igqtanimationtreewidget_interpolate.h"
#include "IQComponents/igqtanimationtreewidget_snap.h"

QT_BEGIN_NAMESPACE

class Ui_Animation
{
public:
    QVBoxLayout *verticalLayout_3;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout;
    QHBoxLayout *horizontalLayout_28;
    QRadioButton *rbtnSnapTimeMode;
    QRadioButton *rbtnInterpolateTimeMode;
    QHBoxLayout *horizontalLayout_29;
    QLabel *label_18;
    QSpinBox *spinBoxAnimationStride;
    QLabel *label_19;
    QLineEdit *lineEditKeyframeNum;
    QHBoxLayout *horizontalLayout_30;
    QLabel *label_20;
    QLineEdit *lineEditStartTime;
    QHBoxLayout *horizontalLayout_31;
    QLabel *label_21;
    QLineEdit *lineEditEndTime;
    QHBoxLayout *horizontalLayout_32;
    QPushButton *btnApplyAnimationOperation;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout_20;
    QLabel *label_2;
    QPushButton *btnFirstFrame;
    QPushButton *btnPreviousFrame;
    QPushButton *btnReverseOrPause;
    QPushButton *btnPlayOrPause;
    QPushButton *btnNextFrame;
    QPushButton *btnLastFrame;
    QPushButton *btnLoop;
    QLabel *label;
    QSlider *SliderAnimationTrack;
    QHBoxLayout *horizontalLayout_2;
    igQtAnimationTreeWidget_snap *treeWidget_snap;
    igQtAnimationTreeWidget_interpolate *treeWidget_interpolate;

    void setupUi(QWidget *Animation)
    {
        if (Animation->objectName().isEmpty())
            Animation->setObjectName(QString::fromUtf8("Animation"));
        Animation->resize(981, 474);
        verticalLayout_3 = new QVBoxLayout(Animation);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout_28 = new QHBoxLayout();
        horizontalLayout_28->setObjectName(QString::fromUtf8("horizontalLayout_28"));
        rbtnSnapTimeMode = new QRadioButton(Animation);
        rbtnSnapTimeMode->setObjectName(QString::fromUtf8("rbtnSnapTimeMode"));
        rbtnSnapTimeMode->setChecked(true);

        horizontalLayout_28->addWidget(rbtnSnapTimeMode);

        rbtnInterpolateTimeMode = new QRadioButton(Animation);
        rbtnInterpolateTimeMode->setObjectName(QString::fromUtf8("rbtnInterpolateTimeMode"));

        horizontalLayout_28->addWidget(rbtnInterpolateTimeMode);


        horizontalLayout->addLayout(horizontalLayout_28);

        horizontalLayout_29 = new QHBoxLayout();
        horizontalLayout_29->setObjectName(QString::fromUtf8("horizontalLayout_29"));
        label_18 = new QLabel(Animation);
        label_18->setObjectName(QString::fromUtf8("label_18"));
        label_18->setAlignment(Qt::AlignCenter);

        horizontalLayout_29->addWidget(label_18);

        spinBoxAnimationStride = new QSpinBox(Animation);
        spinBoxAnimationStride->setObjectName(QString::fromUtf8("spinBoxAnimationStride"));
        spinBoxAnimationStride->setMinimum(1);
        spinBoxAnimationStride->setMaximum(10);

        horizontalLayout_29->addWidget(spinBoxAnimationStride);

        label_19 = new QLabel(Animation);
        label_19->setObjectName(QString::fromUtf8("label_19"));
        label_19->setAlignment(Qt::AlignCenter);

        horizontalLayout_29->addWidget(label_19);

        lineEditKeyframeNum = new QLineEdit(Animation);
        lineEditKeyframeNum->setObjectName(QString::fromUtf8("lineEditKeyframeNum"));

        horizontalLayout_29->addWidget(lineEditKeyframeNum);

        horizontalLayout_29->setStretch(0, 1);
        horizontalLayout_29->setStretch(1, 1);
        horizontalLayout_29->setStretch(2, 1);
        horizontalLayout_29->setStretch(3, 1);

        horizontalLayout->addLayout(horizontalLayout_29);

        horizontalLayout_30 = new QHBoxLayout();
        horizontalLayout_30->setObjectName(QString::fromUtf8("horizontalLayout_30"));
        label_20 = new QLabel(Animation);
        label_20->setObjectName(QString::fromUtf8("label_20"));
        label_20->setAlignment(Qt::AlignCenter);

        horizontalLayout_30->addWidget(label_20);

        lineEditStartTime = new QLineEdit(Animation);
        lineEditStartTime->setObjectName(QString::fromUtf8("lineEditStartTime"));

        horizontalLayout_30->addWidget(lineEditStartTime);

        horizontalLayout_30->setStretch(1, 2);

        horizontalLayout->addLayout(horizontalLayout_30);

        horizontalLayout_31 = new QHBoxLayout();
        horizontalLayout_31->setObjectName(QString::fromUtf8("horizontalLayout_31"));
        label_21 = new QLabel(Animation);
        label_21->setObjectName(QString::fromUtf8("label_21"));
        label_21->setAlignment(Qt::AlignCenter);

        horizontalLayout_31->addWidget(label_21);

        lineEditEndTime = new QLineEdit(Animation);
        lineEditEndTime->setObjectName(QString::fromUtf8("lineEditEndTime"));

        horizontalLayout_31->addWidget(lineEditEndTime);

        horizontalLayout_31->setStretch(0, 1);
        horizontalLayout_31->setStretch(1, 2);

        horizontalLayout->addLayout(horizontalLayout_31);

        horizontalLayout_32 = new QHBoxLayout();
        horizontalLayout_32->setObjectName(QString::fromUtf8("horizontalLayout_32"));
        btnApplyAnimationOperation = new QPushButton(Animation);
        btnApplyAnimationOperation->setObjectName(QString::fromUtf8("btnApplyAnimationOperation"));

        horizontalLayout_32->addWidget(btnApplyAnimationOperation);

        horizontalLayout_32->setStretch(0, 1);

        horizontalLayout->addLayout(horizontalLayout_32);

        horizontalLayout->setStretch(0, 1);
        horizontalLayout->setStretch(1, 1);
        horizontalLayout->setStretch(2, 1);
        horizontalLayout->setStretch(3, 1);

        verticalLayout_2->addLayout(horizontalLayout);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        horizontalLayout_20 = new QHBoxLayout();
        horizontalLayout_20->setObjectName(QString::fromUtf8("horizontalLayout_20"));
        label_2 = new QLabel(Animation);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        horizontalLayout_20->addWidget(label_2);

        btnFirstFrame = new QPushButton(Animation);
        btnFirstFrame->setObjectName(QString::fromUtf8("btnFirstFrame"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/Ticon/Icons/VcrFirst.svg"), QSize(), QIcon::Normal, QIcon::Off);
        btnFirstFrame->setIcon(icon);
        btnFirstFrame->setFlat(false);

        horizontalLayout_20->addWidget(btnFirstFrame);

        btnPreviousFrame = new QPushButton(Animation);
        btnPreviousFrame->setObjectName(QString::fromUtf8("btnPreviousFrame"));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/Ticon/Icons/VcrBack.svg"), QSize(), QIcon::Normal, QIcon::Off);
        btnPreviousFrame->setIcon(icon1);

        horizontalLayout_20->addWidget(btnPreviousFrame);

        btnReverseOrPause = new QPushButton(Animation);
        btnReverseOrPause->setObjectName(QString::fromUtf8("btnReverseOrPause"));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/Ticon/Icons/VcrReverse.svg"), QSize(), QIcon::Normal, QIcon::Off);
        btnReverseOrPause->setIcon(icon2);
        btnReverseOrPause->setCheckable(true);

        horizontalLayout_20->addWidget(btnReverseOrPause);

        btnPlayOrPause = new QPushButton(Animation);
        btnPlayOrPause->setObjectName(QString::fromUtf8("btnPlayOrPause"));
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/Ticon/Icons/VcrPlay.svg"), QSize(), QIcon::Normal, QIcon::Off);
        btnPlayOrPause->setIcon(icon3);
        btnPlayOrPause->setCheckable(true);
        btnPlayOrPause->setChecked(false);

        horizontalLayout_20->addWidget(btnPlayOrPause);

        btnNextFrame = new QPushButton(Animation);
        btnNextFrame->setObjectName(QString::fromUtf8("btnNextFrame"));
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/Ticon/Icons/VcrForward.svg"), QSize(), QIcon::Normal, QIcon::Off);
        btnNextFrame->setIcon(icon4);

        horizontalLayout_20->addWidget(btnNextFrame);

        btnLastFrame = new QPushButton(Animation);
        btnLastFrame->setObjectName(QString::fromUtf8("btnLastFrame"));
        QIcon icon5;
        icon5.addFile(QString::fromUtf8(":/Ticon/Icons/VcrLast.svg"), QSize(), QIcon::Normal, QIcon::Off);
        btnLastFrame->setIcon(icon5);

        horizontalLayout_20->addWidget(btnLastFrame);

        btnLoop = new QPushButton(Animation);
        btnLoop->setObjectName(QString::fromUtf8("btnLoop"));
        QIcon icon6;
        icon6.addFile(QString::fromUtf8(":/Ticon/Icons/VcrDisabledLoop.svg"), QSize(), QIcon::Normal, QIcon::Off);
        btnLoop->setIcon(icon6);
        btnLoop->setCheckable(true);
        btnLoop->setChecked(false);

        horizontalLayout_20->addWidget(btnLoop);

        label = new QLabel(Animation);
        label->setObjectName(QString::fromUtf8("label"));

        horizontalLayout_20->addWidget(label);

        horizontalLayout_20->setStretch(0, 1);
        horizontalLayout_20->setStretch(8, 1);

        verticalLayout->addLayout(horizontalLayout_20);

        SliderAnimationTrack = new QSlider(Animation);
        SliderAnimationTrack->setObjectName(QString::fromUtf8("SliderAnimationTrack"));
        SliderAnimationTrack->setOrientation(Qt::Horizontal);

        verticalLayout->addWidget(SliderAnimationTrack);


        verticalLayout_2->addLayout(verticalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        treeWidget_snap = new igQtAnimationTreeWidget_snap(Animation);
        QFont font;
        font.setFamily(QString::fromUtf8("\345\276\256\350\275\257\351\233\205\351\273\221"));
        QTreeWidgetItem *__qtreewidgetitem = new QTreeWidgetItem();
        __qtreewidgetitem->setFont(1, font);
        __qtreewidgetitem->setText(0, QString::fromUtf8("\346\226\207\344\273\266\345\216\237\345\247\213\346\227\266\351\227\264"));
        __qtreewidgetitem->setFont(0, font);
        treeWidget_snap->setHeaderItem(__qtreewidgetitem);
        treeWidget_snap->setObjectName(QString::fromUtf8("treeWidget_snap"));

        horizontalLayout_2->addWidget(treeWidget_snap);

        treeWidget_interpolate = new igQtAnimationTreeWidget_interpolate(Animation);
        QTreeWidgetItem *__qtreewidgetitem1 = new QTreeWidgetItem();
        __qtreewidgetitem1->setFont(1, font);
        __qtreewidgetitem1->setText(0, QString::fromUtf8("\346\217\222\345\200\274\346\227\266\351\227\264\345\272\217\345\210\227"));
        __qtreewidgetitem1->setFont(0, font);
        treeWidget_interpolate->setHeaderItem(__qtreewidgetitem1);
        treeWidget_interpolate->setObjectName(QString::fromUtf8("treeWidget_interpolate"));

        horizontalLayout_2->addWidget(treeWidget_interpolate);


        verticalLayout_2->addLayout(horizontalLayout_2);


        verticalLayout_3->addLayout(verticalLayout_2);


        retranslateUi(Animation);

        QMetaObject::connectSlotsByName(Animation);
    } // setupUi

    void retranslateUi(QWidget *Animation)
    {
        Animation->setWindowTitle(QCoreApplication::translate("Animation", "Form", nullptr));
        rbtnSnapTimeMode->setText(QCoreApplication::translate("Animation", "  \345\216\237\345\247\213\346\227\266\351\227\264", nullptr));
        rbtnInterpolateTimeMode->setText(QCoreApplication::translate("Animation", " \346\217\222\345\200\274\346\227\266\351\227\264", nullptr));
        label_18->setText(QCoreApplication::translate("Animation", "\345\212\250\347\224\273\346\255\245\351\225\277", nullptr));
        label_19->setText(QCoreApplication::translate("Animation", "\345\205\263\351\224\256\345\270\247\346\225\260\351\207\217", nullptr));
        label_20->setText(QCoreApplication::translate("Animation", "\345\274\200\345\247\213\346\227\266\351\227\264", nullptr));
        label_21->setText(QCoreApplication::translate("Animation", "\347\273\223\346\235\237\346\227\266\351\227\264", nullptr));
        btnApplyAnimationOperation->setText(QCoreApplication::translate("Animation", "\345\272\224\347\224\250\346\223\215\344\275\234", nullptr));
        label_2->setText(QString());
#if QT_CONFIG(tooltip)
        btnFirstFrame->setToolTip(QCoreApplication::translate("Animation", "<html><head/><body><p>\346\234\200\345\210\235\345\270\247</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(whatsthis)
        btnFirstFrame->setWhatsThis(QCoreApplication::translate("Animation", "<html><head/><body><p>\346\234\200\345\210\235\345\270\247</p></body></html>", nullptr));
#endif // QT_CONFIG(whatsthis)
        btnFirstFrame->setText(QString());
#if QT_CONFIG(tooltip)
        btnPreviousFrame->setToolTip(QCoreApplication::translate("Animation", "<html><head/><body><p>\344\270\212\344\270\200\345\270\247</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(whatsthis)
        btnPreviousFrame->setWhatsThis(QCoreApplication::translate("Animation", "<html><head/><body><p>\344\270\212\344\270\200\345\270\247</p></body></html>", nullptr));
#endif // QT_CONFIG(whatsthis)
        btnPreviousFrame->setText(QString());
#if QT_CONFIG(tooltip)
        btnReverseOrPause->setToolTip(QCoreApplication::translate("Animation", "<html><head/><body><p>\345\200\222\345\272\217\346\222\255\346\224\276</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(whatsthis)
        btnReverseOrPause->setWhatsThis(QCoreApplication::translate("Animation", "<html><head/><body><p>\345\200\222\345\272\217\346\222\255\346\224\276</p></body></html>", nullptr));
#endif // QT_CONFIG(whatsthis)
        btnReverseOrPause->setText(QString());
#if QT_CONFIG(tooltip)
        btnPlayOrPause->setToolTip(QCoreApplication::translate("Animation", "<html><head/><body><p>\351\241\272\345\272\217\346\222\255\346\224\276</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(whatsthis)
        btnPlayOrPause->setWhatsThis(QCoreApplication::translate("Animation", "<html><head/><body><p>\351\241\272\345\272\217\346\222\255\346\224\276</p></body></html>", nullptr));
#endif // QT_CONFIG(whatsthis)
        btnPlayOrPause->setText(QString());
#if QT_CONFIG(tooltip)
        btnNextFrame->setToolTip(QCoreApplication::translate("Animation", "<html><head/><body><p>\344\270\213\344\270\200\345\270\247</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(whatsthis)
        btnNextFrame->setWhatsThis(QCoreApplication::translate("Animation", "<html><head/><body><p>\344\270\213\344\270\200\345\270\247</p></body></html>", nullptr));
#endif // QT_CONFIG(whatsthis)
        btnNextFrame->setText(QString());
#if QT_CONFIG(tooltip)
        btnLastFrame->setToolTip(QCoreApplication::translate("Animation", "<html><head/><body><p>\346\234\200\345\220\216\345\270\247</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(whatsthis)
        btnLastFrame->setWhatsThis(QCoreApplication::translate("Animation", "<html><head/><body><p>\346\234\200\345\220\216\345\270\247</p></body></html>", nullptr));
#endif // QT_CONFIG(whatsthis)
        btnLastFrame->setText(QString());
#if QT_CONFIG(tooltip)
        btnLoop->setToolTip(QCoreApplication::translate("Animation", "<html><head/><body><p>\345\274\200\345\247\213\345\276\252\347\216\257</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
        btnLoop->setText(QString());
        label->setText(QString());
        QTreeWidgetItem *___qtreewidgetitem = treeWidget_snap->headerItem();
        ___qtreewidgetitem->setText(1, QCoreApplication::translate("Animation", "\345\200\274", nullptr));
        QTreeWidgetItem *___qtreewidgetitem1 = treeWidget_interpolate->headerItem();
        ___qtreewidgetitem1->setText(1, QCoreApplication::translate("Animation", "\345\200\274", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Animation: public Ui_Animation {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ANIMATION_H
