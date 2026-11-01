/********************************************************************************
** Form generated from reading UI file 'basemenu.ui'
**
** Created by: Qt User Interface Compiler version 6.8.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_BASEMENU_H
#define UI_BASEMENU_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_BaseMenu
{
public:
    QHBoxLayout *horizontalLayout;
    QWidget *main;
    QHBoxLayout *horizontalLayout_2;
    QWidget *leftwidget;
    QVBoxLayout *verticalLayout_5;
    QWidget *widget;
    QVBoxLayout *verticalLayout_3;
    QLabel *label_2;
    QSpacerItem *verticalSpacer_3;
    QFrame *line_2;
    QVBoxLayout *verticalLayout_4;
    QPushButton *pushButton_7;
    QPushButton *pushButton_8;
    QFrame *line_3;
    QVBoxLayout *verticalLayout_6;
    QLabel *label_3;
    QVBoxLayout *verticalLayout_7;
    QPushButton *pushButton_9;
    QSpacerItem *verticalSpacer_5;
    QPushButton *pushButton_10;
    QSpacerItem *verticalSpacer_4;
    QPushButton *pushButton_11;
    QFrame *line;
    QSpacerItem *verticalSpacer_2;
    QWidget *fillwidget;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout_3;
    QPushButton *pushButton_2;
    QPushButton *pushButton;
    QHBoxLayout *horizontalLayout_4;
    QPushButton *pushButton_3;
    QWidget *widget_4;
    QVBoxLayout *verticalLayout;
    QLabel *label;
    QPushButton *pushButton_4;
    QPushButton *pushButton_6;
    QPushButton *pushButton_5;
    QSpacerItem *verticalSpacer;

    void setupUi(QWidget *BaseMenu)
    {
        if (BaseMenu->objectName().isEmpty())
            BaseMenu->setObjectName("BaseMenu");
        BaseMenu->resize(1680, 1050);
        horizontalLayout = new QHBoxLayout(BaseMenu);
        horizontalLayout->setSpacing(0);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        main = new QWidget(BaseMenu);
        main->setObjectName("main");
        main->setStyleSheet(QString::fromUtf8("background-color:#FFFAED;"));
        horizontalLayout_2 = new QHBoxLayout(main);
        horizontalLayout_2->setSpacing(3);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
        leftwidget = new QWidget(main);
        leftwidget->setObjectName("leftwidget");
        leftwidget->setStyleSheet(QString::fromUtf8("QWidget#leftwidget {\n"
"\n"
"  border: 1px solid #757678;\n"
"  border-radius: 6px;\n"
"}\n"
""));
        verticalLayout_5 = new QVBoxLayout(leftwidget);
        verticalLayout_5->setObjectName("verticalLayout_5");
        widget = new QWidget(leftwidget);
        widget->setObjectName("widget");
        widget->setStyleSheet(QString::fromUtf8("background-color:#FFF1B4"));
        verticalLayout_3 = new QVBoxLayout(widget);
        verticalLayout_3->setObjectName("verticalLayout_3");
        label_2 = new QLabel(widget);
        label_2->setObjectName("label_2");
        label_2->setStyleSheet(QString::fromUtf8("background-color: transparent; border: none;\n"
"  font-size: 45px;\n"
"  font-weight: bold;\n"
"  color: #FFFFFF;"));
        label_2->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout_3->addWidget(label_2);


        verticalLayout_5->addWidget(widget);

        verticalSpacer_3 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_5->addItem(verticalSpacer_3);

        line_2 = new QFrame(leftwidget);
        line_2->setObjectName("line_2");
        line_2->setFrameShape(QFrame::Shape::HLine);
        line_2->setFrameShadow(QFrame::Shadow::Sunken);

        verticalLayout_5->addWidget(line_2);

        verticalLayout_4 = new QVBoxLayout();
        verticalLayout_4->setObjectName("verticalLayout_4");
        pushButton_7 = new QPushButton(leftwidget);
        pushButton_7->setObjectName("pushButton_7");
        pushButton_7->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"  background-color: #868789;\n"
"  border: 1px solid #757678;\n"
"  border-radius: 4px;\n"
"  text-align: left;\n"
"  padding: 6px 12px;\n"
"  font-size: 20px;\n"
"  color: #FFFFFF;\n"
"}\n"
"QPushButton:hover {\n"
"  background-color: #757678;\n"
"}\n"
"QPushButton:pressed {\n"
"  background-color: #636466;\n"
"}\n"
""));

        verticalLayout_4->addWidget(pushButton_7);

        pushButton_8 = new QPushButton(leftwidget);
        pushButton_8->setObjectName("pushButton_8");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(pushButton_8->sizePolicy().hasHeightForWidth());
        pushButton_8->setSizePolicy(sizePolicy);
        pushButton_8->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"  background-color: #868789;\n"
"  border: 1px solid #757678;\n"
"  border-radius: 4px;\n"
"  text-align: left;\n"
"  padding: 6px 12px;\n"
"  font-size: 20px;\n"
"  color: #FFFFFF;\n"
"}\n"
"QPushButton:hover {\n"
"  background-color: #757678;\n"
"}\n"
"QPushButton:pressed {\n"
"  background-color: #636466;\n"
"}\n"
""));

        verticalLayout_4->addWidget(pushButton_8, 0, Qt::AlignmentFlag::AlignTop);


        verticalLayout_5->addLayout(verticalLayout_4);

        line_3 = new QFrame(leftwidget);
        line_3->setObjectName("line_3");
        line_3->setFrameShape(QFrame::Shape::HLine);
        line_3->setFrameShadow(QFrame::Shadow::Sunken);

        verticalLayout_5->addWidget(line_3);

        verticalLayout_6 = new QVBoxLayout();
        verticalLayout_6->setObjectName("verticalLayout_6");
        label_3 = new QLabel(leftwidget);
        label_3->setObjectName("label_3");
        QSizePolicy sizePolicy1(QSizePolicy::Policy::Preferred, QSizePolicy::Policy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(label_3->sizePolicy().hasHeightForWidth());
        label_3->setSizePolicy(sizePolicy1);
        label_3->setStyleSheet(QString::fromUtf8("background-color:#FFF1B4; border: none;\n"
"font-size: 25px;\n"
"font-weight: bold;\n"
"color: white;"));

        verticalLayout_6->addWidget(label_3);

        verticalLayout_7 = new QVBoxLayout();
        verticalLayout_7->setSpacing(3);
        verticalLayout_7->setObjectName("verticalLayout_7");
        verticalLayout_7->setContentsMargins(25, -1, -1, -1);
        pushButton_9 = new QPushButton(leftwidget);
        pushButton_9->setObjectName("pushButton_9");
        QSizePolicy sizePolicy2(QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Preferred);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(pushButton_9->sizePolicy().hasHeightForWidth());
        pushButton_9->setSizePolicy(sizePolicy2);
        pushButton_9->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"  background-color: #868789;\n"
"  border: 1px solid #757678;\n"
"  border-radius: 4px;\n"
"  text-align: left;\n"
"  padding: 6px 12px;\n"
"  font-size: 20px;\n"
"  color: #FFFFFF;\n"
"}\n"
"QPushButton:hover {\n"
"  background-color: #757678;\n"
"}\n"
"QPushButton:pressed {\n"
"  background-color: #636466;\n"
"}\n"
""));

        verticalLayout_7->addWidget(pushButton_9, 0, Qt::AlignmentFlag::AlignTop);

        verticalSpacer_5 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_7->addItem(verticalSpacer_5);

        pushButton_10 = new QPushButton(leftwidget);
        pushButton_10->setObjectName("pushButton_10");
        sizePolicy2.setHeightForWidth(pushButton_10->sizePolicy().hasHeightForWidth());
        pushButton_10->setSizePolicy(sizePolicy2);
        pushButton_10->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"  background-color: #868789;\n"
"  border: 1px solid #757678;\n"
"  border-radius: 4px;\n"
"  text-align: left;\n"
"  padding: 6px 12px;\n"
"  font-size: 20px;\n"
"  color: #FFFFFF;\n"
"}\n"
"QPushButton:hover {\n"
"  background-color: #757678;\n"
"}\n"
"QPushButton:pressed {\n"
"  background-color: #636466;\n"
"}\n"
""));

        verticalLayout_7->addWidget(pushButton_10, 0, Qt::AlignmentFlag::AlignTop);

        verticalSpacer_4 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_7->addItem(verticalSpacer_4);

        verticalLayout_7->setStretch(0, 1);
        verticalLayout_7->setStretch(1, 1);
        verticalLayout_7->setStretch(2, 1);
        verticalLayout_7->setStretch(3, 10);

        verticalLayout_6->addLayout(verticalLayout_7);


        verticalLayout_5->addLayout(verticalLayout_6);

        pushButton_11 = new QPushButton(leftwidget);
        pushButton_11->setObjectName("pushButton_11");
        pushButton_11->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"  background-color: #868789;\n"
"  border: 1px solid #757678;\n"
"  border-radius: 4px;\n"
"  text-align: left;\n"
"  padding: 6px 12px;\n"
"  font-size: 20px;\n"
"  color: #FFFFFF;\n"
"}\n"
"QPushButton:hover {\n"
"  background-color: #757678;\n"
"}\n"
"QPushButton:pressed {\n"
"  background-color: #636466;\n"
"}\n"
""));

        verticalLayout_5->addWidget(pushButton_11);

        line = new QFrame(leftwidget);
        line->setObjectName("line");
        line->setFrameShape(QFrame::Shape::HLine);
        line->setFrameShadow(QFrame::Shadow::Sunken);

        verticalLayout_5->addWidget(line);

        verticalSpacer_2 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_5->addItem(verticalSpacer_2);

        verticalLayout_5->setStretch(0, 1);
        verticalLayout_5->setStretch(1, 1);
        verticalLayout_5->setStretch(3, 3);
        verticalLayout_5->setStretch(5, 3);
        verticalLayout_5->setStretch(6, 8);
        verticalLayout_5->setStretch(8, 9);

        horizontalLayout_2->addWidget(leftwidget);

        fillwidget = new QWidget(main);
        fillwidget->setObjectName("fillwidget");
        verticalLayout_2 = new QVBoxLayout(fillwidget);
        verticalLayout_2->setSpacing(3);
        verticalLayout_2->setObjectName("verticalLayout_2");
        verticalLayout_2->setContentsMargins(30, 40, 30, 40);
        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        pushButton_2 = new QPushButton(fillwidget);
        pushButton_2->setObjectName("pushButton_2");
        QSizePolicy sizePolicy3(QSizePolicy::Policy::Preferred, QSizePolicy::Policy::Preferred);
        sizePolicy3.setHorizontalStretch(0);
        sizePolicy3.setVerticalStretch(0);
        sizePolicy3.setHeightForWidth(pushButton_2->sizePolicy().hasHeightForWidth());
        pushButton_2->setSizePolicy(sizePolicy3);
        pushButton_2->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"  background-color: #868789;\n"
"  border: 1px solid #757678;\n"
"  border-radius: 4px;\n"
"  text-align: left top;\n"
"  padding-left: 12px;\n"
"  padding-top: 6px;\n"
"  padding-right: 12px;\n"
"  padding-bottom: 40px; /* \320\221\320\276\320\273\321\214\321\210\320\276\320\271 \320\276\321\202\321\201\321\202\321\203\320\277 \321\201\320\275\320\270\320\267\321\203, \320\272\320\276\321\202\320\276\321\200\321\213\320\271 \320\262\321\213\321\202\320\276\320\273\320\272\320\275\320\265\321\202 \321\202\320\265\320\272\321\201\321\202 \320\275\320\260\320\262\320\265\321\200\321\205 */\n"
"  font-size: 50px;\n"
"  color: #FFFFFF;\n"
"}\n"
"QPushButton:hover {\n"
"  background-color: #757678;\n"
"}\n"
"QPushButton:pressed {\n"
"  background-color: #636466;\n"
"}\n"
""));

        horizontalLayout_3->addWidget(pushButton_2);

        pushButton = new QPushButton(fillwidget);
        pushButton->setObjectName("pushButton");
        sizePolicy3.setHeightForWidth(pushButton->sizePolicy().hasHeightForWidth());
        pushButton->setSizePolicy(sizePolicy3);
        pushButton->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"  background-color: #868789;\n"
"  border: 1px solid #757678;\n"
"  border-radius: 4px;\n"
"  text-align: left top;\n"
"  padding-left: 12px;\n"
"  padding-top: 6px;\n"
"  padding-right: 12px;\n"
"  padding-bottom: 40px; /* \320\221\320\276\320\273\321\214\321\210\320\276\320\271 \320\276\321\202\321\201\321\202\321\203\320\277 \321\201\320\275\320\270\320\267\321\203, \320\272\320\276\321\202\320\276\321\200\321\213\320\271 \320\262\321\213\321\202\320\276\320\273\320\272\320\275\320\265\321\202 \321\202\320\265\320\272\321\201\321\202 \320\275\320\260\320\262\320\265\321\200\321\205 */\n"
"  font-size: 50px;\n"
"  color: #FFFFFF;\n"
"}\n"
"QPushButton:hover {\n"
"  background-color: #757678;\n"
"}\n"
"QPushButton:pressed {\n"
"  background-color: #636466;\n"
"}\n"
""));

        horizontalLayout_3->addWidget(pushButton);


        verticalLayout_2->addLayout(horizontalLayout_3);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        pushButton_3 = new QPushButton(fillwidget);
        pushButton_3->setObjectName("pushButton_3");
        sizePolicy3.setHeightForWidth(pushButton_3->sizePolicy().hasHeightForWidth());
        pushButton_3->setSizePolicy(sizePolicy3);
        pushButton_3->setLayoutDirection(Qt::LayoutDirection::LeftToRight);
        pushButton_3->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"  background-color: #868789;\n"
"  border: 1px solid #757678;\n"
"  border-radius: 4px;\n"
"  text-align: left top;\n"
"  padding-left: 12px;\n"
"  padding-top: 6px;\n"
"  padding-right: 12px;\n"
"  padding-bottom: 40px; /* \320\221\320\276\320\273\321\214\321\210\320\276\320\271 \320\276\321\202\321\201\321\202\321\203\320\277 \321\201\320\275\320\270\320\267\321\203, \320\272\320\276\321\202\320\276\321\200\321\213\320\271 \320\262\321\213\321\202\320\276\320\273\320\272\320\275\320\265\321\202 \321\202\320\265\320\272\321\201\321\202 \320\275\320\260\320\262\320\265\321\200\321\205 */\n"
"  font-size: 50px;\n"
"  color: #FFFFFF;\n"
"}\n"
"QPushButton:hover {\n"
"  background-color: #757678;\n"
"}\n"
"QPushButton:pressed {\n"
"  background-color: #636466;\n"
"}\n"
""));

        horizontalLayout_4->addWidget(pushButton_3);

        widget_4 = new QWidget(fillwidget);
        widget_4->setObjectName("widget_4");
        widget_4->setStyleSheet(QString::fromUtf8("QWidget#widget_4 {\n"
"  background-color: #B5B0A5;\n"
"  border: 1px solid #757678;\n"
"  border-radius: 6px;\n"
"}\n"
""));
        verticalLayout = new QVBoxLayout(widget_4);
        verticalLayout->setSpacing(0);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(5, 0, 5, 0);
        label = new QLabel(widget_4);
        label->setObjectName("label");
        sizePolicy1.setHeightForWidth(label->sizePolicy().hasHeightForWidth());
        label->setSizePolicy(sizePolicy1);
        QFont font;
        font.setBold(false);
        font.setKerning(false);
        label->setFont(font);
        label->setStyleSheet(QString::fromUtf8("background-color: transparent; \n"
"border: none;\n"
"font-size: 45px;\n"
"color: #FFFFFF;"));

        verticalLayout->addWidget(label);

        pushButton_4 = new QPushButton(widget_4);
        pushButton_4->setObjectName("pushButton_4");
        sizePolicy2.setHeightForWidth(pushButton_4->sizePolicy().hasHeightForWidth());
        pushButton_4->setSizePolicy(sizePolicy2);
        pushButton_4->setMinimumSize(QSize(0, 0));
        pushButton_4->setMaximumSize(QSize(16777215, 100));
        pushButton_4->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"  background-color: #868789;\n"
"  border: 1px solid #757678;\n"
"  border-radius: 4px;\n"
"  text-align: left;\n"
"  padding: 6px 12px;\n"
"  font-size: 20px;\n"
"  font-weight: bold;\n"
"  color: #FFFFFF;\n"
"}\n"
"QPushButton:hover {\n"
"  background-color: #757678;\n"
"}\n"
"QPushButton:pressed {\n"
"  background-color: #636466;\n"
"}\n"
"\n"
""));

        verticalLayout->addWidget(pushButton_4);

        pushButton_6 = new QPushButton(widget_4);
        pushButton_6->setObjectName("pushButton_6");
        sizePolicy2.setHeightForWidth(pushButton_6->sizePolicy().hasHeightForWidth());
        pushButton_6->setSizePolicy(sizePolicy2);
        pushButton_6->setMaximumSize(QSize(16777215, 100));
        pushButton_6->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"  background-color: #868789;\n"
"  border: 1px solid #757678;\n"
"  border-radius: 4px;\n"
"  text-align: left;\n"
"  padding: 6px 12px;\n"
"  font-size: 20px;\n"
"  font-weight: bold;\n"
"  color: #FFFFFF;\n"
"}\n"
"QPushButton:hover {\n"
"  background-color: #757678;\n"
"}\n"
"QPushButton:pressed {\n"
"  background-color: #636466;\n"
"}\n"
""));

        verticalLayout->addWidget(pushButton_6);

        pushButton_5 = new QPushButton(widget_4);
        pushButton_5->setObjectName("pushButton_5");
        sizePolicy2.setHeightForWidth(pushButton_5->sizePolicy().hasHeightForWidth());
        pushButton_5->setSizePolicy(sizePolicy2);
        pushButton_5->setMaximumSize(QSize(16777215, 100));
        pushButton_5->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"  background-color: #868789;\n"
"  border: 1px solid #757678;\n"
"  border-radius: 4px;\n"
"  text-align: left;\n"
"  padding: 6px 12px;\n"
"  font-size: 20px;\n"
"  font-weight: bold;\n"
"  color: #FFFFFF;\n"
"}\n"
"QPushButton:hover {\n"
"  background-color: #757678;\n"
"}\n"
"QPushButton:pressed {\n"
"  background-color: #636466;\n"
"}\n"
"\n"
""));

        verticalLayout->addWidget(pushButton_5);

        verticalSpacer = new QSpacerItem(10, 150, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Fixed);

        verticalLayout->addItem(verticalSpacer);

        verticalLayout->setStretch(1, 1);
        verticalLayout->setStretch(2, 1);
        verticalLayout->setStretch(3, 1);
        verticalLayout->setStretch(4, 1);

        horizontalLayout_4->addWidget(widget_4);


        verticalLayout_2->addLayout(horizontalLayout_4);

        verticalLayout_2->setStretch(0, 1);
        verticalLayout_2->setStretch(1, 1);

        horizontalLayout_2->addWidget(fillwidget);

        horizontalLayout_2->setStretch(0, 1);
        horizontalLayout_2->setStretch(1, 5);

        horizontalLayout->addWidget(main);


        retranslateUi(BaseMenu);

        QMetaObject::connectSlotsByName(BaseMenu);
    } // setupUi

    void retranslateUi(QWidget *BaseMenu)
    {
        BaseMenu->setWindowTitle(QCoreApplication::translate("BaseMenu", "Form", nullptr));
        label_2->setText(QCoreApplication::translate("BaseMenu", "ROOTX", nullptr));
        pushButton_7->setText(QCoreApplication::translate("BaseMenu", "\320\236\321\202\320\272\321\200\321\213\321\202\321\214 \320\277\321\200\320\276\320\265\320\272\321\202 ", nullptr));
        pushButton_8->setText(QCoreApplication::translate("BaseMenu", "\320\236\321\202\320\272\321\200\321\213\321\202\321\214  \320\276\320\261\321\212\320\265\320\272\321\202", nullptr));
        label_3->setText(QCoreApplication::translate("BaseMenu", "\320\241\320\276\320\267\320\264\320\260\321\202\321\214:", nullptr));
        pushButton_9->setText(QCoreApplication::translate("BaseMenu", "\320\237\321\200\320\276\320\265\320\272\321\202 ", nullptr));
        pushButton_10->setText(QCoreApplication::translate("BaseMenu", "O\320\261\321\212\320\265\320\272\321\202", nullptr));
        pushButton_11->setText(QCoreApplication::translate("BaseMenu", "\320\221\320\260\320\267\320\260 \320\267\320\275\320\260\320\275\320\270\320\271 ", nullptr));
        pushButton_2->setText(QCoreApplication::translate("BaseMenu", "\320\236\321\202\320\272\321\200\321\213\321\202\321\214 \320\277\321\200\320\276\320\265\320\272\321\202 ", nullptr));
        pushButton->setText(QCoreApplication::translate("BaseMenu", "\320\236\321\202\320\272\321\200\321\213\321\202\321\214  \320\276\320\261\321\212\320\265\320\272\321\202", nullptr));
        pushButton_3->setText(QCoreApplication::translate("BaseMenu", "\320\221\320\260\320\267\320\260 \320\267\320\275\320\260\320\275\320\270\320\271 ", nullptr));
        label->setText(QCoreApplication::translate("BaseMenu", "\320\241\320\276\320\267\320\264\320\260\321\202\321\214:", nullptr));
        pushButton_4->setText(QCoreApplication::translate("BaseMenu", "\320\236\320\261\321\212\320\265\320\272\321\202 (\320\241 \320\270\321\201\320\277\320\276\320\273\321\214\320\267\320\276\320\262\320\260\320\275\320\270\320\265\320\274 \321\200\320\260\321\201\321\210\320\270\321\200\320\265\320\275\320\270\321\217 .root)", nullptr));
        pushButton_6->setText(QCoreApplication::translate("BaseMenu", "\320\237\321\200\320\276\320\265\320\272\321\202", nullptr));
        pushButton_5->setText(QCoreApplication::translate("BaseMenu", "\320\232\320\276\320\275\320\262\320\265\321\200\321\202\320\270\321\200\320\276\320\262\320\260\321\202\321\214 \321\204\320\260\320\271\320\273 (Coming soon)", nullptr));
    } // retranslateUi

};

namespace Ui {
    class BaseMenu: public Ui_BaseMenu {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_BASEMENU_H
