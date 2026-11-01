#include "Models/Head/mainwindow.h"
#include "./ui_mainwindow.h"
#include <QFile>
#include <QTextStream>
#include <QVBoxLayout>
#include <QTimer>
#include <QPushButton>
#include <QMenu>
#include <QAction>
#include <QDebug>
#include <QDockWidget>
#include <QCursor>
#include <QMouseEvent>
#include <QString>
#include <QPropertyAnimation>
#include <QEasingCurve>
#include <QCloseEvent>
#include <QSettings>
#include <QCoreApplication>
#include <QDir>
#include "Models/Head/imagecontroller.h"
#include "Models/Head/elements.h"
#include "Models/Head/notify.h"
#include "Models/Head/basemenu.h"
#include "Models/Head/loading.h"
#include "Models/Head/Object/executableobjects.h"
#include "Models/Lib/Spreadsheet/spreadsheet.h"
#include "Models/Head/Object/sideobjects.h"
#include "Models/Lib/QAdvanceddocking/DockManager.h"
#include "Models/Lib/QAdvanceddocking/DockAreaWidget.h"
#include "Models/Head/tooltabbar.h"
#include "Models/Head/Object/macros.h"
#include "Models/Head/listobject.h"
#include "QDrag"
#ifdef Q_OS_WIN
#include "Models/Lib/KodeTerm/KodoTerm.hpp"
#include "Models/Head/consolearea.h"
#include "Models/Head/htmltooltip.h"
#include "Models/Head/listsshsession.h"
#include<QThread>
#endif


MainWindow* MainWindow::mainwindow = nullptr;
MainWindow* MainWindow::core() {
    return mainwindow;
}


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , lastObjDataCount(0)
    , activeBtnIndex(-1)
    , btnPressed(false)
    , m_object(nullptr)
    , m_element(nullptr)
    , m_tab(nullptr)
    , m_workingArea(nullptr)
    , m_consoleArea(nullptr)
    , m_listObj(nullptr)
    , m_listssh(nullptr)
{
    ui->setupUi(this);
    mainwindow = this;

    // originalPos =  m_workingArea->ui->area->pos();
    // Loading *loadingScreen = new Loading(this, this);
    // loadingScreen->ShowTimerWidget(4);
    // m_imageController = new ImageController(this);
    // m_imageController->setupHandAction(ui->actionhanddd,  m_workingArea->ui->area);


    // --- Для переноса объектов на поле

    this->installEventFilter(this);

    m_tab = new ToolTabBar(this);
    ui->verticalLayout_6->addWidget(m_tab);
    m_workingArea = new WorkingArea();
    m_listObj = new ListObject();
    m_listssh = new ListSshSession();

#ifdef Q_OS_WIN
    // console = new KodoTerm(this);
    // QFont font("Consolas", 11);
    // font.setStyleHint(QFont::Monospace);
    // console->setProgram("cmd.exe");
    // console->setTheme(TerminalTheme::loadKonsoleTheme(":/KodoTermThemes/konsole/DarkPastels.colorscheme"));
    // console->setArguments(QStringList() << "/K" << "chcp" << "65001");
    // ui->horizontalLayout_6->addWidget(console);
    // console->setMinimumSize(600, 200);
#endif


}

MainWindow::~MainWindow()
{
    delete ui;
    delete m_object;
}



void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
}


void MainWindow::showEvent(QShowEvent *event)
{
    QMainWindow::showEvent(event);
    if (!m_docksCreated) {
        m_consoleDock = nullptr;
        QTimer::singleShot(0, this, [this]() { createDocks(); });
    }
}



void MainWindow::closeEvent(QCloseEvent* event)
{

    QSettings settings;
    settings.beginGroup("MainWindow");
    settings.setValue("geometry", saveGeometry());
    if (m_dockManager) {
        m_consoleDock = nullptr;
        settings.setValue("dockManagerState", m_dockManager->saveState());
    }
    settings.setValue("tooltabbar", ui->tabcountry->isVisible());

    settings.endGroup();
    settings.sync();

    event->accept(); // Все программа 200
}



void MainWindow::createDocks()
{
    if (m_docksCreated) return;

    m_docksCreated = true;

    if (!m_dockManager) {
        m_dockManager = new ads::CDockManager();
        m_dockManager->setStyleSheet(
            "ads--CAutoHideTab { background-color: #e6d38a; color: #000000; }"
            "ads--CAutoHideTab:hover { background-color: #ffeb99; }"
            "ads--CAutoHideTab:selected { background-color: #ffeb99; }"
            "ads--CAutoHideSideBar { background-color: #2b2b2b; }"
            "ads--CDockAreaTitleBar { background-color: #ffeb99; color: #000000; }"
            "ads--CDockWidgetTab { background-color: #e6d38a; color: #000000; }"
            "ads--CDockWidgetTab[activeTab=\"true\"] { background-color: #ffeb99; color: #000000; }");
    }

    ui->horizontalLayout->addWidget(m_dockManager);


    m_objDock = new ads::CDockWidget("Список объектов");
    m_objDock->setObjectName("m_objDock");
    m_objDock->setWidget(m_listObj);
    m_objDock->setFeature(ads::CDockWidget::DockWidgetClosable, false);

    m_sshDock = new ads::CDockWidget("SSH Сессии");
    m_sshDock->setObjectName("sshDock");
    m_sshDock->setWidget(m_listssh);
    m_sshDock->setFeature(ads::CDockWidget::DockWidgetClosable, false);

    m_consoleDock = nullptr;
    m_consoleArea = new ConsoleArea(this, m_dockManager);
    m_consoleArea->hide();

    if (m_workingArea && m_workingArea->canvasArea)
        m_workingArea->canvasArea->setObjectName("mainCanvasDock"); // нужен для save/restoreState
    ads::CDockAreaWidget* canvasArea = m_dockManager->setCentralWidget(m_workingArea->canvasArea);
    if (canvasArea) {
        ads::CDockAreaWidget* objArea = m_dockManager->addDockWidget(ads::RightDockWidgetArea, m_objDock, canvasArea);
        m_dockManager->addDockWidget(ads::LeftDockWidgetArea, m_sshDock);
    }



    QSettings settings;
    settings.beginGroup("MainWindow");
    if (settings.contains("geometry")) {
        restoreGeometry(settings.value("geometry").toByteArray());
    }
    if (settings.contains("tooltabbar")) {
        bool flag = settings.value("tooltabbar").toBool();
        qDebug() << flag;
        flag?  ui->tabcountry->show():ui->tabcountry->hide();
    }
    if (settings.contains("dockManagerState")) {
        if (!m_dockManager->restoreState(settings.value("dockManagerState").toByteArray())) {
            qWarning() << "MainWindow: dockManagerState не восстановлен — используется раскладка по умолчанию";
        }
    }
    settings.endGroup();

#ifdef Q_OS_WIN
    if (console)
        console->start();
#endif
}

void MainWindow::setEditorVisible(bool open)
{
    if (open) {
        if (m_dockManager)
            m_dockManager->hideManagerAndFloatingWidgets();
    } else {
        if (m_dockManager) {
            m_dockManager->show();
            m_dockManager->raise();
        }
    }
}

void MainWindow::restoreMainPanels()
{
    if (m_objDock)
        m_objDock->setWidget(m_listObj);

    setEditorVisible(false);
}

FileManager::RootObj tempData;

// Логика отсвечивания
void MainWindow::DrawClue(bool show) {
    if (QVariantAnimation *oldAnim =  m_workingArea->ui->area->findChild<QVariantAnimation*>("borderAnim")) {
        delete oldAnim;
    }

    int Alpha = m_workingArea->ui->area->property("AlphaValue").isValid() ? m_workingArea->ui->area->property("AlphaValue").toInt() : 0;
    int targetAlpha = show ? 255 : 0;

    if (Alpha == targetAlpha) {
        if (!show) {
            if (QLabel *lbl =  m_workingArea->ui->area->findChild<QLabel*>("hintLabel")) delete lbl;
        }
        return;
    }

    QVariantAnimation *anim = new QVariantAnimation(m_workingArea->ui->area);
    anim->setObjectName("borderAnim");
    anim->setDuration(300);
    anim->setStartValue(Alpha);
    anim->setEndValue(targetAlpha);
    anim->setEasingCurve(QEasingCurve::OutQuad);

    QObject::connect(anim, &QVariantAnimation::valueChanged, this, [this](const QVariant& value) {
        int alpha = value.toInt();
        m_workingArea->ui->area->setProperty("AlphaValue", alpha);

        QLabel *lbl =  m_workingArea->ui->area->findChild<QLabel*>("hintLabel");

        if (alpha == 0) {
            if (lbl) delete lbl;
        } else {
            if (!lbl) {
                lbl = new QLabel( m_workingArea->ui->area);
                lbl->setObjectName("hintLabel");
                lbl->setAlignment(Qt::AlignCenter);
                lbl->setText("Необходимо нажать левую кнопку мыши для создания объекта");
                lbl->setAttribute(Qt::WA_TransparentForMouseEvents);
            }

            lbl->setGeometry( m_workingArea->ui->area->rect());

            QString style = QString(
                                "QLabel {"
                                "  border: 3px dashed rgba(128, 128, 128, %1);"
                                "  background-color: rgba(128, 128, 128, %2);"
                                "  color: #757678;"
                                "  font-weight: bold;"
                                "  font-size: 14pt;"
                                "}"
                                ).arg(alpha).arg((30 * alpha) / 255);

            lbl->setStyleSheet(style);
            lbl->raise();
            lbl->show();
        }
    });

    QObject::connect(anim, &QVariantAnimation::finished, this, [this, show]() {
        if (!show) {
            if (QLabel *lbl = m_workingArea->ui->area->findChild<QLabel*>("hintLabel")) delete lbl;
            m_workingArea->ui->area->setProperty("AlphaValue", 0);
        }
    });

    anim->start(QAbstractAnimation::DeleteWhenStopped);
}







void MainWindow::on_pushButton_clicked() {
    m_filemanager.ShowFileFolder();
}

void MainWindow::on_action_2_triggered() {

}

void MainWindow::on_action_11_triggered() {

}

void MainWindow::tracer_file(QWidget* parent,  FileManager::RootObj obj) {
    if (!parent) return;

    switch (obj.type) {
    case FileManager::Executable: {
        ExecutableObjects *exe = new ExecutableObjects(obj, this);
        exe->setParent(parent);
        exe->setGeometry(10, 10, 200, 100);
        exe->show();
        exe->setupCanvas();
        break;
    }

    case FileManager::Side: {
        SideObjects *side = new SideObjects(parent, this, obj);
        side->setGeometry(10, 10, 200, 100);
        side->show();
        break;
    }

    case FileManager::Macros: {
        Macros *macro = new Macros(obj, nullptr, this);
        m_workingArea->AddWidget(macro,
                                 macro->getRObj().fileName,":/source/img/page_white_c.png",
                                 macro->getRObj().filePath,
                                 true);
        break;
    }

    default:
        break;
    }

}

void MainWindow::catchTarget( const FileManager::RootObj &obj, QWidget *parent) {
    m_obj = obj;
    m_target = parent;
    ui->selected_action->setText("Выбрано: " + m_obj.fileName);
}





void MainWindow::on_copy_action_triggered()
{
    if (m_obj.fileName.isEmpty()) return;
    QString temp =  m_obj.fileName;
    m_obj.fileName=+ " Копия";
    if (m_obj.fileName != temp) {
        tracer_file( m_workingArea->ui->area, m_obj);
        m_obj.fileName = temp;
    }
}


void MainWindow::on_forward_action_triggered()
{
    if (m_target) {
        m_target->raise();
    }
    else {
        Notify *notify = new Notify();
        notify->Show("Ошибка", "Объект не найден !", 3,  m_workingArea->ui->area);
    }
}

void MainWindow::on_back_action_triggered()
{

    if (m_target) {
        m_target->lower();
    }
    else {
        Notify *notify = new Notify();
        notify->Show("Ошибка", "Объект не найден !", 3,  m_workingArea->ui->area);
    }
}


void MainWindow::on_clear_action_triggered()
{
    QList<QWidget*> children =  m_workingArea->ui->area->findChildren<QWidget*>();
    for (QWidget* child : children) {
        child->close();
        child->deleteLater();
    }
    m_obj = FileManager::RootObj();
    m_target = nullptr;
    Notify *notify = new Notify();
    notify->Show("Отчистка", "Все объекты и элементы удалены !", 3 , m_workingArea->ui->area);

}


void MainWindow::on_reducertab_button_clicked()
{
    if (ui->tabcountry->isVisible()) {
        ui->tabcountry->hide();
        ui->reducertab_button->setIcon(QIcon(":/source/img/bullet_arrow_up.png"));
        return;
    }
    ui->tabcountry->show();
    ui->reducertab_button->setIcon(QIcon(":/source/img/bullet_arrow_down .png"));
}

