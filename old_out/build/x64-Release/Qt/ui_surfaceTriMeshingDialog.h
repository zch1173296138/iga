/********************************************************************************
** Form generated from reading UI file 'surfaceTriMeshingDialog.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SURFACETRIMESHINGDIALOG_H
#define UI_SURFACETRIMESHINGDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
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

class Ui_surfaceTriMeshingDialog
{
public:
    QWidget *dockWidgetContents;
    QGridLayout *gridLayout;
    QScrollArea *scrollArea;
    QWidget *scrollAreaWidgetContents;
    QVBoxLayout *verticalLayout;
    QFrame *parameterFrame;
    QVBoxLayout *verticalLayout_2;
    QTextBrowser *textBrowser;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_3;
    QLineEdit *ed_meshAlgorithm;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QLineEdit *ed_meshSize;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_2;
    QLineEdit *ed_meshCurvature;
    QSpacerItem *verticalSpacer;
    QFrame *frame;
    QGridLayout *gridLayout_2;
    QPushButton *applyPushButton;
    QPushButton *closePushButton;

    void setupUi(QDockWidget *surfaceTriMeshingDialog)
    {
        if (surfaceTriMeshingDialog->objectName().isEmpty())
            surfaceTriMeshingDialog->setObjectName(QString::fromUtf8("surfaceTriMeshingDialog"));
        surfaceTriMeshingDialog->resize(280, 363);
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(surfaceTriMeshingDialog->sizePolicy().hasHeightForWidth());
        surfaceTriMeshingDialog->setSizePolicy(sizePolicy);
        surfaceTriMeshingDialog->setFocusPolicy(Qt::StrongFocus);
        surfaceTriMeshingDialog->setFloating(true);
        surfaceTriMeshingDialog->setAllowedAreas(Qt::NoDockWidgetArea);
        dockWidgetContents = new QWidget();
        dockWidgetContents->setObjectName(QString::fromUtf8("dockWidgetContents"));
        gridLayout = new QGridLayout(dockWidgetContents);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        scrollArea = new QScrollArea(dockWidgetContents);
        scrollArea->setObjectName(QString::fromUtf8("scrollArea"));
        scrollArea->setFrameShape(QFrame::NoFrame);
        scrollArea->setFrameShadow(QFrame::Plain);
        scrollArea->setSizeAdjustPolicy(QAbstractScrollArea::AdjustToContentsOnFirstShow);
        scrollArea->setWidgetResizable(true);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName(QString::fromUtf8("scrollAreaWidgetContents"));
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 245, 340));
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
        textBrowser = new QTextBrowser(parameterFrame);
        textBrowser->setObjectName(QString::fromUtf8("textBrowser"));

        verticalLayout_2->addWidget(textBrowser);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        label_3 = new QLabel(parameterFrame);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        horizontalLayout_3->addWidget(label_3);

        ed_meshAlgorithm = new QLineEdit(parameterFrame);
        ed_meshAlgorithm->setObjectName(QString::fromUtf8("ed_meshAlgorithm"));

        horizontalLayout_3->addWidget(ed_meshAlgorithm);


        verticalLayout_2->addLayout(horizontalLayout_3);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        label = new QLabel(parameterFrame);
        label->setObjectName(QString::fromUtf8("label"));

        horizontalLayout->addWidget(label);

        ed_meshSize = new QLineEdit(parameterFrame);
        ed_meshSize->setObjectName(QString::fromUtf8("ed_meshSize"));

        horizontalLayout->addWidget(ed_meshSize);


        verticalLayout_2->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        label_2 = new QLabel(parameterFrame);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        horizontalLayout_2->addWidget(label_2);

        ed_meshCurvature = new QLineEdit(parameterFrame);
        ed_meshCurvature->setObjectName(QString::fromUtf8("ed_meshCurvature"));

        horizontalLayout_2->addWidget(ed_meshCurvature);


        verticalLayout_2->addLayout(horizontalLayout_2);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_2->addItem(verticalSpacer);


        verticalLayout->addWidget(parameterFrame);

        scrollArea->setWidget(scrollAreaWidgetContents);

        gridLayout->addWidget(scrollArea, 0, 1, 1, 2);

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


        gridLayout->addWidget(frame, 2, 1, 1, 2);

        surfaceTriMeshingDialog->setWidget(dockWidgetContents);

        retranslateUi(surfaceTriMeshingDialog);

        applyPushButton->setDefault(true);


        QMetaObject::connectSlotsByName(surfaceTriMeshingDialog);
    } // setupUi

    void retranslateUi(QDockWidget *surfaceTriMeshingDialog)
    {
        surfaceTriMeshingDialog->setWindowTitle(QCoreApplication::translate("surfaceTriMeshingDialog", "Filter Title", nullptr));
        textBrowser->setHtml(QCoreApplication::translate("surfaceTriMeshingDialog", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"</style></head><body style=\" font-family:'SimSun'; font-size:9pt; font-weight:400; font-style:normal;\">\n"
"<p style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><span style=\" font-weight:600;\">Mesh algorithm </span>(1: MeshAdapt, 2: Automatic, 3: Initial mesh only,5: Delaunay,6: Frontal-Delaunay, 7: BAMG, 8: Frontal-Delaunay for Quads, 9: Packing of Parallelograms, 11: Quasi-structured Quad)</p>\n"
"<p style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><span style=\" font-weight:600;\">Default value:</span> 6</p></body></html>", nullptr));
        label_3->setText(QCoreApplication::translate("surfaceTriMeshingDialog", "Mesh algorithm:", nullptr));
        ed_meshAlgorithm->setText(QCoreApplication::translate("surfaceTriMeshingDialog", "6", nullptr));
        label->setText(QCoreApplication::translate("surfaceTriMeshingDialog", "\345\260\272\345\257\270\357\274\232", nullptr));
        ed_meshSize->setText(QCoreApplication::translate("surfaceTriMeshingDialog", "0.2", nullptr));
        label_2->setText(QCoreApplication::translate("surfaceTriMeshingDialog", "\346\233\262\347\216\207\351\200\202\345\272\224\347\250\213\345\272\246\357\274\232", nullptr));
        ed_meshCurvature->setText(QCoreApplication::translate("surfaceTriMeshingDialog", "0.0", nullptr));
        applyPushButton->setText(QCoreApplication::translate("surfaceTriMeshingDialog", "Apply", nullptr));
        closePushButton->setText(QCoreApplication::translate("surfaceTriMeshingDialog", "Close", nullptr));
    } // retranslateUi

};

namespace Ui {
    class surfaceTriMeshingDialog: public Ui_surfaceTriMeshingDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SURFACETRIMESHINGDIALOG_H
