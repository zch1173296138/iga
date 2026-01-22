/********************************************************************************
** Form generated from reading UI file 'SearchInfo.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SEARCHINFO_H
#define UI_SEARCHINFO_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_SearchInfo
{
public:
    QVBoxLayout *verticalLayout;
    QScrollArea *scrollArea;
    QWidget *scrollAreaWidgetContents;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label;
    QComboBox *comboBox_DataProducer;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_2;
    QComboBox *comboBox_ElementType;
    QHBoxLayout *horizontalLayout;
    QComboBox *comboBox_ElementItem;
    QComboBox *comboBox_SearchWay;
    QLineEdit *lineEdit_Value0;
    QLabel *label_To;
    QLineEdit *lineEdit_Value1;
    QLineEdit *lineEdit_Value2;
    QSpacerItem *horizontalSpacer_3;
    QLineEdit *lineEdit_Epsilon;
    QHBoxLayout *horizontalLayout_5;
    QPushButton *btn_SearchData;
    QPushButton *btn_Reset;
    QPushButton *btn_Clear;
    QTableWidget *tableWidget_SearchInfo;
    QHBoxLayout *horizontalLayout_2;
    QSpacerItem *horizontalSpacer;
    QPushButton *btn_FirstPage;
    QPushButton *btn_LastPage;
    QLabel *label_CurrentPage;
    QPushButton *btn_NextPage;
    QPushButton *btn_FinalPage;
    QLabel *label_4;
    QLineEdit *lineEdit_CustomPage;
    QLabel *label_5;
    QSpacerItem *horizontalSpacer_2;

    void setupUi(QWidget *SearchInfo)
    {
        if (SearchInfo->objectName().isEmpty())
            SearchInfo->setObjectName(QString::fromUtf8("SearchInfo"));
        SearchInfo->resize(839, 613);
        SearchInfo->setStyleSheet(QString::fromUtf8("QHeaderView                   \n"
"{\n"
"    background:transparent;        \n"
"}\n"
"QHeaderView::section           \n"
"{\n"
"    font-size:14px;                \n"
"    font-family:\"Microsoft YaHei\";\n"
"    color:#111111;                \n"
" \n"
"    background:rgb(170, 255, 255);                         \n"
"    text-align:left;               \n"
" \n"
"    min-height:49px;              \n"
"    max-height:49px;              \n"
" \n"
"    margin-left:0px;              \n"
"    padding-left:0px;              \n"
"}\n"
"QTableView QTableCornerButton::section {\n"
"    color: white;\n"
"    background-color: rgb(170, 255, 255);\n"
"    border-radius:0px;\n"
"    padding:12px 0 0 10px;\n"
" }\n"
" QTableWidget                  \n"
"{\n"
"    background:#FFFFFF;         \n"
"border:20px;\n"
"    font-size:14px;                \n"
"    font-family:\"Microsoft YaHei\"; \n"
"    color:#000000;                \n"
"}\n"
" QTableWidget::item           \n"
"{\n"
" \n"
"}\n"
" QTableWidget::item::selected      \n"
""
                        "{\n"
"    color:white;                       \n"
"    background:#0088ff;             \n"
"}\n"
" QScrollBar::handle:vertical       \n"
"{\n"
"    background: rgba(125,125,125,20%); \n"
"    border: 0px solid grey;           \n"
"    border-radius:3px;                 \n"
"    width:20px;                      \n"
"}\n"
"QScrollBar::vertical                 \n"
"{\n"
"    border-width:1px;                       \n"
"    border-style: solid;                    \n"
"    border-color: rgba(255, 255, 255, 10%); \n"
"    width: 20px;                             \n"
"    margin:0px 0px 0px 0px;                 \n"
"    border-radius:3px;                      \n"
"}\n"
"\n"
"\n"
" QScrollBar::handle:horizontal       \n"
"{\n"
"    background: rgba(125,125,125,20%); \n"
"    border: 0px solid grey;           \n"
"    border-radius:3px;                 \n"
"    height:20px;                      \n"
"}\n"
"QScrollBar::horizontal                 \n"
"{\n"
"    border-width:1px;                       \n"
"    border-style:"
                        " solid;                    \n"
"    border-color: rgba(255, 255, 255, 10%); \n"
"    height: 20px;                             \n"
"    margin:0px 0px 0px 0px;                 \n"
"    border-radius:3px;                      \n"
"}\n"
"QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical \n"
"{\n"
"    background:rgba(255,255,255,10%);                           \n"
"}\n"
"QScollBar::add-line:vertical, QScrollBar::sub-line:vertical  \n"
"{\n"
"    background:transparent;                                      \n"
"}"));
        verticalLayout = new QVBoxLayout(SearchInfo);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        scrollArea = new QScrollArea(SearchInfo);
        scrollArea->setObjectName(QString::fromUtf8("scrollArea"));
        scrollArea->setStyleSheet(QString::fromUtf8("QHeaderView                    // QTableWidget \346\240\207\351\242\230\345\244\264\346\225\264\344\270\252\345\214\272\345\237\237\n"
"{\n"
"    background:transparent;        // \346\225\264\344\270\252\346\240\207\351\242\230\345\244\264\345\214\272\345\237\237\350\203\214\346\231\257\350\211\262\n"
"}\n"
"QHeaderView::section           // \346\240\207\351\242\230\345\244\264 \346\257\217\344\270\252\345\215\225\347\213\254\347\232\204\346\240\207\351\242\230\345\214\272\345\237\237\n"
"{\n"
"    font-size:14px;                // \346\257\217\344\270\252\346\240\207\351\242\230\347\232\204\345\255\227\344\275\223\345\244\247\345\260\217\n"
"    font-family:\"Microsoft YaHei\"; // \346\257\217\344\270\252\346\240\207\351\242\230\347\232\204\345\255\227\344\275\223\347\261\273\345\236\213\n"
"    color:#FFFFFF;                 // \346\257\217\344\270\252\346\240\207\351\242\230\347\232\204\345\255\227\344\275\223\351\242\234\350\211\262\n"
" \n"
"    background:#60669B;            // \346\257\217\344\270\252\346"
                        "\240\207\351\242\230\345\214\272\345\237\237\347\232\204\350\203\214\346\231\257\350\211\262\n"
"    border:none;                   // \346\257\217\344\270\252\346\240\207\351\242\230\345\214\272\345\237\237\347\232\204\350\276\271\346\241\206\n"
"    text-align:left;               // \346\257\217\344\270\252\346\240\207\351\242\230\347\232\204\345\257\271\351\275\220\346\226\271\345\274\217\n"
" \n"
" \n"
"    min-height:49px;               // \346\240\207\351\242\230\345\214\272\345\237\237\347\232\204\351\253\230\345\272\246\n"
"    max-height:49px;               //\n"
" \n"
"    margin-left:0px;               // \346\257\217\344\270\252\346\240\207\351\242\230\345\214\272\345\237\237\347\232\204margin\n"
"    padding-left:0px;              // \346\257\217\344\270\252\346\240\207\351\242\230\345\214\272\345\237\237\347\232\204padding\n"
"}\n"
" QTableWidget                   // \346\225\264\344\270\252\350\241\250\346\240\274\346\216\247\344\273\266\n"
"{\n"
"    background:#FFFFFF;            // \346\225\264"
                        "\344\270\252\350\241\250\346\240\274\346\216\247\344\273\266 \350\203\214\346\231\257\350\211\262\n"
"    border:none;                   // \346\225\264\344\270\252\350\241\250\346\240\274\346\216\247\344\273\266 \350\276\271\346\241\206\n"
" \n"
"    font-size:12px;                // \346\211\200\346\234\211\345\255\227\344\275\223\345\244\247\345\260\217\n"
"    font-family:\"Microsoft YaHei\"; // \346\211\200\346\234\211\345\255\227\344\275\223 family\n"
"    color:#000000;                 // \346\211\200\346\234\211\345\255\227\344\275\223\351\242\234\350\211\262\n"
"}\n"
" QTableWidget::item                // \346\257\217\344\270\252\345\215\225\345\205\203\346\240\274\n"
"{\n"
"    border-bottom:1px solid #EEF1F7 ; // \345\217\252\346\230\276\347\244\272\346\257\217\344\270\252\345\215\225\345\205\203\346\240\274\344\270\213\350\276\271\346\241\206\n"
"}\n"
" QTableWidget::item::selected      // \346\257\217\344\270\252\345\215\225\345\205\203\346\240\274\350\242\253\351\200\211\344\270\255\347\212\266\346"
                        "\200\201\n"
"{\n"
"    color:white;                        // \346\257\217\344\270\252\345\215\225\345\205\203\346\240\274\350\242\253\351\200\211\344\270\255\346\227\266 \345\255\227\344\275\223\351\242\234\350\211\262\n"
"    background:#0088ff;               // \346\257\217\344\270\252\345\215\225\345\205\203\346\240\274\350\242\253\351\200\211\344\270\255\346\227\266 \350\203\214\346\231\257\351\242\234\350\211\262\n"
"}\n"
" QScrollBar::handle:vertical        // \345\236\202\347\233\264\346\273\232\345\212\250\346\235\241 handle\n"
"{\n"
"    background: rgba(255,255,255,20%); // \345\236\202\347\233\264\346\273\232\345\212\250\346\235\241 handle \347\232\204\350\203\214\346\231\257\350\211\262\n"
"    border: 0px solid grey;            // \345\236\202\347\233\264\346\273\232\345\212\250\346\235\241 handle \350\276\271\346\241\206\n"
"    border-radius:3px;                 // \345\236\202\347\233\264\346\273\232\345\212\250\346\235\241 handle \345\234\206\350\247\222\n"
"    width: 8px;                   "
                        "     // \345\236\202\347\233\264\346\273\232\345\212\250\346\235\241 handle \345\256\275\345\272\246\n"
"}\n"
"QScrollBar::vertical                    // \345\236\202\347\233\264\346\273\232\345\212\250\346\235\241 \345\214\272\345\237\237\n"
"{\n"
"    border-width:1px;                       // \345\236\202\347\233\264\346\273\232\345\212\250\346\235\241 \345\214\272\345\237\237 \350\276\271\346\241\206\345\256\275\345\272\246\n"
"    border-style: solid;                    // \345\236\202\347\233\264\346\273\232\345\212\250\346\235\241 \345\214\272\345\237\237 \350\276\271\346\241\206\347\261\273\345\236\213\n"
"    border-color: rgba(255, 255, 255, 10%); // \345\236\202\347\233\264\346\273\232\345\212\250\346\235\241 \345\214\272\345\237\237 \350\276\271\346\241\206\351\242\234\350\211\262\n"
"    width: 8px;                             // \345\236\202\347\233\264\346\273\232\345\212\250\346\235\241 \345\214\272\345\237\237 \345\256\275\345\272\246\n"
"    margin:0px 0px 0px 0px;                 // \345\236"
                        "\202\347\233\264\346\273\232\345\212\250\346\235\241 \345\214\272\345\237\237 margin\n"
"    border-radius:3px;                      // \345\236\202\347\233\264\346\273\232\345\212\250\346\235\241 \345\214\272\345\237\237 \345\234\206\350\247\222\n"
"}\n"
"QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical // \345\236\202\347\233\264\346\273\232\345\212\250\346\235\241  handle\344\270\212\343\200\201\344\270\213\345\214\272\345\237\237\357\274\210\346\234\252\350\242\253handle\345\215\240\347\224\250\347\232\204\345\214\272\345\237\237\357\274\211\n"
"{\n"
"    background:rgba(255,255,255,10%);                            // \345\236\202\347\233\264\346\273\232\345\212\250\346\235\241 handle\344\270\212\343\200\201\344\270\213\345\214\272\345\237\237\347\232\204\350\203\214\346\231\257\350\211\262\n"
"}\n"
"QScollBar::add-line:vertical, QScrollBar::sub-line:vertical  // \345\236\202\347\233\264\346\273\232\345\212\250\346\235\241 \346\234\200\351\241\266\347\253\257\344\270\216\346\234\200\344\275\216"
                        "\347\253\257\347\232\204\345\214\272\345\237\237\n"
"{\n"
"    background:transparent;                                      // \345\236\202\347\233\264\346\273\232\345\212\250\346\235\241 \346\234\200\351\241\266\347\253\257\344\270\216\346\234\200\344\275\216\347\253\257\345\214\272\345\237\237\347\232\204\350\203\214\346\231\257\350\211\262\n"
"}"));
        scrollArea->setWidgetResizable(true);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName(QString::fromUtf8("scrollAreaWidgetContents"));
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 819, 593));
        verticalLayout_2 = new QVBoxLayout(scrollAreaWidgetContents);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        label = new QLabel(scrollAreaWidgetContents);
        label->setObjectName(QString::fromUtf8("label"));
        QSizePolicy sizePolicy(QSizePolicy::Fixed, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(label->sizePolicy().hasHeightForWidth());
        label->setSizePolicy(sizePolicy);

        horizontalLayout_3->addWidget(label);

        comboBox_DataProducer = new QComboBox(scrollAreaWidgetContents);
        comboBox_DataProducer->addItem(QString());
        comboBox_DataProducer->setObjectName(QString::fromUtf8("comboBox_DataProducer"));

        horizontalLayout_3->addWidget(comboBox_DataProducer);


        verticalLayout_2->addLayout(horizontalLayout_3);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        label_2 = new QLabel(scrollAreaWidgetContents);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        sizePolicy.setHeightForWidth(label_2->sizePolicy().hasHeightForWidth());
        label_2->setSizePolicy(sizePolicy);

        horizontalLayout_4->addWidget(label_2);

        comboBox_ElementType = new QComboBox(scrollAreaWidgetContents);
        comboBox_ElementType->setObjectName(QString::fromUtf8("comboBox_ElementType"));

        horizontalLayout_4->addWidget(comboBox_ElementType);


        verticalLayout_2->addLayout(horizontalLayout_4);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        comboBox_ElementItem = new QComboBox(scrollAreaWidgetContents);
        comboBox_ElementItem->setObjectName(QString::fromUtf8("comboBox_ElementItem"));
        QSizePolicy sizePolicy1(QSizePolicy::Expanding, QSizePolicy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(comboBox_ElementItem->sizePolicy().hasHeightForWidth());
        comboBox_ElementItem->setSizePolicy(sizePolicy1);
        comboBox_ElementItem->setMinimumSize(QSize(100, 0));

        horizontalLayout->addWidget(comboBox_ElementItem);

        comboBox_SearchWay = new QComboBox(scrollAreaWidgetContents);
        comboBox_SearchWay->setObjectName(QString::fromUtf8("comboBox_SearchWay"));
        sizePolicy1.setHeightForWidth(comboBox_SearchWay->sizePolicy().hasHeightForWidth());
        comboBox_SearchWay->setSizePolicy(sizePolicy1);
        comboBox_SearchWay->setMinimumSize(QSize(140, 0));

        horizontalLayout->addWidget(comboBox_SearchWay);

        lineEdit_Value0 = new QLineEdit(scrollAreaWidgetContents);
        lineEdit_Value0->setObjectName(QString::fromUtf8("lineEdit_Value0"));
        QSizePolicy sizePolicy2(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(lineEdit_Value0->sizePolicy().hasHeightForWidth());
        lineEdit_Value0->setSizePolicy(sizePolicy2);

        horizontalLayout->addWidget(lineEdit_Value0);

        label_To = new QLabel(scrollAreaWidgetContents);
        label_To->setObjectName(QString::fromUtf8("label_To"));

        horizontalLayout->addWidget(label_To);

        lineEdit_Value1 = new QLineEdit(scrollAreaWidgetContents);
        lineEdit_Value1->setObjectName(QString::fromUtf8("lineEdit_Value1"));
        sizePolicy2.setHeightForWidth(lineEdit_Value1->sizePolicy().hasHeightForWidth());
        lineEdit_Value1->setSizePolicy(sizePolicy2);

        horizontalLayout->addWidget(lineEdit_Value1);

        lineEdit_Value2 = new QLineEdit(scrollAreaWidgetContents);
        lineEdit_Value2->setObjectName(QString::fromUtf8("lineEdit_Value2"));
        sizePolicy2.setHeightForWidth(lineEdit_Value2->sizePolicy().hasHeightForWidth());
        lineEdit_Value2->setSizePolicy(sizePolicy2);

        horizontalLayout->addWidget(lineEdit_Value2);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_3);


        verticalLayout_2->addLayout(horizontalLayout);

        lineEdit_Epsilon = new QLineEdit(scrollAreaWidgetContents);
        lineEdit_Epsilon->setObjectName(QString::fromUtf8("lineEdit_Epsilon"));
        lineEdit_Epsilon->setEnabled(true);

        verticalLayout_2->addWidget(lineEdit_Epsilon);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        btn_SearchData = new QPushButton(scrollAreaWidgetContents);
        btn_SearchData->setObjectName(QString::fromUtf8("btn_SearchData"));

        horizontalLayout_5->addWidget(btn_SearchData);

        btn_Reset = new QPushButton(scrollAreaWidgetContents);
        btn_Reset->setObjectName(QString::fromUtf8("btn_Reset"));

        horizontalLayout_5->addWidget(btn_Reset);

        btn_Clear = new QPushButton(scrollAreaWidgetContents);
        btn_Clear->setObjectName(QString::fromUtf8("btn_Clear"));

        horizontalLayout_5->addWidget(btn_Clear);


        verticalLayout_2->addLayout(horizontalLayout_5);

        tableWidget_SearchInfo = new QTableWidget(scrollAreaWidgetContents);
        tableWidget_SearchInfo->setObjectName(QString::fromUtf8("tableWidget_SearchInfo"));
        tableWidget_SearchInfo->setStyleSheet(QString::fromUtf8(""));
        tableWidget_SearchInfo->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
        tableWidget_SearchInfo->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
        tableWidget_SearchInfo->setSizeAdjustPolicy(QAbstractScrollArea::AdjustToContents);
        tableWidget_SearchInfo->setAutoScroll(true);
        tableWidget_SearchInfo->setEditTriggers(QAbstractItemView::NoEditTriggers);
        tableWidget_SearchInfo->setIconSize(QSize(20, 20));
        tableWidget_SearchInfo->setRowCount(0);
        tableWidget_SearchInfo->setColumnCount(0);
        tableWidget_SearchInfo->horizontalHeader()->setMinimumSectionSize(30);
        tableWidget_SearchInfo->verticalHeader()->setMinimumSectionSize(30);

        verticalLayout_2->addWidget(tableWidget_SearchInfo);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer);

        btn_FirstPage = new QPushButton(scrollAreaWidgetContents);
        btn_FirstPage->setObjectName(QString::fromUtf8("btn_FirstPage"));

        horizontalLayout_2->addWidget(btn_FirstPage);

        btn_LastPage = new QPushButton(scrollAreaWidgetContents);
        btn_LastPage->setObjectName(QString::fromUtf8("btn_LastPage"));

        horizontalLayout_2->addWidget(btn_LastPage);

        label_CurrentPage = new QLabel(scrollAreaWidgetContents);
        label_CurrentPage->setObjectName(QString::fromUtf8("label_CurrentPage"));

        horizontalLayout_2->addWidget(label_CurrentPage);

        btn_NextPage = new QPushButton(scrollAreaWidgetContents);
        btn_NextPage->setObjectName(QString::fromUtf8("btn_NextPage"));

        horizontalLayout_2->addWidget(btn_NextPage);

        btn_FinalPage = new QPushButton(scrollAreaWidgetContents);
        btn_FinalPage->setObjectName(QString::fromUtf8("btn_FinalPage"));

        horizontalLayout_2->addWidget(btn_FinalPage);

        label_4 = new QLabel(scrollAreaWidgetContents);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        sizePolicy.setHeightForWidth(label_4->sizePolicy().hasHeightForWidth());
        label_4->setSizePolicy(sizePolicy);
        label_4->setLayoutDirection(Qt::RightToLeft);

        horizontalLayout_2->addWidget(label_4);

        lineEdit_CustomPage = new QLineEdit(scrollAreaWidgetContents);
        lineEdit_CustomPage->setObjectName(QString::fromUtf8("lineEdit_CustomPage"));
        QSizePolicy sizePolicy3(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy3.setHorizontalStretch(0);
        sizePolicy3.setVerticalStretch(0);
        sizePolicy3.setHeightForWidth(lineEdit_CustomPage->sizePolicy().hasHeightForWidth());
        lineEdit_CustomPage->setSizePolicy(sizePolicy3);
        lineEdit_CustomPage->setMaximumSize(QSize(50, 16675));

        horizontalLayout_2->addWidget(lineEdit_CustomPage);

        label_5 = new QLabel(scrollAreaWidgetContents);
        label_5->setObjectName(QString::fromUtf8("label_5"));
        sizePolicy.setHeightForWidth(label_5->sizePolicy().hasHeightForWidth());
        label_5->setSizePolicy(sizePolicy);

        horizontalLayout_2->addWidget(label_5);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_2);


        verticalLayout_2->addLayout(horizontalLayout_2);

        scrollArea->setWidget(scrollAreaWidgetContents);

        verticalLayout->addWidget(scrollArea);


        retranslateUi(SearchInfo);

        QMetaObject::connectSlotsByName(SearchInfo);
    } // setupUi

    void retranslateUi(QWidget *SearchInfo)
    {
        SearchInfo->setWindowTitle(QCoreApplication::translate("SearchInfo", "Form", nullptr));
        label->setText(QCoreApplication::translate("SearchInfo", "Data Producer", nullptr));
        comboBox_DataProducer->setItemText(0, QCoreApplication::translate("SearchInfo", "(none)", nullptr));

        label_2->setText(QCoreApplication::translate("SearchInfo", "Element Type ", nullptr));
        label_To->setText(QCoreApplication::translate("SearchInfo", "-", nullptr));
        lineEdit_Value2->setText(QString());
        lineEdit_Value2->setPlaceholderText(QCoreApplication::translate("SearchInfo", "z", nullptr));
        lineEdit_Epsilon->setPlaceholderText(QCoreApplication::translate("SearchInfo", "epsilon", nullptr));
        btn_SearchData->setText(QCoreApplication::translate("SearchInfo", "Search Data", nullptr));
        btn_Reset->setText(QCoreApplication::translate("SearchInfo", "Reset", nullptr));
        btn_Clear->setText(QCoreApplication::translate("SearchInfo", "Clear", nullptr));
        btn_FirstPage->setText(QCoreApplication::translate("SearchInfo", "\351\246\226\351\241\265", nullptr));
        btn_LastPage->setText(QCoreApplication::translate("SearchInfo", "\344\270\212\344\270\200\351\241\265", nullptr));
        label_CurrentPage->setText(QString());
        btn_NextPage->setText(QCoreApplication::translate("SearchInfo", "\344\270\213\344\270\200\351\241\265", nullptr));
        btn_FinalPage->setText(QCoreApplication::translate("SearchInfo", "\345\260\276\351\241\265", nullptr));
        label_4->setText(QCoreApplication::translate("SearchInfo", "\347\254\254", nullptr));
        label_5->setText(QCoreApplication::translate("SearchInfo", "\351\241\265", nullptr));
    } // retranslateUi

};

namespace Ui {
    class SearchInfo: public Ui_SearchInfo {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SEARCHINFO_H
