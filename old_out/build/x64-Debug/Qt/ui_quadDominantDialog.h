/********************************************************************************
** Form generated from reading UI file 'quadDominantDialog.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_QUADDOMINANTDIALOG_H
#define UI_QUADDOMINANTDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDockWidget>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_quadDominantDialog
{
public:
    QWidget *dockWidgetContents;
    QGridLayout *gridLayout;
    QFrame *frame;
    QGridLayout *gridLayout_2;
    QPushButton *applyPushButton;
    QPushButton *closePushButton;
    QScrollArea *scrollArea;
    QWidget *scrollAreaWidgetContents;
    QVBoxLayout *verticalLayout;
    QFrame *parameterFrame;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout_11;
    QLabel *label_11;
    QLineEdit *ed_qd_mode;
    QHBoxLayout *horizontalLayout_12;
    QLabel *label_12;
    QLineEdit *ed_qd_tri_layer;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QLineEdit *ed_qd_size;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_2;
    QLineEdit *ed_qd_crease_ang;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_3;
    QLineEdit *ed_qd_size_mode;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_4;
    QLineEdit *ed_qd_inner_size_cons;
    QHBoxLayout *horizontalLayout_5;
    QLabel *label_5;
    QLineEdit *ed_qd_avlSizeK;
    QHBoxLayout *horizontalLayout_6;
    QLabel *label_6;
    QLineEdit *ed_qd_smooth_iter;
    QHBoxLayout *horizontalLayout_7;
    QLabel *label_7;
    QLineEdit *ed_qd_smooth_step;
    QHBoxLayout *horizontalLayout_8;
    QLabel *label_8;
    QLineEdit *ed_qd_max_ang;
    QHBoxLayout *horizontalLayout_9;
    QLabel *label_9;
    QLineEdit *ed_qd_min_ang;
    QHBoxLayout *horizontalLayout_10;
    QLabel *label_10;
    QLineEdit *ed_qd_para_collision;
    QCheckBox *cb_qd_do_ang;
    QCheckBox *cb_qd_keep_feature;
    QSpacerItem *verticalSpacer;
    QLabel *filterInfoLabel;
    QTextBrowser *textBrowser;

    void setupUi(QDockWidget *quadDominantDialog)
    {
        if (quadDominantDialog->objectName().isEmpty())
            quadDominantDialog->setObjectName(QString::fromUtf8("quadDominantDialog"));
        quadDominantDialog->resize(288, 422);
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(quadDominantDialog->sizePolicy().hasHeightForWidth());
        quadDominantDialog->setSizePolicy(sizePolicy);
        quadDominantDialog->setFocusPolicy(Qt::StrongFocus);
        quadDominantDialog->setFloating(true);
        quadDominantDialog->setAllowedAreas(Qt::NoDockWidgetArea);
        dockWidgetContents = new QWidget();
        dockWidgetContents->setObjectName(QString::fromUtf8("dockWidgetContents"));
        gridLayout = new QGridLayout(dockWidgetContents);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        frame = new QFrame(dockWidgetContents);
        frame->setObjectName(QString::fromUtf8("frame"));
        frame->setFrameShape(QFrame::NoFrame);
        frame->setFrameShadow(QFrame::Plain);
        gridLayout_2 = new QGridLayout(frame);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        gridLayout_2->setHorizontalSpacing(6);
        gridLayout_2->setContentsMargins(0, 0, 0, 0);
        applyPushButton = new QPushButton(frame);
        applyPushButton->setObjectName(QString::fromUtf8("applyPushButton"));
        applyPushButton->setFocusPolicy(Qt::WheelFocus);
        applyPushButton->setAutoDefault(false);

        gridLayout_2->addWidget(applyPushButton, 0, 1, 1, 1);

        closePushButton = new QPushButton(frame);
        closePushButton->setObjectName(QString::fromUtf8("closePushButton"));

        gridLayout_2->addWidget(closePushButton, 0, 0, 1, 1);


        gridLayout->addWidget(frame, 4, 1, 1, 2);

        scrollArea = new QScrollArea(dockWidgetContents);
        scrollArea->setObjectName(QString::fromUtf8("scrollArea"));
        scrollArea->setFrameShape(QFrame::NoFrame);
        scrollArea->setFrameShadow(QFrame::Plain);
        scrollArea->setSizeAdjustPolicy(QAbstractScrollArea::AdjustToContentsOnFirstShow);
        scrollArea->setWidgetResizable(true);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName(QString::fromUtf8("scrollAreaWidgetContents"));
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 253, 438));
        verticalLayout = new QVBoxLayout(scrollAreaWidgetContents);
        verticalLayout->setSpacing(0);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        parameterFrame = new QFrame(scrollAreaWidgetContents);
        parameterFrame->setObjectName(QString::fromUtf8("parameterFrame"));
        QSizePolicy sizePolicy1(QSizePolicy::Preferred, QSizePolicy::MinimumExpanding);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(parameterFrame->sizePolicy().hasHeightForWidth());
        parameterFrame->setSizePolicy(sizePolicy1);
        parameterFrame->setFrameShape(QFrame::NoFrame);
        parameterFrame->setFrameShadow(QFrame::Raised);
        verticalLayout_2 = new QVBoxLayout(parameterFrame);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        horizontalLayout_11 = new QHBoxLayout();
        horizontalLayout_11->setObjectName(QString::fromUtf8("horizontalLayout_11"));
        label_11 = new QLabel(parameterFrame);
        label_11->setObjectName(QString::fromUtf8("label_11"));

        horizontalLayout_11->addWidget(label_11);

        ed_qd_mode = new QLineEdit(parameterFrame);
        ed_qd_mode->setObjectName(QString::fromUtf8("ed_qd_mode"));

        horizontalLayout_11->addWidget(ed_qd_mode);


        verticalLayout_2->addLayout(horizontalLayout_11);

        horizontalLayout_12 = new QHBoxLayout();
        horizontalLayout_12->setObjectName(QString::fromUtf8("horizontalLayout_12"));
        label_12 = new QLabel(parameterFrame);
        label_12->setObjectName(QString::fromUtf8("label_12"));

        horizontalLayout_12->addWidget(label_12);

        ed_qd_tri_layer = new QLineEdit(parameterFrame);
        ed_qd_tri_layer->setObjectName(QString::fromUtf8("ed_qd_tri_layer"));

        horizontalLayout_12->addWidget(ed_qd_tri_layer);


        verticalLayout_2->addLayout(horizontalLayout_12);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        label = new QLabel(parameterFrame);
        label->setObjectName(QString::fromUtf8("label"));

        horizontalLayout->addWidget(label);

        ed_qd_size = new QLineEdit(parameterFrame);
        ed_qd_size->setObjectName(QString::fromUtf8("ed_qd_size"));

        horizontalLayout->addWidget(ed_qd_size);


        verticalLayout_2->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        label_2 = new QLabel(parameterFrame);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        horizontalLayout_2->addWidget(label_2);

        ed_qd_crease_ang = new QLineEdit(parameterFrame);
        ed_qd_crease_ang->setObjectName(QString::fromUtf8("ed_qd_crease_ang"));

        horizontalLayout_2->addWidget(ed_qd_crease_ang);


        verticalLayout_2->addLayout(horizontalLayout_2);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        label_3 = new QLabel(parameterFrame);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        horizontalLayout_3->addWidget(label_3);

        ed_qd_size_mode = new QLineEdit(parameterFrame);
        ed_qd_size_mode->setObjectName(QString::fromUtf8("ed_qd_size_mode"));

        horizontalLayout_3->addWidget(ed_qd_size_mode);


        verticalLayout_2->addLayout(horizontalLayout_3);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        label_4 = new QLabel(parameterFrame);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        horizontalLayout_4->addWidget(label_4);

        ed_qd_inner_size_cons = new QLineEdit(parameterFrame);
        ed_qd_inner_size_cons->setObjectName(QString::fromUtf8("ed_qd_inner_size_cons"));

        horizontalLayout_4->addWidget(ed_qd_inner_size_cons);


        verticalLayout_2->addLayout(horizontalLayout_4);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        label_5 = new QLabel(parameterFrame);
        label_5->setObjectName(QString::fromUtf8("label_5"));

        horizontalLayout_5->addWidget(label_5);

        ed_qd_avlSizeK = new QLineEdit(parameterFrame);
        ed_qd_avlSizeK->setObjectName(QString::fromUtf8("ed_qd_avlSizeK"));

        horizontalLayout_5->addWidget(ed_qd_avlSizeK);


        verticalLayout_2->addLayout(horizontalLayout_5);

        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        label_6 = new QLabel(parameterFrame);
        label_6->setObjectName(QString::fromUtf8("label_6"));

        horizontalLayout_6->addWidget(label_6);

        ed_qd_smooth_iter = new QLineEdit(parameterFrame);
        ed_qd_smooth_iter->setObjectName(QString::fromUtf8("ed_qd_smooth_iter"));

        horizontalLayout_6->addWidget(ed_qd_smooth_iter);


        verticalLayout_2->addLayout(horizontalLayout_6);

        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setObjectName(QString::fromUtf8("horizontalLayout_7"));
        label_7 = new QLabel(parameterFrame);
        label_7->setObjectName(QString::fromUtf8("label_7"));

        horizontalLayout_7->addWidget(label_7);

        ed_qd_smooth_step = new QLineEdit(parameterFrame);
        ed_qd_smooth_step->setObjectName(QString::fromUtf8("ed_qd_smooth_step"));

        horizontalLayout_7->addWidget(ed_qd_smooth_step);


        verticalLayout_2->addLayout(horizontalLayout_7);

        horizontalLayout_8 = new QHBoxLayout();
        horizontalLayout_8->setObjectName(QString::fromUtf8("horizontalLayout_8"));
        label_8 = new QLabel(parameterFrame);
        label_8->setObjectName(QString::fromUtf8("label_8"));

        horizontalLayout_8->addWidget(label_8);

        ed_qd_max_ang = new QLineEdit(parameterFrame);
        ed_qd_max_ang->setObjectName(QString::fromUtf8("ed_qd_max_ang"));

        horizontalLayout_8->addWidget(ed_qd_max_ang);


        verticalLayout_2->addLayout(horizontalLayout_8);

        horizontalLayout_9 = new QHBoxLayout();
        horizontalLayout_9->setObjectName(QString::fromUtf8("horizontalLayout_9"));
        label_9 = new QLabel(parameterFrame);
        label_9->setObjectName(QString::fromUtf8("label_9"));

        horizontalLayout_9->addWidget(label_9);

        ed_qd_min_ang = new QLineEdit(parameterFrame);
        ed_qd_min_ang->setObjectName(QString::fromUtf8("ed_qd_min_ang"));

        horizontalLayout_9->addWidget(ed_qd_min_ang);


        verticalLayout_2->addLayout(horizontalLayout_9);

        horizontalLayout_10 = new QHBoxLayout();
        horizontalLayout_10->setObjectName(QString::fromUtf8("horizontalLayout_10"));
        label_10 = new QLabel(parameterFrame);
        label_10->setObjectName(QString::fromUtf8("label_10"));

        horizontalLayout_10->addWidget(label_10);

        ed_qd_para_collision = new QLineEdit(parameterFrame);
        ed_qd_para_collision->setObjectName(QString::fromUtf8("ed_qd_para_collision"));

        horizontalLayout_10->addWidget(ed_qd_para_collision);


        verticalLayout_2->addLayout(horizontalLayout_10);

        cb_qd_do_ang = new QCheckBox(parameterFrame);
        cb_qd_do_ang->setObjectName(QString::fromUtf8("cb_qd_do_ang"));

        verticalLayout_2->addWidget(cb_qd_do_ang);

        cb_qd_keep_feature = new QCheckBox(parameterFrame);
        cb_qd_keep_feature->setObjectName(QString::fromUtf8("cb_qd_keep_feature"));
        cb_qd_keep_feature->setChecked(true);

        verticalLayout_2->addWidget(cb_qd_keep_feature);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_2->addItem(verticalSpacer);


        verticalLayout->addWidget(parameterFrame);

        scrollArea->setWidget(scrollAreaWidgetContents);

        gridLayout->addWidget(scrollArea, 2, 1, 1, 2);

        filterInfoLabel = new QLabel(dockWidgetContents);
        filterInfoLabel->setObjectName(QString::fromUtf8("filterInfoLabel"));
        QFont font;
        font.setItalic(true);
        filterInfoLabel->setFont(font);
        filterInfoLabel->setTextFormat(Qt::RichText);
        filterInfoLabel->setWordWrap(true);
        filterInfoLabel->setOpenExternalLinks(true);
        filterInfoLabel->setTextInteractionFlags(Qt::LinksAccessibleByMouse|Qt::TextSelectableByMouse);

        gridLayout->addWidget(filterInfoLabel, 0, 1, 1, 2);

        textBrowser = new QTextBrowser(dockWidgetContents);
        textBrowser->setObjectName(QString::fromUtf8("textBrowser"));

        gridLayout->addWidget(textBrowser, 1, 1, 1, 1);

        quadDominantDialog->setWidget(dockWidgetContents);

        retranslateUi(quadDominantDialog);

        applyPushButton->setDefault(true);


        QMetaObject::connectSlotsByName(quadDominantDialog);
    } // setupUi

    void retranslateUi(QDockWidget *quadDominantDialog)
    {
        quadDominantDialog->setWindowTitle(QCoreApplication::translate("quadDominantDialog", "Filter Title", nullptr));
        applyPushButton->setText(QCoreApplication::translate("quadDominantDialog", "Apply", nullptr));
        closePushButton->setText(QCoreApplication::translate("quadDominantDialog", "Close", nullptr));
        label_11->setText(QCoreApplication::translate("quadDominantDialog", "\347\224\237\346\210\220\346\226\271\346\263\225\357\274\232", nullptr));
        ed_qd_mode->setText(QCoreApplication::translate("quadDominantDialog", "0", nullptr));
        label_12->setText(QCoreApplication::translate("quadDominantDialog", "\344\270\211\350\247\222\345\275\242\350\277\207\346\270\241\350\265\267\345\247\213\345\261\202\357\274\210\345\211\215\346\262\277\346\216\250\350\277\233\357\274\211\357\274\232", nullptr));
        ed_qd_tri_layer->setText(QCoreApplication::translate("quadDominantDialog", "3", nullptr));
        label->setText(QCoreApplication::translate("quadDominantDialog", "\345\260\272\345\257\270\357\274\232", nullptr));
        ed_qd_size->setText(QCoreApplication::translate("quadDominantDialog", "1.2", nullptr));
        label_2->setText(QCoreApplication::translate("quadDominantDialog", "\347\211\271\345\276\201\344\272\214\351\235\242\350\247\222\357\274\232", nullptr));
        ed_qd_crease_ang->setText(QCoreApplication::translate("quadDominantDialog", "35.0", nullptr));
#if QT_CONFIG(whatsthis)
        label_3->setWhatsThis(QCoreApplication::translate("quadDominantDialog", "0-\345\220\204\345\220\221\345\220\214\346\200\247\357\274\2141-\345\220\204\345\220\221\345\274\202\346\200\247\357\274\2142-\345\233\272\345\256\232\345\260\272\345\257\270", nullptr));
#endif // QT_CONFIG(whatsthis)
        label_3->setText(QCoreApplication::translate("quadDominantDialog", "\345\260\272\345\257\270\346\250\241\345\274\217:", nullptr));
#if QT_CONFIG(whatsthis)
        ed_qd_size_mode->setWhatsThis(QCoreApplication::translate("quadDominantDialog", "0-\345\220\204\345\220\221\345\220\214\346\200\247\357\274\2141-\345\220\204\345\220\221\345\274\202\346\200\247\357\274\2142-\345\233\272\345\256\232\345\260\272\345\257\270", nullptr));
#endif // QT_CONFIG(whatsthis)
        ed_qd_size_mode->setText(QCoreApplication::translate("quadDominantDialog", "2", nullptr));
        label_4->setText(QCoreApplication::translate("quadDominantDialog", "\345\206\205\351\203\250\345\260\272\345\257\270\347\272\246\346\235\237\357\274\232", nullptr));
        ed_qd_inner_size_cons->setText(QCoreApplication::translate("quadDominantDialog", "-1", nullptr));
        label_5->setText(QCoreApplication::translate("quadDominantDialog", "\350\203\214\346\231\257\347\275\221\346\240\274\345\271\263\345\235\207\345\260\272\345\257\270\347\263\273\346\225\260\357\274\232", nullptr));
        ed_qd_avlSizeK->setText(QCoreApplication::translate("quadDominantDialog", "1.0", nullptr));
        label_6->setText(QCoreApplication::translate("quadDominantDialog", "\345\205\211\351\241\272\350\277\255\344\273\243\346\254\241\346\225\260\357\274\232", nullptr));
        ed_qd_smooth_iter->setText(QCoreApplication::translate("quadDominantDialog", "10", nullptr));
        label_7->setText(QCoreApplication::translate("quadDominantDialog", "\345\205\211\351\241\272\346\255\245\351\225\277\357\274\232", nullptr));
        ed_qd_smooth_step->setText(QCoreApplication::translate("quadDominantDialog", "0.1", nullptr));
        label_8->setText(QCoreApplication::translate("quadDominantDialog", "\346\234\200\345\244\247\350\247\222\357\274\232", nullptr));
        ed_qd_max_ang->setText(QCoreApplication::translate("quadDominantDialog", "170.0", nullptr));
        label_9->setText(QCoreApplication::translate("quadDominantDialog", "\346\234\200\345\260\217\350\247\222\357\274\232", nullptr));
        ed_qd_min_ang->setText(QCoreApplication::translate("quadDominantDialog", "30.0", nullptr));
        label_10->setText(QCoreApplication::translate("quadDominantDialog", "\347\242\260\346\222\236\346\243\200\346\265\213\347\263\273\346\225\260\357\274\232", nullptr));
        ed_qd_para_collision->setText(QCoreApplication::translate("quadDominantDialog", "0.7", nullptr));
        cb_qd_do_ang->setText(QCoreApplication::translate("quadDominantDialog", "\350\277\233\350\241\214\344\272\214\351\235\242\350\247\222\346\243\200\346\265\213", nullptr));
        cb_qd_keep_feature->setText(QCoreApplication::translate("quadDominantDialog", "\344\277\235\346\214\201\350\276\223\345\205\245\347\211\271\345\276\201\347\272\277", nullptr));
        filterInfoLabel->setText(QCoreApplication::translate("quadDominantDialog", "quad-dominant meshing", nullptr));
        textBrowser->setHtml(QCoreApplication::translate("quadDominantDialog", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"</style></head><body style=\" font-family:'SimSun'; font-size:9pt; font-weight:400; font-style:normal;\">\n"
"<p style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><span style=\" font-weight:600;\">\347\224\237\346\210\220\346\226\271\346\263\225\357\274\232</span>0-\344\272\214\345\210\206\345\233\276\346\263\225\357\274\214\351\200\202\347\224\250\344\272\216\345\220\204\345\220\221\345\220\214\346\200\247\347\275\221\346\240\274\347\224\237\346\210\220\357\274\214\346\225\210\347\216\207\350\276\203\351\253\230\357\274\2331-\345\211\215\346\262\277\346\216\250\350\277\233\357\274\214\351\200\202\347\224\250\344\272\216\345\220\204\345\220\221\345\274\202\346\200\247\347\275\221\346\240\274\347\224\237\346\210\220\357\274\214"
                        "\346\225\210\347\216\207\350\276\203\344\275\216\343\200\202</p>\n"
"<p style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><span style=\" font-weight:600;\">\345\260\272\345\257\270\357\274\232</span>\345\233\272\345\256\232\345\260\272\345\257\270\347\232\204\347\233\256\346\240\207\345\260\272\345\257\270\343\200\202</p>\n"
"<p style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><span style=\" font-weight:600;\">\345\260\272\345\257\270\346\250\241\345\274\217\357\274\232</span>0-\345\220\204\345\220\221\345\220\214\346\200\247\357\274\2331-\345\220\204\345\220\221\345\274\202\346\200\247\357\274\2332-\345\233\272\345\256\232\345\260\272\345\257\270\343\200\202</p>\n"
"<p style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><span style=\" font-weight:600;\">\345\206\205\351\203\250\345\260\272\345\257\270\347\272\246"
                        "\346\235\237\357\274\232</span>\345\217\226\345\200\274\350\214\203\345\233\2640-1\357\274\214\345\200\274\350\266\212\345\260\217\350\266\212\345\217\227\350\203\214\346\231\257\347\275\221\346\240\274\345\260\272\345\257\270\347\232\204\345\275\261\345\223\215\357\274\214-1\346\227\266\347\246\201\347\224\250\343\200\202</p></body></html>", nullptr));
    } // retranslateUi

};

namespace Ui {
    class quadDominantDialog: public Ui_quadDominantDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_QUADDOMINANTDIALOG_H
