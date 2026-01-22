/********************************************************************************
** Form generated from reading UI file 'iGameQtMainWindow.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_IGAMEQTMAINWINDOW_H
#define UI_IGAMEQTMAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDockWidget>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QWidget>
#include "IQComponents/igqtmodellistview.h"
#include "IQWidgets/igQtVectorWidget.h"
#include "IQWidgets/igqtanimationwidget.h"
#include "IQWidgets/igqtcolorbarwidget.h"
#include "IQWidgets/igqteditmodewidget.h"
#include "IQWidgets/igqtqualitydetectionwidget.h"
#include "IQWidgets/igqtscalarviewwidget.h"
#include "IQWidgets/igqtsearchinfowidget.h"
#include "IQWidgets/igqtstreamtracerwidget.h"
#include "IQWidgets/igqttensorwidget.h"

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *action_SaveMesh;
    QAction *action_Scalar;
    QAction *action_Vector;
    QAction *action_QualityDetection;
    QAction *action_LoadFile;
    QAction *action_SaveSurfacemesh;
    QAction *action_Exit;
    QAction *action_NextMesh;
    QAction *action_LastMesh;
    QAction *action_ClearInfomation;
    QAction *action_DeleteMesh;
    QAction *action_ResetView;
    QAction *action_ViewNormal;
    QAction *action_ShowFeature;
    QAction *action_FaceCull;
    QAction *action_CopyMesh;
    QAction *action_RecoverMesh;
    QAction *action_StrucDeformation;
    QAction *action_EditMode;
    QAction *action_About;
    QAction *action_LeftRotate;
    QAction *action_RightRotate;
    QAction *action_setViewTo_X;
    QAction *action_setViewTo_X1;
    QAction *action_setViewTo_Y;
    QAction *action_setViewTo_Y1;
    QAction *action_setViewTo_Z;
    QAction *action_setViewTo_Z1;
    QAction *action_ShowCenter;
    QAction *action_ResetCenter;
    QAction *action_FaceFlatFill;
    QAction *action_FaceFill;
    QAction *action_IsometricView;
    QAction *action_PickCenter;
    QAction *action_ShowOrientationAxes;
    QAction *action_SaveScreenShot;
    QAction *action_ExportScene;
    QAction *actionExportAnimatedScene;
    QAction *action_SaveExtracts;
    QAction *actionGeometry;
    QAction *action_SaveAnimation;
    QAction *action_Tensor;
    QAction *action_FlowField;
    QAction *action_ExportAnimation;
    QAction *action_RenameWindow;
    QAction *action_Settings;
    QAction *action_ResetSettings;
    QAction *action_ModelEdit;
    QAction *action_ModelView;
    QAction *action_ModelPick;
    QAction *action_ModelCut;
    QAction *action_ColorMap;
    QAction *action_FullScreen;
    QAction *action_1280x720;
    QAction *action_1280x800;
    QAction *action_1280x1024;
    QAction *action_1600x900;
    QAction *action_1920x1080;
    QAction *action_3840x2160;
    QAction *action_CustomView;
    QAction *action_FullWindow;
    QAction *action_Simplification;
    QAction *action_Parameterization;
    QAction *action_Subdivision;
    QAction *action_Remeshing;
    QAction *action_Delaunay;
    QAction *action_ContactUs;
    QAction *action_ChangeBackground;
    QAction *action_ResetBackground;
    QAction *action_StreamLine;
    QAction *action_Glyph;
    QAction *action_SearchInfo;
    QAction *action_SaveMeshAs;
    QAction *action_TmpFile;
    QAction *action_SaveVolumemesh;
    QAction *action_IsShowColorBar;
    QAction *action_LaSmoothing;
    QAction *action_Test;
    QAction *action_TetSimplification;
    QAction *action_SurfaceTriMeshing;
    QAction *action_QuadDominant;
    QWidget *centralwidget;
    QGridLayout *gridLayout;
    QWidget *widget;
    igQtColorBarWidget *widget_2;
    QStatusBar *statusbar;
    QMenuBar *menuBar;
    QMenu *menua;
    QMenu *menu_RecentFiles;
    QMenu *menu_view;
    QMenu *menu_Preview;
    QMenu *menu_meshprocess;
    QMenu *menu_help;
    QMenu *menu;
    QMenu *menua_ChangeEditModel;
    QToolBar *toolBar_meshfile;
    QToolBar *toolBar_meshview;
    QToolBar *toolBar_meshinfo;
    QDockWidget *dockWidget_ModelList;
    QWidget *dockWidgetContents_3;
    igQtModelListView *modelTreeView;
    QToolBar *toolBar;
    QToolBar *toolBar_2;
    QToolBar *toolBar_3;
    QToolBar *toolBar_4;
    QDockWidget *dockWidget_ScalarField;
    igQtScalarViewWidget *widget_ScalarField;
    QDockWidget *dockWidget_VectorField;
    igQtVectorWidget *widget_VectorField;
    QDockWidget *dockWidget_FlowField;
    igQtStreamTracerWidget *widget_FlowField;
    QDockWidget *dockWidget_TensorField;
    igQtTensorWidget *widget_TensorField;
    QDockWidget *dockWidget_SearchInfo;
    igQtSearchInfoWidget *widget_SearchInfo;
    QDockWidget *dockWidget_Animation;
    igQtAnimationWidget *widget_Animation;
    QDockWidget *dockWidget_QualityDetection;
    igQtQualityDetectionWidget *widget_QualityDetection;
    QDockWidget *dockWidget_EditMode;
    igQtEditModeWidget *widget_EditMode;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(1200, 1370);
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(MainWindow->sizePolicy().hasHeightForWidth());
        MainWindow->setSizePolicy(sizePolicy);
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/Ticon/Icons/iGameLogo.png"), QSize(), QIcon::Normal, QIcon::Off);
        MainWindow->setWindowIcon(icon);
        MainWindow->setStyleSheet(QString::fromUtf8("QPalette{background:#555555;}*{outline:0px;color:#000000;}\n"
"QMenuBar{\n"
"border:2px solid #EEF1F7\n"
"}\n"
"\n"
"\n"
""));
        action_SaveMesh = new QAction(MainWindow);
        action_SaveMesh->setObjectName(QString::fromUtf8("action_SaveMesh"));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/Ticon/Icons/icon (5).png"), QSize(), QIcon::Normal, QIcon::Off);
        action_SaveMesh->setIcon(icon1);
        action_Scalar = new QAction(MainWindow);
        action_Scalar->setObjectName(QString::fromUtf8("action_Scalar"));
        action_Vector = new QAction(MainWindow);
        action_Vector->setObjectName(QString::fromUtf8("action_Vector"));
        action_QualityDetection = new QAction(MainWindow);
        action_QualityDetection->setObjectName(QString::fromUtf8("action_QualityDetection"));
        action_LoadFile = new QAction(MainWindow);
        action_LoadFile->setObjectName(QString::fromUtf8("action_LoadFile"));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/Ticon/Icons/icon (4).png"), QSize(), QIcon::Normal, QIcon::Off);
        action_LoadFile->setIcon(icon2);
        action_SaveSurfacemesh = new QAction(MainWindow);
        action_SaveSurfacemesh->setObjectName(QString::fromUtf8("action_SaveSurfacemesh"));
        action_Exit = new QAction(MainWindow);
        action_Exit->setObjectName(QString::fromUtf8("action_Exit"));
        action_NextMesh = new QAction(MainWindow);
        action_NextMesh->setObjectName(QString::fromUtf8("action_NextMesh"));
        action_NextMesh->setCheckable(false);
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/Ticon/Icons/arrow_click_cursor_pointer_icon (1).png"), QSize(), QIcon::Normal, QIcon::Off);
        action_NextMesh->setIcon(icon3);
        QFont font;
        font.setPointSize(10);
        action_NextMesh->setFont(font);
        action_LastMesh = new QAction(MainWindow);
        action_LastMesh->setObjectName(QString::fromUtf8("action_LastMesh"));
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/Ticon/Icons/arrow_click_cursor_pointer_icon.png"), QSize(), QIcon::Normal, QIcon::Off);
        action_LastMesh->setIcon(icon4);
        action_ClearInfomation = new QAction(MainWindow);
        action_ClearInfomation->setObjectName(QString::fromUtf8("action_ClearInfomation"));
        QIcon icon5;
        icon5.addFile(QString::fromUtf8(":/Ticon/Icons/clear.png"), QSize(), QIcon::Normal, QIcon::Off);
        action_ClearInfomation->setIcon(icon5);
        action_DeleteMesh = new QAction(MainWindow);
        action_DeleteMesh->setObjectName(QString::fromUtf8("action_DeleteMesh"));
        QIcon icon6;
        icon6.addFile(QString::fromUtf8(":/Ticon/Icons/Delete.png"), QSize(), QIcon::Normal, QIcon::Off);
        action_DeleteMesh->setIcon(icon6);
        action_ResetView = new QAction(MainWindow);
        action_ResetView->setObjectName(QString::fromUtf8("action_ResetView"));
        QIcon icon7;
        icon7.addFile(QString::fromUtf8(":/Ticon/Icons/icon (8).png"), QSize(), QIcon::Normal, QIcon::Off);
        action_ResetView->setIcon(icon7);
        action_ResetView->setMenuRole(QAction::TextHeuristicRole);
        action_ViewNormal = new QAction(MainWindow);
        action_ViewNormal->setObjectName(QString::fromUtf8("action_ViewNormal"));
        QIcon icon8;
        icon8.addFile(QString::fromUtf8(":/Ticon/Icons/colorPoint.png"), QSize(), QIcon::Normal, QIcon::Off);
        action_ViewNormal->setIcon(icon8);
        action_ShowFeature = new QAction(MainWindow);
        action_ShowFeature->setObjectName(QString::fromUtf8("action_ShowFeature"));
        QIcon icon9;
        icon9.addFile(QString::fromUtf8(":/Ticon/Icons/icon (13).png"), QSize(), QIcon::Normal, QIcon::Off);
        action_ShowFeature->setIcon(icon9);
        action_FaceCull = new QAction(MainWindow);
        action_FaceCull->setObjectName(QString::fromUtf8("action_FaceCull"));
        QIcon icon10;
        icon10.addFile(QString::fromUtf8(":/Ticon/Icons/6610 - View.png"), QSize(), QIcon::Normal, QIcon::Off);
        action_FaceCull->setIcon(icon10);
        action_CopyMesh = new QAction(MainWindow);
        action_CopyMesh->setObjectName(QString::fromUtf8("action_CopyMesh"));
        QIcon icon11;
        icon11.addFile(QString::fromUtf8(":/Ticon/Icons/CopyMesh.svg"), QSize(), QIcon::Normal, QIcon::Off);
        action_CopyMesh->setIcon(icon11);
        action_RecoverMesh = new QAction(MainWindow);
        action_RecoverMesh->setObjectName(QString::fromUtf8("action_RecoverMesh"));
        QIcon icon12;
        icon12.addFile(QString::fromUtf8(":/Ticon/Icons/RecoverMesh.svg"), QSize(), QIcon::Normal, QIcon::Off);
        action_RecoverMesh->setIcon(icon12);
        action_StrucDeformation = new QAction(MainWindow);
        action_StrucDeformation->setObjectName(QString::fromUtf8("action_StrucDeformation"));
        action_EditMode = new QAction(MainWindow);
        action_EditMode->setObjectName(QString::fromUtf8("action_EditMode"));
        action_About = new QAction(MainWindow);
        action_About->setObjectName(QString::fromUtf8("action_About"));
        action_LeftRotate = new QAction(MainWindow);
        action_LeftRotate->setObjectName(QString::fromUtf8("action_LeftRotate"));
        QIcon icon13;
        icon13.addFile(QString::fromUtf8(":/Ticon/Icons/zuoxuanzhuan90du.svg"), QSize(), QIcon::Normal, QIcon::Off);
        action_LeftRotate->setIcon(icon13);
        action_RightRotate = new QAction(MainWindow);
        action_RightRotate->setObjectName(QString::fromUtf8("action_RightRotate"));
        QIcon icon14;
        icon14.addFile(QString::fromUtf8(":/Ticon/Icons/youxuanzhuan90du.svg"), QSize(), QIcon::Normal, QIcon::Off);
        action_RightRotate->setIcon(icon14);
        action_setViewTo_X = new QAction(MainWindow);
        action_setViewTo_X->setObjectName(QString::fromUtf8("action_setViewTo_X"));
        QIcon icon15;
        icon15.addFile(QString::fromUtf8(":/Ticon/Icons/+X.svg"), QSize(), QIcon::Normal, QIcon::Off);
        action_setViewTo_X->setIcon(icon15);
        action_setViewTo_X1 = new QAction(MainWindow);
        action_setViewTo_X1->setObjectName(QString::fromUtf8("action_setViewTo_X1"));
        QIcon icon16;
        icon16.addFile(QString::fromUtf8(":/Ticon/Icons/-X.svg"), QSize(), QIcon::Normal, QIcon::Off);
        action_setViewTo_X1->setIcon(icon16);
        action_setViewTo_Y = new QAction(MainWindow);
        action_setViewTo_Y->setObjectName(QString::fromUtf8("action_setViewTo_Y"));
        QIcon icon17;
        icon17.addFile(QString::fromUtf8(":/Ticon/Icons/+Y.svg"), QSize(), QIcon::Normal, QIcon::Off);
        action_setViewTo_Y->setIcon(icon17);
        action_setViewTo_Y1 = new QAction(MainWindow);
        action_setViewTo_Y1->setObjectName(QString::fromUtf8("action_setViewTo_Y1"));
        QIcon icon18;
        icon18.addFile(QString::fromUtf8(":/Ticon/Icons/-Y.svg"), QSize(), QIcon::Normal, QIcon::Off);
        action_setViewTo_Y1->setIcon(icon18);
        action_setViewTo_Z = new QAction(MainWindow);
        action_setViewTo_Z->setObjectName(QString::fromUtf8("action_setViewTo_Z"));
        QIcon icon19;
        icon19.addFile(QString::fromUtf8(":/Ticon/Icons/+Z.svg"), QSize(), QIcon::Normal, QIcon::Off);
        action_setViewTo_Z->setIcon(icon19);
        action_setViewTo_Z1 = new QAction(MainWindow);
        action_setViewTo_Z1->setObjectName(QString::fromUtf8("action_setViewTo_Z1"));
        QIcon icon20;
        icon20.addFile(QString::fromUtf8(":/Ticon/Icons/-Z.svg"), QSize(), QIcon::Normal, QIcon::Off);
        action_setViewTo_Z1->setIcon(icon20);
        action_ShowCenter = new QAction(MainWindow);
        action_ShowCenter->setObjectName(QString::fromUtf8("action_ShowCenter"));
        QIcon icon21;
        icon21.addFile(QString::fromUtf8(":/Ticon/Icons/ShowCenterAxes.svg"), QSize(), QIcon::Normal, QIcon::Off);
        action_ShowCenter->setIcon(icon21);
        action_ResetCenter = new QAction(MainWindow);
        action_ResetCenter->setObjectName(QString::fromUtf8("action_ResetCenter"));
        QIcon icon22;
        icon22.addFile(QString::fromUtf8(":/Ticon/Icons/ResetCenter.svg"), QSize(), QIcon::Normal, QIcon::Off);
        action_ResetCenter->setIcon(icon22);
        action_FaceFlatFill = new QAction(MainWindow);
        action_FaceFlatFill->setObjectName(QString::fromUtf8("action_FaceFlatFill"));
        QIcon icon23;
        icon23.addFile(QString::fromUtf8(":/Ticon/Icons/facefill.png"), QSize(), QIcon::Normal, QIcon::Off);
        action_FaceFlatFill->setIcon(icon23);
        action_FaceFill = new QAction(MainWindow);
        action_FaceFill->setObjectName(QString::fromUtf8("action_FaceFill"));
        QIcon icon24;
        icon24.addFile(QString::fromUtf8(":/Ticon/Icons/icon (12).png"), QSize(), QIcon::Normal, QIcon::Off);
        action_FaceFill->setIcon(icon24);
        action_IsometricView = new QAction(MainWindow);
        action_IsometricView->setObjectName(QString::fromUtf8("action_IsometricView"));
        QIcon icon25;
        icon25.addFile(QString::fromUtf8(":/Ticon/Icons/IsometricView.svg"), QSize(), QIcon::Normal, QIcon::Off);
        action_IsometricView->setIcon(icon25);
        action_PickCenter = new QAction(MainWindow);
        action_PickCenter->setObjectName(QString::fromUtf8("action_PickCenter"));
        QIcon icon26;
        icon26.addFile(QString::fromUtf8(":/Ticon/Icons/PickCenter.svg"), QSize(), QIcon::Normal, QIcon::Off);
        action_PickCenter->setIcon(icon26);
        action_ShowOrientationAxes = new QAction(MainWindow);
        action_ShowOrientationAxes->setObjectName(QString::fromUtf8("action_ShowOrientationAxes"));
        QIcon icon27;
        icon27.addFile(QString::fromUtf8(":/Ticon/Icons/ShowOrientationAxes.svg"), QSize(), QIcon::Normal, QIcon::Off);
        action_ShowOrientationAxes->setIcon(icon27);
        action_SaveScreenShot = new QAction(MainWindow);
        action_SaveScreenShot->setObjectName(QString::fromUtf8("action_SaveScreenShot"));
        action_ExportScene = new QAction(MainWindow);
        action_ExportScene->setObjectName(QString::fromUtf8("action_ExportScene"));
        actionExportAnimatedScene = new QAction(MainWindow);
        actionExportAnimatedScene->setObjectName(QString::fromUtf8("actionExportAnimatedScene"));
        action_SaveExtracts = new QAction(MainWindow);
        action_SaveExtracts->setObjectName(QString::fromUtf8("action_SaveExtracts"));
        actionGeometry = new QAction(MainWindow);
        actionGeometry->setObjectName(QString::fromUtf8("actionGeometry"));
        action_SaveAnimation = new QAction(MainWindow);
        action_SaveAnimation->setObjectName(QString::fromUtf8("action_SaveAnimation"));
        action_Tensor = new QAction(MainWindow);
        action_Tensor->setObjectName(QString::fromUtf8("action_Tensor"));
        action_FlowField = new QAction(MainWindow);
        action_FlowField->setObjectName(QString::fromUtf8("action_FlowField"));
        action_ExportAnimation = new QAction(MainWindow);
        action_ExportAnimation->setObjectName(QString::fromUtf8("action_ExportAnimation"));
        action_RenameWindow = new QAction(MainWindow);
        action_RenameWindow->setObjectName(QString::fromUtf8("action_RenameWindow"));
        action_Settings = new QAction(MainWindow);
        action_Settings->setObjectName(QString::fromUtf8("action_Settings"));
        action_ResetSettings = new QAction(MainWindow);
        action_ResetSettings->setObjectName(QString::fromUtf8("action_ResetSettings"));
        action_ModelEdit = new QAction(MainWindow);
        action_ModelEdit->setObjectName(QString::fromUtf8("action_ModelEdit"));
        action_ModelView = new QAction(MainWindow);
        action_ModelView->setObjectName(QString::fromUtf8("action_ModelView"));
        action_ModelPick = new QAction(MainWindow);
        action_ModelPick->setObjectName(QString::fromUtf8("action_ModelPick"));
        action_ModelCut = new QAction(MainWindow);
        action_ModelCut->setObjectName(QString::fromUtf8("action_ModelCut"));
        action_ColorMap = new QAction(MainWindow);
        action_ColorMap->setObjectName(QString::fromUtf8("action_ColorMap"));
        action_FullScreen = new QAction(MainWindow);
        action_FullScreen->setObjectName(QString::fromUtf8("action_FullScreen"));
        action_1280x720 = new QAction(MainWindow);
        action_1280x720->setObjectName(QString::fromUtf8("action_1280x720"));
        action_1280x800 = new QAction(MainWindow);
        action_1280x800->setObjectName(QString::fromUtf8("action_1280x800"));
        action_1280x1024 = new QAction(MainWindow);
        action_1280x1024->setObjectName(QString::fromUtf8("action_1280x1024"));
        action_1600x900 = new QAction(MainWindow);
        action_1600x900->setObjectName(QString::fromUtf8("action_1600x900"));
        action_1920x1080 = new QAction(MainWindow);
        action_1920x1080->setObjectName(QString::fromUtf8("action_1920x1080"));
        action_3840x2160 = new QAction(MainWindow);
        action_3840x2160->setObjectName(QString::fromUtf8("action_3840x2160"));
        action_CustomView = new QAction(MainWindow);
        action_CustomView->setObjectName(QString::fromUtf8("action_CustomView"));
        action_FullWindow = new QAction(MainWindow);
        action_FullWindow->setObjectName(QString::fromUtf8("action_FullWindow"));
        action_Simplification = new QAction(MainWindow);
        action_Simplification->setObjectName(QString::fromUtf8("action_Simplification"));
        action_Parameterization = new QAction(MainWindow);
        action_Parameterization->setObjectName(QString::fromUtf8("action_Parameterization"));
        action_Subdivision = new QAction(MainWindow);
        action_Subdivision->setObjectName(QString::fromUtf8("action_Subdivision"));
        action_Remeshing = new QAction(MainWindow);
        action_Remeshing->setObjectName(QString::fromUtf8("action_Remeshing"));
        action_Delaunay = new QAction(MainWindow);
        action_Delaunay->setObjectName(QString::fromUtf8("action_Delaunay"));
        action_ContactUs = new QAction(MainWindow);
        action_ContactUs->setObjectName(QString::fromUtf8("action_ContactUs"));
        action_ChangeBackground = new QAction(MainWindow);
        action_ChangeBackground->setObjectName(QString::fromUtf8("action_ChangeBackground"));
        QIcon icon28;
        icon28.addFile(QString::fromUtf8(":/Ticon/Icons/begin.jpg"), QSize(), QIcon::Normal, QIcon::Off);
        action_ChangeBackground->setIcon(icon28);
        action_ResetBackground = new QAction(MainWindow);
        action_ResetBackground->setObjectName(QString::fromUtf8("action_ResetBackground"));
        action_StreamLine = new QAction(MainWindow);
        action_StreamLine->setObjectName(QString::fromUtf8("action_StreamLine"));
        action_StreamLine->setCheckable(false);
        QIcon icon29;
        icon29.addFile(QString::fromUtf8(":/Ticon/Icons/StreamTracer.svg"), QSize(), QIcon::Normal, QIcon::Off);
        action_StreamLine->setIcon(icon29);
        action_Glyph = new QAction(MainWindow);
        action_Glyph->setObjectName(QString::fromUtf8("action_Glyph"));
        QIcon icon30;
        icon30.addFile(QString::fromUtf8(":/Ticon/Icons/Glyph.svg"), QSize(), QIcon::Normal, QIcon::Off);
        action_Glyph->setIcon(icon30);
        action_SearchInfo = new QAction(MainWindow);
        action_SearchInfo->setObjectName(QString::fromUtf8("action_SearchInfo"));
        action_SaveMeshAs = new QAction(MainWindow);
        action_SaveMeshAs->setObjectName(QString::fromUtf8("action_SaveMeshAs"));
        action_TmpFile = new QAction(MainWindow);
        action_TmpFile->setObjectName(QString::fromUtf8("action_TmpFile"));
        action_SaveVolumemesh = new QAction(MainWindow);
        action_SaveVolumemesh->setObjectName(QString::fromUtf8("action_SaveVolumemesh"));
        action_IsShowColorBar = new QAction(MainWindow);
        action_IsShowColorBar->setObjectName(QString::fromUtf8("action_IsShowColorBar"));
        QIcon icon31;
        icon31.addFile(QString::fromUtf8(":/Ticon/Icons/ScalarBar.svg"), QSize(), QIcon::Normal, QIcon::Off);
        action_IsShowColorBar->setIcon(icon31);
        action_LaSmoothing = new QAction(MainWindow);
        action_LaSmoothing->setObjectName(QString::fromUtf8("action_LaSmoothing"));
        action_Test = new QAction(MainWindow);
        action_Test->setObjectName(QString::fromUtf8("action_Test"));
        action_TetSimplification = new QAction(MainWindow);
        action_TetSimplification->setObjectName(QString::fromUtf8("action_TetSimplification"));
        action_SurfaceTriMeshing = new QAction(MainWindow);
        action_SurfaceTriMeshing->setObjectName(QString::fromUtf8("action_SurfaceTriMeshing"));
        action_QuadDominant = new QAction(MainWindow);
        action_QuadDominant->setObjectName(QString::fromUtf8("action_QuadDominant"));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        centralwidget->setMinimumSize(QSize(185, 350));
        gridLayout = new QGridLayout(centralwidget);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        widget = new QWidget(centralwidget);
        widget->setObjectName(QString::fromUtf8("widget"));
        widget_2 = new igQtColorBarWidget(widget);
        widget_2->setObjectName(QString::fromUtf8("widget_2"));
        widget_2->setGeometry(QRect(160, 290, 120, 80));

        gridLayout->addWidget(widget, 0, 0, 1, 1);

        MainWindow->setCentralWidget(centralwidget);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        MainWindow->setStatusBar(statusbar);
        menuBar = new QMenuBar(MainWindow);
        menuBar->setObjectName(QString::fromUtf8("menuBar"));
        menuBar->setGeometry(QRect(0, 0, 1200, 27));
        menua = new QMenu(menuBar);
        menua->setObjectName(QString::fromUtf8("menua"));
        menu_RecentFiles = new QMenu(menua);
        menu_RecentFiles->setObjectName(QString::fromUtf8("menu_RecentFiles"));
        menu_view = new QMenu(menuBar);
        menu_view->setObjectName(QString::fromUtf8("menu_view"));
        menu_Preview = new QMenu(menu_view);
        menu_Preview->setObjectName(QString::fromUtf8("menu_Preview"));
        menu_meshprocess = new QMenu(menuBar);
        menu_meshprocess->setObjectName(QString::fromUtf8("menu_meshprocess"));
        menu_help = new QMenu(menuBar);
        menu_help->setObjectName(QString::fromUtf8("menu_help"));
        menu = new QMenu(menuBar);
        menu->setObjectName(QString::fromUtf8("menu"));
        menua_ChangeEditModel = new QMenu(menu);
        menua_ChangeEditModel->setObjectName(QString::fromUtf8("menua_ChangeEditModel"));
        MainWindow->setMenuBar(menuBar);
        toolBar_meshfile = new QToolBar(MainWindow);
        toolBar_meshfile->setObjectName(QString::fromUtf8("toolBar_meshfile"));
        toolBar_meshfile->setToolButtonStyle(Qt::ToolButtonFollowStyle);
        MainWindow->addToolBar(Qt::TopToolBarArea, toolBar_meshfile);
        toolBar_meshview = new QToolBar(MainWindow);
        toolBar_meshview->setObjectName(QString::fromUtf8("toolBar_meshview"));
        toolBar_meshview->setLayoutDirection(Qt::LeftToRight);
        toolBar_meshview->setToolButtonStyle(Qt::ToolButtonFollowStyle);
        MainWindow->addToolBar(Qt::TopToolBarArea, toolBar_meshview);
        toolBar_meshinfo = new QToolBar(MainWindow);
        toolBar_meshinfo->setObjectName(QString::fromUtf8("toolBar_meshinfo"));
        toolBar_meshinfo->setToolButtonStyle(Qt::ToolButtonFollowStyle);
        MainWindow->addToolBar(Qt::TopToolBarArea, toolBar_meshinfo);
        dockWidget_ModelList = new QDockWidget(MainWindow);
        dockWidget_ModelList->setObjectName(QString::fromUtf8("dockWidget_ModelList"));
        dockWidget_ModelList->setMinimumSize(QSize(200, 150));
        dockWidget_ModelList->setMaximumSize(QSize(524287, 524287));
        dockWidget_ModelList->setAllowedAreas(Qt::BottomDockWidgetArea|Qt::LeftDockWidgetArea|Qt::RightDockWidgetArea);
        dockWidgetContents_3 = new QWidget();
        dockWidgetContents_3->setObjectName(QString::fromUtf8("dockWidgetContents_3"));
        dockWidgetContents_3->setMinimumSize(QSize(0, 0));
        dockWidgetContents_3->setMaximumSize(QSize(16777215, 16777215));
        modelTreeView = new igQtModelListView(dockWidgetContents_3);
        modelTreeView->setObjectName(QString::fromUtf8("modelTreeView"));
        modelTreeView->setEnabled(true);
        modelTreeView->setGeometry(QRect(9, 9, 0, 0));
        sizePolicy.setHeightForWidth(modelTreeView->sizePolicy().hasHeightForWidth());
        modelTreeView->setSizePolicy(sizePolicy);
        modelTreeView->setFrameShape(QFrame::StyledPanel);
        modelTreeView->setLineWidth(1);
        modelTreeView->setAutoScrollMargin(16);
        modelTreeView->setProperty("showDropIndicator", QVariant(true));
        dockWidget_ModelList->setWidget(dockWidgetContents_3);
        MainWindow->addDockWidget(Qt::LeftDockWidgetArea, dockWidget_ModelList);
        toolBar = new QToolBar(MainWindow);
        toolBar->setObjectName(QString::fromUtf8("toolBar"));
        toolBar->setIconSize(QSize(30, 30));
        MainWindow->addToolBar(Qt::TopToolBarArea, toolBar);
        toolBar_2 = new QToolBar(MainWindow);
        toolBar_2->setObjectName(QString::fromUtf8("toolBar_2"));
        toolBar_2->setIconSize(QSize(30, 30));
        MainWindow->addToolBar(Qt::TopToolBarArea, toolBar_2);
        toolBar_3 = new QToolBar(MainWindow);
        toolBar_3->setObjectName(QString::fromUtf8("toolBar_3"));
        MainWindow->addToolBar(Qt::TopToolBarArea, toolBar_3);
        toolBar_4 = new QToolBar(MainWindow);
        toolBar_4->setObjectName(QString::fromUtf8("toolBar_4"));
        toolBar_4->setIconSize(QSize(30, 30));
        MainWindow->addToolBar(Qt::TopToolBarArea, toolBar_4);
        MainWindow->insertToolBarBreak(toolBar_4);
        dockWidget_ScalarField = new QDockWidget(MainWindow);
        dockWidget_ScalarField->setObjectName(QString::fromUtf8("dockWidget_ScalarField"));
        dockWidget_ScalarField->setMinimumSize(QSize(150, 150));
        dockWidget_ScalarField->setAllowedAreas(Qt::BottomDockWidgetArea|Qt::LeftDockWidgetArea|Qt::RightDockWidgetArea);
        widget_ScalarField = new igQtScalarViewWidget();
        widget_ScalarField->setObjectName(QString::fromUtf8("widget_ScalarField"));
        dockWidget_ScalarField->setWidget(widget_ScalarField);
        MainWindow->addDockWidget(Qt::LeftDockWidgetArea, dockWidget_ScalarField);
        dockWidget_VectorField = new QDockWidget(MainWindow);
        dockWidget_VectorField->setObjectName(QString::fromUtf8("dockWidget_VectorField"));
        dockWidget_VectorField->setMinimumSize(QSize(200, 150));
        dockWidget_VectorField->setAllowedAreas(Qt::BottomDockWidgetArea|Qt::LeftDockWidgetArea|Qt::RightDockWidgetArea);
        widget_VectorField = new igQtVectorWidget();
        widget_VectorField->setObjectName(QString::fromUtf8("widget_VectorField"));
        dockWidget_VectorField->setWidget(widget_VectorField);
        MainWindow->addDockWidget(Qt::LeftDockWidgetArea, dockWidget_VectorField);
        dockWidget_FlowField = new QDockWidget(MainWindow);
        dockWidget_FlowField->setObjectName(QString::fromUtf8("dockWidget_FlowField"));
        dockWidget_FlowField->setMinimumSize(QSize(200, 150));
        dockWidget_FlowField->setAllowedAreas(Qt::BottomDockWidgetArea|Qt::LeftDockWidgetArea|Qt::RightDockWidgetArea);
        widget_FlowField = new igQtStreamTracerWidget();
        widget_FlowField->setObjectName(QString::fromUtf8("widget_FlowField"));
        dockWidget_FlowField->setWidget(widget_FlowField);
        MainWindow->addDockWidget(Qt::LeftDockWidgetArea, dockWidget_FlowField);
        dockWidget_TensorField = new QDockWidget(MainWindow);
        dockWidget_TensorField->setObjectName(QString::fromUtf8("dockWidget_TensorField"));
        dockWidget_TensorField->setMinimumSize(QSize(200, 150));
        dockWidget_TensorField->setAllowedAreas(Qt::BottomDockWidgetArea|Qt::LeftDockWidgetArea|Qt::RightDockWidgetArea);
        widget_TensorField = new igQtTensorWidget();
        widget_TensorField->setObjectName(QString::fromUtf8("widget_TensorField"));
        dockWidget_TensorField->setWidget(widget_TensorField);
        MainWindow->addDockWidget(Qt::LeftDockWidgetArea, dockWidget_TensorField);
        dockWidget_SearchInfo = new QDockWidget(MainWindow);
        dockWidget_SearchInfo->setObjectName(QString::fromUtf8("dockWidget_SearchInfo"));
        dockWidget_SearchInfo->setMinimumSize(QSize(200, 300));
        widget_SearchInfo = new igQtSearchInfoWidget();
        widget_SearchInfo->setObjectName(QString::fromUtf8("widget_SearchInfo"));
        dockWidget_SearchInfo->setWidget(widget_SearchInfo);
        MainWindow->addDockWidget(Qt::RightDockWidgetArea, dockWidget_SearchInfo);
        dockWidget_Animation = new QDockWidget(MainWindow);
        dockWidget_Animation->setObjectName(QString::fromUtf8("dockWidget_Animation"));
        dockWidget_Animation->setAllowedAreas(Qt::BottomDockWidgetArea|Qt::TopDockWidgetArea);
        widget_Animation = new igQtAnimationWidget();
        widget_Animation->setObjectName(QString::fromUtf8("widget_Animation"));
        dockWidget_Animation->setWidget(widget_Animation);
        MainWindow->addDockWidget(Qt::BottomDockWidgetArea, dockWidget_Animation);
        dockWidget_QualityDetection = new QDockWidget(MainWindow);
        dockWidget_QualityDetection->setObjectName(QString::fromUtf8("dockWidget_QualityDetection"));
        dockWidget_QualityDetection->setMinimumSize(QSize(300, 250));
        dockWidget_QualityDetection->setMaximumSize(QSize(400, 400));
        widget_QualityDetection = new igQtQualityDetectionWidget();
        widget_QualityDetection->setObjectName(QString::fromUtf8("widget_QualityDetection"));
        dockWidget_QualityDetection->setWidget(widget_QualityDetection);
        MainWindow->addDockWidget(Qt::RightDockWidgetArea, dockWidget_QualityDetection);
        dockWidget_EditMode = new QDockWidget(MainWindow);
        dockWidget_EditMode->setObjectName(QString::fromUtf8("dockWidget_EditMode"));
        sizePolicy.setHeightForWidth(dockWidget_EditMode->sizePolicy().hasHeightForWidth());
        dockWidget_EditMode->setSizePolicy(sizePolicy);
        dockWidget_EditMode->setMinimumSize(QSize(150, 250));
        widget_EditMode = new igQtEditModeWidget();
        widget_EditMode->setObjectName(QString::fromUtf8("widget_EditMode"));
        dockWidget_EditMode->setWidget(widget_EditMode);
        MainWindow->addDockWidget(Qt::RightDockWidgetArea, dockWidget_EditMode);

        menuBar->addAction(menua->menuAction());
        menuBar->addAction(menu->menuAction());
        menuBar->addAction(menu_view->menuAction());
        menuBar->addAction(menu_meshprocess->menuAction());
        menuBar->addAction(menu_help->menuAction());
        menua->addAction(action_LoadFile);
        menua->addAction(menu_RecentFiles->menuAction());
        menua->addSeparator();
        menua->addAction(action_SaveMesh);
        menua->addAction(action_SaveMeshAs);
        menua->addSeparator();
        menua->addAction(action_CopyMesh);
        menua->addAction(action_RecoverMesh);
        menua->addSeparator();
        menua->addAction(action_SaveScreenShot);
        menua->addAction(actionGeometry);
        menua->addAction(action_SaveAnimation);
        menua->addAction(action_SaveExtracts);
        menua->addSeparator();
        menua->addSeparator();
        menua->addAction(action_ExportScene);
        menua->addAction(actionExportAnimatedScene);
        menua->addSeparator();
        menua->addAction(action_Exit);
        menu_RecentFiles->addAction(action_TmpFile);
        menu_view->addAction(action_Scalar);
        menu_view->addAction(action_Vector);
        menu_view->addAction(action_Tensor);
        menu_view->addAction(action_StrucDeformation);
        menu_view->addAction(action_FlowField);
        menu_view->addAction(action_ExportAnimation);
        menu_view->addAction(action_QualityDetection);
        menu_view->addSeparator();
        menu_view->addSeparator();
        menu_view->addAction(action_ColorMap);
        menu_view->addSeparator();
        menu_view->addAction(menu_Preview->menuAction());
        menu_view->addAction(action_FullScreen);
        menu_Preview->addAction(action_1280x720);
        menu_Preview->addAction(action_1280x800);
        menu_Preview->addAction(action_1280x1024);
        menu_Preview->addAction(action_1600x900);
        menu_Preview->addAction(action_1920x1080);
        menu_Preview->addAction(action_3840x2160);
        menu_Preview->addSeparator();
        menu_Preview->addAction(action_CustomView);
        menu_meshprocess->addAction(action_EditMode);
        menu_meshprocess->addAction(action_LaSmoothing);
        menu_meshprocess->addAction(action_Simplification);
        menu_meshprocess->addAction(action_Parameterization);
        menu_meshprocess->addAction(action_Subdivision);
        menu_meshprocess->addAction(action_Remeshing);
        menu_meshprocess->addAction(action_Delaunay);
        menu_meshprocess->addAction(action_Test);
        menu_meshprocess->addAction(action_TetSimplification);
        menu_meshprocess->addAction(action_SurfaceTriMeshing);
        menu_meshprocess->addAction(action_QuadDominant);
        menu_help->addAction(action_About);
        menu_help->addAction(action_ContactUs);
        menu->addAction(menua_ChangeEditModel->menuAction());
        menu->addAction(action_SearchInfo);
        menu->addSeparator();
        menu->addAction(action_LastMesh);
        menu->addAction(action_NextMesh);
        menu->addSeparator();
        menu->addAction(action_ClearInfomation);
        menu->addAction(action_ResetView);
        menu->addAction(action_ChangeBackground);
        menu->addAction(action_ResetBackground);
        menu->addSeparator();
        menu->addAction(action_Settings);
        menu->addAction(action_ResetSettings);
        menu->addSeparator();
        menu->addAction(action_RenameWindow);
        menu->addAction(action_FullWindow);
        menua_ChangeEditModel->addAction(action_ModelEdit);
        menua_ChangeEditModel->addAction(action_ModelView);
        menua_ChangeEditModel->addAction(action_ModelPick);
        menua_ChangeEditModel->addAction(action_ModelCut);
        toolBar_meshfile->addAction(action_SaveMesh);
        toolBar_meshfile->addAction(action_CopyMesh);
        toolBar_meshfile->addAction(action_RecoverMesh);
        toolBar_meshfile->addAction(action_LastMesh);
        toolBar_meshfile->addAction(action_NextMesh);
        toolBar_meshfile->addAction(action_DeleteMesh);
        toolBar_meshfile->addSeparator();
        toolBar_meshinfo->addAction(action_FaceCull);
        toolBar_meshinfo->addAction(action_FaceFill);
        toolBar_meshinfo->addAction(action_FaceFlatFill);
        toolBar_meshinfo->addAction(action_ShowFeature);
        toolBar_meshinfo->addAction(action_ViewNormal);
        toolBar_meshinfo->addAction(action_ClearInfomation);
        toolBar_meshinfo->addAction(action_ChangeBackground);
        toolBar_meshinfo->addAction(action_ResetView);
        toolBar_2->addAction(action_ShowOrientationAxes);
        toolBar_2->addAction(action_ShowCenter);
        toolBar_2->addAction(action_ResetCenter);
        toolBar_2->addAction(action_PickCenter);
        toolBar_3->addAction(action_StreamLine);
        toolBar_3->addAction(action_Glyph);
        toolBar_4->addAction(action_setViewTo_X);
        toolBar_4->addAction(action_setViewTo_X1);
        toolBar_4->addAction(action_setViewTo_Y);
        toolBar_4->addAction(action_setViewTo_Y1);
        toolBar_4->addAction(action_setViewTo_Z);
        toolBar_4->addAction(action_setViewTo_Z1);
        toolBar_4->addAction(action_IsometricView);
        toolBar_4->addAction(action_LeftRotate);
        toolBar_4->addAction(action_RightRotate);
        toolBar_4->addAction(action_IsShowColorBar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        action_SaveMesh->setText(QCoreApplication::translate("MainWindow", "\344\277\235\345\255\230\347\275\221\346\240\274", nullptr));
        action_Scalar->setText(QCoreApplication::translate("MainWindow", "\346\240\207\351\207\217\345\234\272", nullptr));
        action_Vector->setText(QCoreApplication::translate("MainWindow", "\347\237\242\351\207\217\345\234\272", nullptr));
        action_QualityDetection->setText(QCoreApplication::translate("MainWindow", "\347\275\221\346\240\274\350\264\250\351\207\217\346\243\200\346\265\213", nullptr));
        action_LoadFile->setText(QCoreApplication::translate("MainWindow", "\346\211\223\345\274\200\346\226\207\344\273\266", nullptr));
#if QT_CONFIG(tooltip)
        action_LoadFile->setToolTip(QCoreApplication::translate("MainWindow", "\346\211\223\345\274\200\346\226\207\344\273\266", nullptr));
#endif // QT_CONFIG(tooltip)
        action_SaveSurfacemesh->setText(QCoreApplication::translate("MainWindow", "\350\241\250\351\235\242\347\275\221\346\240\274", nullptr));
        action_Exit->setText(QCoreApplication::translate("MainWindow", "\351\200\200\345\207\272", nullptr));
        action_NextMesh->setText(QCoreApplication::translate("MainWindow", "\344\270\213\344\270\200\344\270\252\346\250\241\345\236\213", nullptr));
        action_LastMesh->setText(QCoreApplication::translate("MainWindow", "\344\270\212\344\270\200\344\270\252\346\250\241\345\236\213", nullptr));
        action_ClearInfomation->setText(QCoreApplication::translate("MainWindow", "\346\270\205\351\231\244\347\273\230\345\210\266\344\277\241\346\201\257", nullptr));
        action_DeleteMesh->setText(QCoreApplication::translate("MainWindow", "\345\210\240\351\231\244\346\250\241\345\236\213", nullptr));
        action_ResetView->setText(QCoreApplication::translate("MainWindow", "\351\207\215\347\275\256\350\247\206\350\247\222", nullptr));
#if QT_CONFIG(tooltip)
        action_ResetView->setToolTip(QCoreApplication::translate("MainWindow", "action_ResetView", nullptr));
#endif // QT_CONFIG(tooltip)
        action_ViewNormal->setText(QCoreApplication::translate("MainWindow", "\346\263\225\345\220\221\351\207\217\345\217\257\350\247\206\345\214\226", nullptr));
        action_ShowFeature->setText(QCoreApplication::translate("MainWindow", "\347\211\271\345\276\201\345\217\257\350\247\206\345\214\226", nullptr));
        action_FaceCull->setText(QCoreApplication::translate("MainWindow", "\351\235\242\345\211\224\351\231\244", nullptr));
        action_CopyMesh->setText(QCoreApplication::translate("MainWindow", "\346\232\202\345\255\230\347\275\221\346\240\274", nullptr));
#if QT_CONFIG(tooltip)
        action_CopyMesh->setToolTip(QCoreApplication::translate("MainWindow", "\346\232\202\345\255\230\347\275\221\346\240\274", nullptr));
#endif // QT_CONFIG(tooltip)
        action_RecoverMesh->setText(QCoreApplication::translate("MainWindow", "\345\257\274\345\205\245\346\232\202\345\255\230\347\275\221\346\240\274", nullptr));
#if QT_CONFIG(tooltip)
        action_RecoverMesh->setToolTip(QCoreApplication::translate("MainWindow", "\345\257\274\345\205\245\346\232\202\345\255\230\347\275\221\346\240\274", nullptr));
#endif // QT_CONFIG(tooltip)
        action_StrucDeformation->setText(QCoreApplication::translate("MainWindow", "\347\273\223\346\236\204\345\275\242\345\217\230", nullptr));
        action_EditMode->setText(QCoreApplication::translate("MainWindow", "\346\250\241\345\274\217\347\274\226\350\276\221", nullptr));
        action_About->setText(QCoreApplication::translate("MainWindow", "\345\205\263\344\272\216iGameMeshView", nullptr));
        action_LeftRotate->setText(QCoreApplication::translate("MainWindow", "\345\267\246\346\227\213\350\275\25490\302\260", nullptr));
#if QT_CONFIG(tooltip)
        action_LeftRotate->setToolTip(QCoreApplication::translate("MainWindow", "\345\267\246\346\227\213\350\275\25490\302\260", nullptr));
#endif // QT_CONFIG(tooltip)
        action_RightRotate->setText(QCoreApplication::translate("MainWindow", "\345\217\263\346\227\213\350\275\25490\302\260", nullptr));
#if QT_CONFIG(tooltip)
        action_RightRotate->setToolTip(QCoreApplication::translate("MainWindow", "\345\217\263\346\227\213\350\275\25490\302\260", nullptr));
#endif // QT_CONFIG(tooltip)
        action_setViewTo_X->setText(QCoreApplication::translate("MainWindow", "Set view direction to +X", nullptr));
#if QT_CONFIG(tooltip)
        action_setViewTo_X->setToolTip(QCoreApplication::translate("MainWindow", "Set view direction to +X", nullptr));
#endif // QT_CONFIG(tooltip)
        action_setViewTo_X1->setText(QCoreApplication::translate("MainWindow", "Set view direction to -X", nullptr));
#if QT_CONFIG(tooltip)
        action_setViewTo_X1->setToolTip(QCoreApplication::translate("MainWindow", "Set view direction to -X", nullptr));
#endif // QT_CONFIG(tooltip)
        action_setViewTo_Y->setText(QCoreApplication::translate("MainWindow", "Set view direction to +Y", nullptr));
#if QT_CONFIG(tooltip)
        action_setViewTo_Y->setToolTip(QCoreApplication::translate("MainWindow", "Set view direction to +Y", nullptr));
#endif // QT_CONFIG(tooltip)
        action_setViewTo_Y1->setText(QCoreApplication::translate("MainWindow", "Set view direction to -Y", nullptr));
#if QT_CONFIG(tooltip)
        action_setViewTo_Y1->setToolTip(QCoreApplication::translate("MainWindow", "Set view direction to -Y", nullptr));
#endif // QT_CONFIG(tooltip)
        action_setViewTo_Z->setText(QCoreApplication::translate("MainWindow", "Set view direction to +Z", nullptr));
#if QT_CONFIG(tooltip)
        action_setViewTo_Z->setToolTip(QCoreApplication::translate("MainWindow", "Set view direction to +Z", nullptr));
#endif // QT_CONFIG(tooltip)
        action_setViewTo_Z1->setText(QCoreApplication::translate("MainWindow", "Set view direction to -Z", nullptr));
#if QT_CONFIG(tooltip)
        action_setViewTo_Z1->setToolTip(QCoreApplication::translate("MainWindow", "Set view direction to -Z", nullptr));
#endif // QT_CONFIG(tooltip)
        action_ShowCenter->setText(QCoreApplication::translate("MainWindow", "Show Center", nullptr));
#if QT_CONFIG(tooltip)
        action_ShowCenter->setToolTip(QCoreApplication::translate("MainWindow", "Show Center", nullptr));
#endif // QT_CONFIG(tooltip)
        action_ResetCenter->setText(QCoreApplication::translate("MainWindow", "Reset Center", nullptr));
#if QT_CONFIG(tooltip)
        action_ResetCenter->setToolTip(QCoreApplication::translate("MainWindow", "Reset Center", nullptr));
#endif // QT_CONFIG(tooltip)
        action_FaceFlatFill->setText(QCoreApplication::translate("MainWindow", "face flat fill", nullptr));
#if QT_CONFIG(tooltip)
        action_FaceFlatFill->setToolTip(QCoreApplication::translate("MainWindow", "face flat fill", nullptr));
#endif // QT_CONFIG(tooltip)
        action_FaceFill->setText(QCoreApplication::translate("MainWindow", "face fill", nullptr));
#if QT_CONFIG(tooltip)
        action_FaceFill->setToolTip(QCoreApplication::translate("MainWindow", "face fill", nullptr));
#endif // QT_CONFIG(tooltip)
        action_IsometricView->setText(QCoreApplication::translate("MainWindow", "Apply Isometric View", nullptr));
#if QT_CONFIG(tooltip)
        action_IsometricView->setToolTip(QCoreApplication::translate("MainWindow", "Apply Isometric View", nullptr));
#endif // QT_CONFIG(tooltip)
        action_PickCenter->setText(QCoreApplication::translate("MainWindow", "Pick Center", nullptr));
#if QT_CONFIG(tooltip)
        action_PickCenter->setToolTip(QCoreApplication::translate("MainWindow", "Pick Center", nullptr));
#endif // QT_CONFIG(tooltip)
        action_ShowOrientationAxes->setText(QCoreApplication::translate("MainWindow", "show Orientation Axes", nullptr));
#if QT_CONFIG(tooltip)
        action_ShowOrientationAxes->setToolTip(QCoreApplication::translate("MainWindow", "show Orientation Axes", nullptr));
#endif // QT_CONFIG(tooltip)
        action_SaveScreenShot->setText(QCoreApplication::translate("MainWindow", "\344\277\235\345\255\230\346\210\252\345\261\217", nullptr));
        action_ExportScene->setText(QCoreApplication::translate("MainWindow", "\345\257\274\345\205\245\345\234\272\346\231\257", nullptr));
        actionExportAnimatedScene->setText(QCoreApplication::translate("MainWindow", "\345\257\274\345\205\245\345\212\250\347\224\273\345\234\272\346\231\257", nullptr));
        action_SaveExtracts->setText(QCoreApplication::translate("MainWindow", "\344\277\235\345\255\230\346\217\220\345\217\226", nullptr));
        actionGeometry->setText(QCoreApplication::translate("MainWindow", "\344\277\235\345\255\230\345\207\240\344\275\225", nullptr));
        action_SaveAnimation->setText(QCoreApplication::translate("MainWindow", "\344\277\235\345\255\230\345\212\250\347\224\273", nullptr));
        action_Tensor->setText(QCoreApplication::translate("MainWindow", "\345\274\240\351\207\217\345\234\272", nullptr));
        action_FlowField->setText(QCoreApplication::translate("MainWindow", "\346\227\266\345\272\217\346\265\201\345\234\272", nullptr));
        action_ExportAnimation->setText(QCoreApplication::translate("MainWindow", "\345\212\250\347\224\273\350\276\223\345\207\272\345\217\257\350\247\206\345\214\226", nullptr));
        action_RenameWindow->setText(QCoreApplication::translate("MainWindow", "\351\207\215\345\221\275\345\220\215\347\252\227\345\217\243", nullptr));
        action_Settings->setText(QCoreApplication::translate("MainWindow", "\350\256\276\347\275\256", nullptr));
        action_ResetSettings->setText(QCoreApplication::translate("MainWindow", "\345\210\235\345\247\213\345\214\226\350\256\276\347\275\256", nullptr));
        action_ModelEdit->setText(QCoreApplication::translate("MainWindow", "\347\274\226\350\276\221\346\250\241\345\274\217", nullptr));
        action_ModelView->setText(QCoreApplication::translate("MainWindow", "\350\247\202\345\257\237\346\250\241\345\274\217", nullptr));
        action_ModelPick->setText(QCoreApplication::translate("MainWindow", "\347\202\271\351\200\211\346\250\241\345\274\217", nullptr));
        action_ModelCut->setText(QCoreApplication::translate("MainWindow", "\345\210\207\345\211\262\346\250\241\345\274\217", nullptr));
        action_ColorMap->setText(QCoreApplication::translate("MainWindow", "\351\242\234\350\211\262\350\241\250", nullptr));
        action_FullScreen->setText(QCoreApplication::translate("MainWindow", "\345\205\250\345\261\217", nullptr));
        action_1280x720->setText(QCoreApplication::translate("MainWindow", "1280 x 720(HD)", nullptr));
        action_1280x800->setText(QCoreApplication::translate("MainWindow", "1280 x 800(WXGA)", nullptr));
        action_1280x1024->setText(QCoreApplication::translate("MainWindow", "1280 x 1024(SXGA)", nullptr));
        action_1600x900->setText(QCoreApplication::translate("MainWindow", "1600 x 900(HD+)", nullptr));
        action_1920x1080->setText(QCoreApplication::translate("MainWindow", "1920 x 1080(FHD)", nullptr));
        action_3840x2160->setText(QCoreApplication::translate("MainWindow", "3840 x 2160(4K UHD)", nullptr));
        action_CustomView->setText(QCoreApplication::translate("MainWindow", "\350\207\252\345\256\232\344\271\211", nullptr));
        action_FullWindow->setText(QCoreApplication::translate("MainWindow", "\347\252\227\345\217\243\345\205\250\345\261\217", nullptr));
        action_Simplification->setText(QCoreApplication::translate("MainWindow", "\347\275\221\346\240\274\347\256\200\345\214\226", nullptr));
        action_Parameterization->setText(QCoreApplication::translate("MainWindow", "\347\275\221\346\240\274\345\217\202\346\225\260\345\214\226", nullptr));
        action_Subdivision->setText(QCoreApplication::translate("MainWindow", "\347\275\221\346\240\274\347\273\206\345\210\206", nullptr));
        action_Remeshing->setText(QCoreApplication::translate("MainWindow", "\347\275\221\346\240\274\351\207\215\346\236\204", nullptr));
        action_Delaunay->setText(QCoreApplication::translate("MainWindow", "Delaunay\344\270\211\350\247\222\345\214\226", nullptr));
        action_ContactUs->setText(QCoreApplication::translate("MainWindow", "\350\201\224\347\263\273\346\210\221\344\273\254", nullptr));
        action_ChangeBackground->setText(QCoreApplication::translate("MainWindow", "\346\233\264\346\215\242\350\203\214\346\231\257", nullptr));
#if QT_CONFIG(tooltip)
        action_ChangeBackground->setToolTip(QCoreApplication::translate("MainWindow", "\346\233\264\346\215\242\350\203\214\346\231\257", nullptr));
#endif // QT_CONFIG(tooltip)
        action_ResetBackground->setText(QCoreApplication::translate("MainWindow", "\350\203\214\346\231\257\351\207\215\347\275\256", nullptr));
#if QT_CONFIG(tooltip)
        action_ResetBackground->setToolTip(QCoreApplication::translate("MainWindow", "\350\203\214\346\231\257\351\207\215\347\275\256", nullptr));
#endif // QT_CONFIG(tooltip)
        action_StreamLine->setText(QCoreApplication::translate("MainWindow", "StreamLine", nullptr));
#if QT_CONFIG(tooltip)
        action_StreamLine->setToolTip(QCoreApplication::translate("MainWindow", "StreamLine", nullptr));
#endif // QT_CONFIG(tooltip)
        action_Glyph->setText(QCoreApplication::translate("MainWindow", "Glyph", nullptr));
#if QT_CONFIG(tooltip)
        action_Glyph->setToolTip(QCoreApplication::translate("MainWindow", "Glyph", nullptr));
#endif // QT_CONFIG(tooltip)
        action_SearchInfo->setText(QCoreApplication::translate("MainWindow", "\346\237\245\346\211\276\344\277\241\346\201\257", nullptr));
        action_SaveMeshAs->setText(QCoreApplication::translate("MainWindow", "\345\217\246\345\255\230\344\270\272", nullptr));
        action_TmpFile->setText(QString());
        action_SaveVolumemesh->setText(QCoreApplication::translate("MainWindow", "\344\275\223\347\275\221\346\240\274", nullptr));
        action_IsShowColorBar->setText(QCoreApplication::translate("MainWindow", "show/hide colorbar", nullptr));
#if QT_CONFIG(tooltip)
        action_IsShowColorBar->setToolTip(QCoreApplication::translate("MainWindow", "show/hide colorbar", nullptr));
#endif // QT_CONFIG(tooltip)
        action_LaSmoothing->setText(QCoreApplication::translate("MainWindow", "\347\275\221\346\240\274\345\205\211\351\241\272", nullptr));
        action_Test->setText(QCoreApplication::translate("MainWindow", "Test", nullptr));
        action_TetSimplification->setText(QCoreApplication::translate("MainWindow", "\345\233\233\351\235\242\344\275\223\347\256\200\345\214\226", nullptr));
        action_SurfaceTriMeshing->setText(QCoreApplication::translate("MainWindow", "SurfaceTriMeshing", nullptr));
        action_QuadDominant->setText(QCoreApplication::translate("MainWindow", "QuadDominant", nullptr));
        menua->setTitle(QCoreApplication::translate("MainWindow", "\346\226\207\344\273\266", nullptr));
        menu_RecentFiles->setTitle(QCoreApplication::translate("MainWindow", "\346\234\200\350\277\221\346\226\207\344\273\266", nullptr));
        menu_view->setTitle(QCoreApplication::translate("MainWindow", "\345\217\257\350\247\206\345\214\226", nullptr));
        menu_Preview->setTitle(QCoreApplication::translate("MainWindow", "\351\242\204\350\247\210", nullptr));
        menu_meshprocess->setTitle(QCoreApplication::translate("MainWindow", "\347\275\221\346\240\274\345\244\204\347\220\206", nullptr));
        menu_help->setTitle(QCoreApplication::translate("MainWindow", "\345\270\256\345\212\251", nullptr));
        menu->setTitle(QCoreApplication::translate("MainWindow", "\347\274\226\350\276\221", nullptr));
        menua_ChangeEditModel->setTitle(QCoreApplication::translate("MainWindow", "\346\250\241\345\274\217\351\200\211\346\213\251", nullptr));
        toolBar_meshfile->setWindowTitle(QCoreApplication::translate("MainWindow", "toolBar", nullptr));
        toolBar_meshview->setWindowTitle(QCoreApplication::translate("MainWindow", "toolBar_2", nullptr));
        toolBar_meshinfo->setWindowTitle(QCoreApplication::translate("MainWindow", "toolBar_4", nullptr));
        dockWidget_ModelList->setWindowTitle(QCoreApplication::translate("MainWindow", "\346\250\241\345\236\213\345\210\227\350\241\250", nullptr));
        toolBar->setWindowTitle(QCoreApplication::translate("MainWindow", "toolBar", nullptr));
        toolBar_2->setWindowTitle(QCoreApplication::translate("MainWindow", "toolBar_2", nullptr));
        toolBar_3->setWindowTitle(QCoreApplication::translate("MainWindow", "toolBar_3", nullptr));
        toolBar_4->setWindowTitle(QCoreApplication::translate("MainWindow", "toolBar_4", nullptr));
        dockWidget_ScalarField->setWindowTitle(QCoreApplication::translate("MainWindow", "\346\240\207\351\207\217\345\234\272", nullptr));
        dockWidget_VectorField->setWindowTitle(QCoreApplication::translate("MainWindow", "\347\237\242\351\207\217\345\234\272", nullptr));
        dockWidget_FlowField->setWindowTitle(QCoreApplication::translate("MainWindow", "\346\265\201\345\234\272", nullptr));
        dockWidget_TensorField->setWindowTitle(QCoreApplication::translate("MainWindow", "\345\274\240\351\207\217\345\234\272", nullptr));
        dockWidget_SearchInfo->setWindowTitle(QCoreApplication::translate("MainWindow", "\346\237\245\346\211\276\344\277\241\346\201\257", nullptr));
        dockWidget_Animation->setWindowTitle(QCoreApplication::translate("MainWindow", "\345\212\250\347\224\273\346\216\247\344\273\266", nullptr));
        dockWidget_QualityDetection->setWindowTitle(QCoreApplication::translate("MainWindow", "\347\275\221\346\240\274\350\264\250\351\207\217\346\243\200\346\265\213", nullptr));
        dockWidget_EditMode->setWindowTitle(QCoreApplication::translate("MainWindow", "\346\250\241\345\274\217\347\274\226\350\276\221", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_IGAMEQTMAINWINDOW_H
