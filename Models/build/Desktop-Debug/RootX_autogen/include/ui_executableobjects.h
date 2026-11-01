/********************************************************************************
** Form generated from reading UI file 'executableobjects.ui'
**
** Created by: Qt User Interface Compiler version 6.8.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_EXECUTABLEOBJECTS_H
#define UI_EXECUTABLEOBJECTS_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ExecutableObjects
{
public:
    QVBoxLayout *verticalLayout;
    QWidget *widget;
    QVBoxLayout *verticalLayout_2;
    QWidget *topPanel_widget;
    QHBoxLayout *horizontalLayout;
    QLabel *title_label;
    QPushButton *close_button;
    QTabWidget *tabWidget;
    QWidget *tab;
    QWidget *tab_2;
    QHBoxLayout *horizontalLayout_2;
    QWidget *widget_2;
    QVBoxLayout *verticalLayout_4;
    QWidget *widget_6;
    QVBoxLayout *verticalLayout_5;
    QLabel *name_label;
    QWidget *widget_7;
    QHBoxLayout *horizontalLayout_3;
    QPushButton *app_button;
    QPushButton *update_button;
    QWidget *widget_3;
    QVBoxLayout *verticalLayout_3;
    QWidget *widget_5;
    QWidget *widget_4;

    void setupUi(QWidget *ExecutableObjects)
    {
        if (ExecutableObjects->objectName().isEmpty())
            ExecutableObjects->setObjectName("ExecutableObjects");
        ExecutableObjects->resize(850, 650);
        ExecutableObjects->setMouseTracking(true);
        ExecutableObjects->setTabletTracking(true);
        verticalLayout = new QVBoxLayout(ExecutableObjects);
        verticalLayout->setSpacing(0);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        widget = new QWidget(ExecutableObjects);
        widget->setObjectName("widget");
        widget->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255)"));
        verticalLayout_2 = new QVBoxLayout(widget);
        verticalLayout_2->setObjectName("verticalLayout_2");
        topPanel_widget = new QWidget(widget);
        topPanel_widget->setObjectName("topPanel_widget");
        topPanel_widget->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);"));
        horizontalLayout = new QHBoxLayout(topPanel_widget);
        horizontalLayout->setObjectName("horizontalLayout");
        title_label = new QLabel(topPanel_widget);
        title_label->setObjectName("title_label");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Preferred, QSizePolicy::Policy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(title_label->sizePolicy().hasHeightForWidth());
        title_label->setSizePolicy(sizePolicy);

        horizontalLayout->addWidget(title_label);

        close_button = new QPushButton(topPanel_widget);
        close_button->setObjectName("close_button");
        close_button->setStyleSheet(QString::fromUtf8("border-radius:2px\n"
""));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/source/img/close.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        close_button->setIcon(icon);

        horizontalLayout->addWidget(close_button);

        horizontalLayout->setStretch(0, 5);

        verticalLayout_2->addWidget(topPanel_widget);

        tabWidget = new QTabWidget(widget);
        tabWidget->setObjectName("tabWidget");
        tabWidget->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);"));
        tab = new QWidget();
        tab->setObjectName("tab");
        tab->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);"));
        tabWidget->addTab(tab, QString());
        tab_2 = new QWidget();
        tab_2->setObjectName("tab_2");
        tab_2->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);"));
        horizontalLayout_2 = new QHBoxLayout(tab_2);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        widget_2 = new QWidget(tab_2);
        widget_2->setObjectName("widget_2");
        QSizePolicy sizePolicy1(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Expanding);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(widget_2->sizePolicy().hasHeightForWidth());
        widget_2->setSizePolicy(sizePolicy1);
        widget_2->setMaximumSize(QSize(16777215, 1000));
        widget_2->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);"));
        verticalLayout_4 = new QVBoxLayout(widget_2);
        verticalLayout_4->setObjectName("verticalLayout_4");
        widget_6 = new QWidget(widget_2);
        widget_6->setObjectName("widget_6");
        sizePolicy1.setHeightForWidth(widget_6->sizePolicy().hasHeightForWidth());
        widget_6->setSizePolicy(sizePolicy1);
        widget_6->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);"));
        verticalLayout_5 = new QVBoxLayout(widget_6);
        verticalLayout_5->setObjectName("verticalLayout_5");
        name_label = new QLabel(widget_6);
        name_label->setObjectName("name_label");
        name_label->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);"));

        verticalLayout_5->addWidget(name_label, 0, Qt::AlignmentFlag::AlignTop);


        verticalLayout_4->addWidget(widget_6, 0, Qt::AlignmentFlag::AlignTop);

        widget_7 = new QWidget(widget_2);
        widget_7->setObjectName("widget_7");
        horizontalLayout_3 = new QHBoxLayout(widget_7);
        horizontalLayout_3->setSpacing(3);
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        horizontalLayout_3->setContentsMargins(0, 0, 0, 0);
        app_button = new QPushButton(widget_7);
        app_button->setObjectName("app_button");
        sizePolicy1.setHeightForWidth(app_button->sizePolicy().hasHeightForWidth());
        app_button->setSizePolicy(sizePolicy1);
        app_button->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);"));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/new/prefix1/app_thing/plus.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        app_button->setIcon(icon1);
        app_button->setIconSize(QSize(32, 32));

        horizontalLayout_3->addWidget(app_button);

        update_button = new QPushButton(widget_7);
        update_button->setObjectName("update_button");
        sizePolicy1.setHeightForWidth(update_button->sizePolicy().hasHeightForWidth());
        update_button->setSizePolicy(sizePolicy1);
        update_button->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);"));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/new/prefix1/app_thing/update.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        update_button->setIcon(icon2);
        update_button->setIconSize(QSize(25, 25));

        horizontalLayout_3->addWidget(update_button);

        horizontalLayout_3->setStretch(0, 1);

        verticalLayout_4->addWidget(widget_7);

        verticalLayout_4->setStretch(0, 1);

        horizontalLayout_2->addWidget(widget_2);

        widget_3 = new QWidget(tab_2);
        widget_3->setObjectName("widget_3");
        widget_3->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);"));
        verticalLayout_3 = new QVBoxLayout(widget_3);
        verticalLayout_3->setObjectName("verticalLayout_3");
        widget_5 = new QWidget(widget_3);
        widget_5->setObjectName("widget_5");
        QSizePolicy sizePolicy2(QSizePolicy::Policy::Preferred, QSizePolicy::Policy::Minimum);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(widget_5->sizePolicy().hasHeightForWidth());
        widget_5->setSizePolicy(sizePolicy2);
        widget_5->setStyleSheet(QString::fromUtf8("border: 1px solid black; background-color: rgb(255, 255, 255)"));

        verticalLayout_3->addWidget(widget_5);

        widget_4 = new QWidget(widget_3);
        widget_4->setObjectName("widget_4");
        sizePolicy2.setHeightForWidth(widget_4->sizePolicy().hasHeightForWidth());
        widget_4->setSizePolicy(sizePolicy2);
        widget_4->setAutoFillBackground(false);
        widget_4->setStyleSheet(QString::fromUtf8(""));

        verticalLayout_3->addWidget(widget_4);


        horizontalLayout_2->addWidget(widget_3);

        horizontalLayout_2->setStretch(0, 1);
        horizontalLayout_2->setStretch(1, 2);
        tabWidget->addTab(tab_2, QString());

        verticalLayout_2->addWidget(tabWidget);


        verticalLayout->addWidget(widget);


        retranslateUi(ExecutableObjects);

        tabWidget->setCurrentIndex(1);


        QMetaObject::connectSlotsByName(ExecutableObjects);
    } // setupUi

    void retranslateUi(QWidget *ExecutableObjects)
    {
        ExecutableObjects->setWindowTitle(QCoreApplication::translate("ExecutableObjects", "Form", nullptr));
        title_label->setText(QCoreApplication::translate("ExecutableObjects", "TextLabel", nullptr));
        close_button->setText(QString());
        tabWidget->setTabText(tabWidget->indexOf(tab), QCoreApplication::translate("ExecutableObjects", "Canvas", nullptr));
        name_label->setText(QCoreApplication::translate("ExecutableObjects", "dir_label", nullptr));
        app_button->setText(QString());
        update_button->setText(QString());
        tabWidget->setTabText(tabWidget->indexOf(tab_2), QCoreApplication::translate("ExecutableObjects", "Browser", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ExecutableObjects: public Ui_ExecutableObjects {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_EXECUTABLEOBJECTS_H
