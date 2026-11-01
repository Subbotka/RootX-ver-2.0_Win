/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.8.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *action;
    QAction *action_6;
    QAction *action_7;
    QAction *copy_action;
    QAction *actionactionDrag;
    QAction *action123;
    QAction *action_11;
    QAction *actionhanddd;
    QAction *selected_action;
    QAction *add_object_action;
    QAction *forward_action;
    QAction *back_action;
    QAction *clear_action;
    QWidget *Widget;
    QHBoxLayout *horizontalLayout;
    QWidget *leftPanel_widget;
    QVBoxLayout *verticalLayout_5;
    QPushButton *pushButton_2;
    QWidget *widget_5;
    QVBoxLayout *verticalLayout_6;
    QWidget *widget_6;
    QVBoxLayout *verticalLayout_7;
    QLabel *title_label;
    QLabel *description_label;
    QWidget *widget_7;
    QVBoxLayout *verticalLayout_8;
    QWidget *imagelabel;
    QWidget *rightPanel_widget;
    QVBoxLayout *verticalLayout;
    QWidget *widget_4;
    QVBoxLayout *verticalLayout_2;
    QWidget *widget_3;
    QHBoxLayout *horizontalLayout_3;
    QPushButton *pushButton_3;
    QWidget *widget_2;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *pushButton;
    QLabel *label;
    QScrollArea *scrollArea;
    QWidget *objectArea_widget;
    QVBoxLayout *verticalLayout_3;
    QWidget *obArea_widget;
    QVBoxLayout *verticalLayout_4;
    QMenuBar *menuBar;
    QMenu *menu;
    QMenu *editor;
    QMenu *menu_3;
    QMenu *menu_4;
    QToolBar *toolBar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->setEnabled(true);
        MainWindow->resize(1680, 1050);
        QSizePolicy sizePolicy(QSizePolicy::Policy::Preferred, QSizePolicy::Policy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(MainWindow->sizePolicy().hasHeightForWidth());
        MainWindow->setSizePolicy(sizePolicy);
        MainWindow->setMaximumSize(QSize(16777215, 16777215));
        MainWindow->setStyleSheet(QString::fromUtf8("QMenuBar {\n"
"    background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1,\n"
"                                      stop:0 lightgray, stop:1 darkgray);\n"
"}\n"
"QMenuBar::item {  \n"
"  background-color: #868789;\n"
"  border: 1px solid #757678;\n"
"  text-align: left;\n"
"  padding: 6px 12px;\n"
"  font-size: 20px;\n"
"  font-weight: bold;\n"
"  color: #FFFFFF;\n"
"}\n"
"\n"
"\n"
"\n"
"\n"
"\n"
"\n"
""));
        action = new QAction(MainWindow);
        action->setObjectName("action");
        action_6 = new QAction(MainWindow);
        action_6->setObjectName("action_6");
        action_7 = new QAction(MainWindow);
        action_7->setObjectName("action_7");
        copy_action = new QAction(MainWindow);
        copy_action->setObjectName("copy_action");
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/source/img/free-icon-task-list.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        copy_action->setIcon(icon);
        copy_action->setMenuRole(QAction::MenuRole::NoRole);
        actionactionDrag = new QAction(MainWindow);
        actionactionDrag->setObjectName("actionactionDrag");
        action123 = new QAction(MainWindow);
        action123->setObjectName("action123");
        action_11 = new QAction(MainWindow);
        action_11->setObjectName("action_11");
        actionhanddd = new QAction(MainWindow);
        actionhanddd->setObjectName("actionhanddd");
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/source/img/hand.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        icon1.addFile(QString::fromUtf8(":/new/prefix1/app_thing/handdd.png"), QSize(), QIcon::Mode::Normal, QIcon::State::On);
        actionhanddd->setIcon(icon1);
        actionhanddd->setMenuRole(QAction::MenuRole::NoRole);
        selected_action = new QAction(MainWindow);
        selected_action->setObjectName("selected_action");
        selected_action->setMenuRole(QAction::MenuRole::NoRole);
        add_object_action = new QAction(MainWindow);
        add_object_action->setObjectName("add_object_action");
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/source/img/add.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        add_object_action->setIcon(icon2);
        add_object_action->setMenuRole(QAction::MenuRole::NoRole);
        forward_action = new QAction(MainWindow);
        forward_action->setObjectName("forward_action");
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/source/img/forward.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        forward_action->setIcon(icon3);
        forward_action->setMenuRole(QAction::MenuRole::NoRole);
        back_action = new QAction(MainWindow);
        back_action->setObjectName("back_action");
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/source/img/back.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        back_action->setIcon(icon4);
        back_action->setMenuRole(QAction::MenuRole::NoRole);
        clear_action = new QAction(MainWindow);
        clear_action->setObjectName("clear_action");
        QIcon icon5;
        icon5.addFile(QString::fromUtf8(":/source/img/clear.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        clear_action->setIcon(icon5);
        clear_action->setMenuRole(QAction::MenuRole::NoRole);
        Widget = new QWidget(MainWindow);
        Widget->setObjectName("Widget");
        QSizePolicy sizePolicy1(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Expanding);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(Widget->sizePolicy().hasHeightForWidth());
        Widget->setSizePolicy(sizePolicy1);
        Widget->setMaximumSize(QSize(1000000, 16777215));
        Widget->setAutoFillBackground(true);
        horizontalLayout = new QHBoxLayout(Widget);
        horizontalLayout->setSpacing(6);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(0, 6, 0, 0);
        leftPanel_widget = new QWidget(Widget);
        leftPanel_widget->setObjectName("leftPanel_widget");
        leftPanel_widget->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 250, 237);"));
        verticalLayout_5 = new QVBoxLayout(leftPanel_widget);
        verticalLayout_5->setObjectName("verticalLayout_5");
        pushButton_2 = new QPushButton(leftPanel_widget);
        pushButton_2->setObjectName("pushButton_2");
        pushButton_2->setStyleSheet(QString::fromUtf8("border:none;"));
        QIcon icon6;
        icon6.addFile(QString::fromUtf8(":/source/img/right.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pushButton_2->setIcon(icon6);
        pushButton_2->setIconSize(QSize(24, 24));

        verticalLayout_5->addWidget(pushButton_2, 0, Qt::AlignmentFlag::AlignRight);

        widget_5 = new QWidget(leftPanel_widget);
        widget_5->setObjectName("widget_5");
        verticalLayout_6 = new QVBoxLayout(widget_5);
        verticalLayout_6->setObjectName("verticalLayout_6");
        verticalLayout_6->setContentsMargins(3, 3, 3, 3);
        widget_6 = new QWidget(widget_5);
        widget_6->setObjectName("widget_6");
        sizePolicy1.setHeightForWidth(widget_6->sizePolicy().hasHeightForWidth());
        widget_6->setSizePolicy(sizePolicy1);
        widget_6->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 245, 204);"));
        verticalLayout_7 = new QVBoxLayout(widget_6);
        verticalLayout_7->setSpacing(0);
        verticalLayout_7->setObjectName("verticalLayout_7");
        verticalLayout_7->setSizeConstraint(QLayout::SizeConstraint::SetDefaultConstraint);
        title_label = new QLabel(widget_6);
        title_label->setObjectName("title_label");
        QSizePolicy sizePolicy2(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Fixed);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(title_label->sizePolicy().hasHeightForWidth());
        title_label->setSizePolicy(sizePolicy2);
        QFont font;
        font.setPointSize(20);
        font.setBold(false);
        title_label->setFont(font);

        verticalLayout_7->addWidget(title_label, 0, Qt::AlignmentFlag::AlignVCenter);

        description_label = new QLabel(widget_6);
        description_label->setObjectName("description_label");
        sizePolicy2.setHeightForWidth(description_label->sizePolicy().hasHeightForWidth());
        description_label->setSizePolicy(sizePolicy2);
        QFont font1;
        font1.setPointSize(13);
        font1.setBold(false);
        description_label->setFont(font1);

        verticalLayout_7->addWidget(description_label, 0, Qt::AlignmentFlag::AlignVCenter);


        verticalLayout_6->addWidget(widget_6, 0, Qt::AlignmentFlag::AlignVCenter);

        widget_7 = new QWidget(widget_5);
        widget_7->setObjectName("widget_7");
        verticalLayout_8 = new QVBoxLayout(widget_7);
        verticalLayout_8->setObjectName("verticalLayout_8");

        verticalLayout_6->addWidget(widget_7);


        verticalLayout_5->addWidget(widget_5);


        horizontalLayout->addWidget(leftPanel_widget);

        imagelabel = new QWidget(Widget);
        imagelabel->setObjectName("imagelabel");
        sizePolicy1.setHeightForWidth(imagelabel->sizePolicy().hasHeightForWidth());
        imagelabel->setSizePolicy(sizePolicy1);
        imagelabel->setMinimumSize(QSize(450, 250));
        imagelabel->setMaximumSize(QSize(16777215, 16777215));
        imagelabel->setStyleSheet(QString::fromUtf8("background-color: #FFFAED;"));

        horizontalLayout->addWidget(imagelabel);

        rightPanel_widget = new QWidget(Widget);
        rightPanel_widget->setObjectName("rightPanel_widget");
        sizePolicy1.setHeightForWidth(rightPanel_widget->sizePolicy().hasHeightForWidth());
        rightPanel_widget->setSizePolicy(sizePolicy1);
        rightPanel_widget->setMinimumSize(QSize(0, 0));
        rightPanel_widget->setLayoutDirection(Qt::LayoutDirection::RightToLeft);
        rightPanel_widget->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 250, 237)"));
        verticalLayout = new QVBoxLayout(rightPanel_widget);
        verticalLayout->setSpacing(0);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setSizeConstraint(QLayout::SizeConstraint::SetDefaultConstraint);
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        widget_4 = new QWidget(rightPanel_widget);
        widget_4->setObjectName("widget_4");
        widget_4->setLayoutDirection(Qt::LayoutDirection::RightToLeft);
        widget_4->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 245, 204);"));
        verticalLayout_2 = new QVBoxLayout(widget_4);
        verticalLayout_2->setSpacing(0);
        verticalLayout_2->setObjectName("verticalLayout_2");
        verticalLayout_2->setContentsMargins(0, 0, 0, 0);
        widget_3 = new QWidget(widget_4);
        widget_3->setObjectName("widget_3");
        QSizePolicy sizePolicy3(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Expanding);
        sizePolicy3.setHorizontalStretch(0);
        sizePolicy3.setVerticalStretch(50);
        sizePolicy3.setHeightForWidth(widget_3->sizePolicy().hasHeightForWidth());
        widget_3->setSizePolicy(sizePolicy3);
        widget_3->setMaximumSize(QSize(16777215, 1000000));
        widget_3->setLayoutDirection(Qt::LayoutDirection::RightToLeft);
        horizontalLayout_3 = new QHBoxLayout(widget_3);
        horizontalLayout_3->setSpacing(0);
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        horizontalLayout_3->setContentsMargins(0, 0, 0, 0);
        pushButton_3 = new QPushButton(widget_3);
        pushButton_3->setObjectName("pushButton_3");
        pushButton_3->setLayoutDirection(Qt::LayoutDirection::LeftToRight);
        pushButton_3->setStyleSheet(QString::fromUtf8("border: none;"));
        QIcon icon7;
        icon7.addFile(QString::fromUtf8(":/source/img/left.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pushButton_3->setIcon(icon7);
        pushButton_3->setIconSize(QSize(24, 24));

        horizontalLayout_3->addWidget(pushButton_3, 0, Qt::AlignmentFlag::AlignLeft|Qt::AlignmentFlag::AlignVCenter);


        verticalLayout_2->addWidget(widget_3);

        widget_2 = new QWidget(widget_4);
        widget_2->setObjectName("widget_2");
        sizePolicy1.setHeightForWidth(widget_2->sizePolicy().hasHeightForWidth());
        widget_2->setSizePolicy(sizePolicy1);
        widget_2->setMinimumSize(QSize(250, 0));
        widget_2->setMaximumSize(QSize(16777215, 16777215));
        widget_2->setLayoutDirection(Qt::LayoutDirection::RightToLeft);
        widget_2->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 245, 204)"));
        horizontalLayout_2 = new QHBoxLayout(widget_2);
        horizontalLayout_2->setSpacing(3);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        horizontalLayout_2->setContentsMargins(-1, -1, 0, -1);
        pushButton = new QPushButton(widget_2);
        pushButton->setObjectName("pushButton");
        sizePolicy1.setHeightForWidth(pushButton->sizePolicy().hasHeightForWidth());
        pushButton->setSizePolicy(sizePolicy1);
        pushButton->setMaximumSize(QSize(32, 32));
        pushButton->setStyleSheet(QString::fromUtf8("border-radius: 2px;"));
        QIcon icon8;
        icon8.addFile(QString::fromUtf8(":/source/img/plus.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        pushButton->setIcon(icon8);
        pushButton->setIconSize(QSize(32, 32));

        horizontalLayout_2->addWidget(pushButton);

        label = new QLabel(widget_2);
        label->setObjectName("label");
        sizePolicy1.setHeightForWidth(label->sizePolicy().hasHeightForWidth());
        label->setSizePolicy(sizePolicy1);
        label->setStyleSheet(QString::fromUtf8("color:black;\n"
"font:/font/app_thing/arialmt.ttf"));

        horizontalLayout_2->addWidget(label);


        verticalLayout_2->addWidget(widget_2);

        verticalLayout_2->setStretch(0, 3);
        verticalLayout_2->setStretch(1, 3);

        verticalLayout->addWidget(widget_4);

        scrollArea = new QScrollArea(rightPanel_widget);
        scrollArea->setObjectName("scrollArea");
        scrollArea->setWidgetResizable(true);
        objectArea_widget = new QWidget();
        objectArea_widget->setObjectName("objectArea_widget");
        objectArea_widget->setGeometry(QRect(0, 0, 248, 862));
        verticalLayout_3 = new QVBoxLayout(objectArea_widget);
        verticalLayout_3->setSpacing(3);
        verticalLayout_3->setObjectName("verticalLayout_3");
        verticalLayout_3->setContentsMargins(0, 0, 0, 0);
        obArea_widget = new QWidget(objectArea_widget);
        obArea_widget->setObjectName("obArea_widget");
        obArea_widget->setStyleSheet(QString::fromUtf8("background-color: #FFFAED;"));
        verticalLayout_4 = new QVBoxLayout(obArea_widget);
        verticalLayout_4->setSpacing(3);
        verticalLayout_4->setObjectName("verticalLayout_4");
        verticalLayout_4->setContentsMargins(3, 3, 3, 3);

        verticalLayout_3->addWidget(obArea_widget, 0, Qt::AlignmentFlag::AlignTop);

        scrollArea->setWidget(objectArea_widget);

        verticalLayout->addWidget(scrollArea);

        verticalLayout->setStretch(1, 15);

        horizontalLayout->addWidget(rightPanel_widget);

        horizontalLayout->setStretch(0, 1);
        horizontalLayout->setStretch(1, 3);
        MainWindow->setCentralWidget(Widget);
        menuBar = new QMenuBar(MainWindow);
        menuBar->setObjectName("menuBar");
        menuBar->setGeometry(QRect(0, 0, 1680, 42));
        menuBar->setStyleSheet(QString::fromUtf8("padding:5px;"));
        menu = new QMenu(menuBar);
        menu->setObjectName("menu");
        menu->setToolTipsVisible(false);
        editor = new QMenu(menuBar);
        editor->setObjectName("editor");
        editor->setStyleSheet(QString::fromUtf8("background-color: rgb(254,255,219);"));
        menu_3 = new QMenu(menuBar);
        menu_3->setObjectName("menu_3");
        menu_3->setStyleSheet(QString::fromUtf8("background-color: rgb(254,255,219);"));
        menu_4 = new QMenu(menuBar);
        menu_4->setObjectName("menu_4");
        menu_4->setStyleSheet(QString::fromUtf8("background-color: rgb(254,255,219);"));
        MainWindow->setMenuBar(menuBar);
        toolBar = new QToolBar(MainWindow);
        toolBar->setObjectName("toolBar");
        QSizePolicy sizePolicy4(QSizePolicy::Policy::Preferred, QSizePolicy::Policy::Fixed);
        sizePolicy4.setHorizontalStretch(0);
        sizePolicy4.setVerticalStretch(0);
        sizePolicy4.setHeightForWidth(toolBar->sizePolicy().hasHeightForWidth());
        toolBar->setSizePolicy(sizePolicy4);
        toolBar->setMinimumSize(QSize(0, 64));
        toolBar->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 245, 204);"));
        toolBar->setMovable(true);
        toolBar->setAllowedAreas(Qt::ToolBarArea::NoToolBarArea);
        MainWindow->addToolBar(Qt::ToolBarArea::TopToolBarArea, toolBar);

        menuBar->addAction(menu->menuAction());
        menuBar->addAction(editor->menuAction());
        menuBar->addAction(menu_3->menuAction());
        menuBar->addAction(menu_4->menuAction());
        menu_3->addAction(action_6);
        menu_3->addAction(action_7);
        menu_4->addAction(action_11);
        toolBar->addAction(copy_action);
        toolBar->addAction(back_action);
        toolBar->addAction(forward_action);
        toolBar->addAction(selected_action);
        toolBar->addSeparator();
        toolBar->addAction(clear_action);
        toolBar->addAction(add_object_action);
        toolBar->addAction(actionhanddd);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "RootX v. 1.2.110", nullptr));
        action->setText(QCoreApplication::translate("MainWindow", "\320\241\320\276\320\267\320\264\320\260\321\202\321\214 \320\275\320\276\320\262\321\213\320\271", nullptr));
        action_6->setText(QCoreApplication::translate("MainWindow", "\320\236 \320\277\321\200\320\276\320\263\321\200\320\260\320\274\320\274\320\265", nullptr));
        action_7->setText(QCoreApplication::translate("MainWindow", "\320\241\320\277\321\200\320\260\320\262\320\272\320\260", nullptr));
        copy_action->setText(QCoreApplication::translate("MainWindow", "te", nullptr));
#if QT_CONFIG(tooltip)
        copy_action->setToolTip(QCoreApplication::translate("MainWindow", "\320\232\320\276\320\277\320\270\321\200\320\276\320\262\320\260\321\202\321\214", nullptr));
#endif // QT_CONFIG(tooltip)
        actionactionDrag->setText(QCoreApplication::translate("MainWindow", "actionDrag", nullptr));
        action123->setText(QCoreApplication::translate("MainWindow", "123", nullptr));
        action_11->setText(QCoreApplication::translate("MainWindow", "\320\237\320\276\320\272\320\260\320\267\320\260\321\202\321\214 \320\277\321\200\320\260\320\262\321\203\321\216 \320\261\320\276\320\272\320\260\320\262\321\203\321\216 \320\277\320\260\320\275\320\265\320\273\321\214", nullptr));
        actionhanddd->setText(QCoreApplication::translate("MainWindow", "handdd", nullptr));
#if QT_CONFIG(tooltip)
        actionhanddd->setToolTip(QCoreApplication::translate("MainWindow", "<html><head/><body><p>ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
        selected_action->setText(QCoreApplication::translate("MainWindow", "\320\222\321\213\320\261\321\200\320\260\320\275\320\276: ", nullptr));
        add_object_action->setText(QCoreApplication::translate("MainWindow", "+", nullptr));
        forward_action->setText(QCoreApplication::translate("MainWindow", "forward", nullptr));
#if QT_CONFIG(tooltip)
        forward_action->setToolTip(QCoreApplication::translate("MainWindow", "\320\243\320\277\320\276\321\200\321\217\320\264\320\276\321\207\320\270\321\202\321\214 \320\262\320\277\320\265\321\200\320\265\320\264", nullptr));
#endif // QT_CONFIG(tooltip)
        back_action->setText(QCoreApplication::translate("MainWindow", "back", nullptr));
#if QT_CONFIG(tooltip)
        back_action->setToolTip(QCoreApplication::translate("MainWindow", "\320\243\320\277\320\276\321\200\321\217\320\264\320\276\321\207\320\270\321\202\321\214 \320\275\320\260\320\267\320\260\320\264", nullptr));
#endif // QT_CONFIG(tooltip)
        clear_action->setText(QCoreApplication::translate("MainWindow", "t", nullptr));
#if QT_CONFIG(tooltip)
        clear_action->setToolTip(QCoreApplication::translate("MainWindow", "\320\236\321\207\320\270\321\201\321\202\320\270\321\202\321\214 \320\277\320\276\320\273\320\265", nullptr));
#endif // QT_CONFIG(tooltip)
        pushButton_2->setText(QString());
        title_label->setText(QCoreApplication::translate("MainWindow", "\320\236\320\261\321\212\320\265\320\272\321\202\321\213", nullptr));
        description_label->setText(QCoreApplication::translate("MainWindow", "\320\235\320\260\320\261\320\276\321\200 \321\215\320\273\320\265\320\274\320\265\320\275\321\202\320\276\320\262", nullptr));
#if QT_CONFIG(tooltip)
        pushButton_3->setToolTip(QCoreApplication::translate("MainWindow", "CloseWindow", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(statustip)
        pushButton_3->setStatusTip(QString());
#endif // QT_CONFIG(statustip)
#if QT_CONFIG(accessibility)
        pushButton_3->setAccessibleDescription(QString());
#endif // QT_CONFIG(accessibility)
        pushButton_3->setText(QString());
        pushButton->setText(QString());
        label->setText(QCoreApplication::translate("MainWindow", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214 \320\276\320\261\321\212\320\265\320\272\321\202", nullptr));
        menu->setTitle(QCoreApplication::translate("MainWindow", "\320\223\320\273\320\260\320\262\320\275\320\260\321\217 ", nullptr));
        editor->setTitle(QCoreApplication::translate("MainWindow", "\320\240\320\265\320\264\320\260\320\272\321\202\320\276\321\200", nullptr));
        menu_3->setTitle(QCoreApplication::translate("MainWindow", "\320\241\320\277\321\200\320\260\320\262\320\272\320\260", nullptr));
        menu_4->setTitle(QCoreApplication::translate("MainWindow", "\320\222\320\270\320\264", nullptr));
        toolBar->setWindowTitle(QCoreApplication::translate("MainWindow", "toolBar", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
