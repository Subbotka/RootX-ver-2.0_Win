#include "Models/Head/consolearea.h"
#include "Models/Head/Object/macros.h"
#include "ui_consolearea.h"
#include <QApplication>
#include <QDebug>
#include <QFont>

ads::CDockWidget* ConsoleArea::postPage = nullptr;
KodoTerm* ConsoleArea::postponement = nullptr;

ConsoleArea::ConsoleArea(QWidget *parent, ads::CDockManager* dockManager)
    : QWidget(parent)
    , ui(new Ui::ConsoleArea)
    , m_dockManager(dockManager)
{
    ui->setupUi(this);
    ads::CDockManager::setConfigFlag(ads::CDockManager::AlwaysShowTabs, true);

}

ads::CDockManager* ConsoleArea::resolveDockManager(ads::CDockWidget* targetConsoleDock) const {
    if (m_dockManager)
        return m_dockManager;
    if (targetConsoleDock)
        return targetConsoleDock->dockManager();
    return nullptr;
}
// Заглушка. Нужна для того, чтобы пользователь не мог работать с откладкой. Только копирование
bool ConsoleArea::eventFilter(QObject *watched, QEvent *event) {
    if (watched == postponement) {
        if (event->type() == QEvent::KeyPress || event->type() == QEvent::KeyRelease) {
            return true;
        }
    }
    return QObject::eventFilter(watched, event);
}

void ConsoleArea::CreatePost(const QString &filePath, ads::CDockWidget* targetConsoleDock) {
    if (filePath.isEmpty()) return;

    ads::CDockManager* dockManager = resolveDockManager(targetConsoleDock);
    if (!dockManager) return;
    QString pathProcess = QApplication::applicationDirPath() + "/root_install/bin/root.exe";

    if (postPage && postponement) {
        postponement->kill();
        postponement->resetTerminal();
        postponement->clearScrollback();
        postponement->setArguments({
            "-l",
            filePath
        });

        postponement->start();
        postPage->raise();
        return;
    }


    postPage = new ads::CDockWidget("Отладка");
    postPage->setIcon(QIcon(":/source/img/rootIcon.ico"));
    postPage->setObjectName("postPageDock");

    postponement = new KodoTerm(this);
    postponement->installEventFilter(this);
    postponement->setProgram(pathProcess);
    postponement->setFocusPolicy(Qt::NoFocus);

    QFont font("Consolas", 11);
    font.setStyleHint(QFont::Monospace);
    postponement->setFont(font);
    postponement->setTheme(TerminalTheme::loadKonsoleTheme(":/KodoTermThemes/konsole/DarkPastels.colorscheme"));

    postponement->setArguments({
        "-l",
        filePath
    });

    postPage->setWidget(postponement);
    postPage->setFeature(ads::CDockWidget::DockWidgetDeleteOnClose, true);
    postPage->setFeature(ads::CDockWidget::DockWidgetMovable, true);

    connect(postPage, &ads::CDockWidget::destroyed, this, []() {
        postPage = nullptr;
        postponement = nullptr;
    });

    ads::CDockAreaWidget* targetArea = targetConsoleDock ? targetConsoleDock->dockAreaWidget() : nullptr;
    if (targetArea)
        dockManager->addDockWidget(ads::CenterDockWidgetArea, postPage, targetArea);
    else
        dockManager->addDockWidget(ads::BottomDockWidgetArea, postPage);

    postponement->start();
    postPage->raise();
}


void ConsoleArea::CreateProcess(ConsoleArea::TypeProcess process, ads::CDockWidget* targetConsoleDock) {
    if (process == TypeProcess::Uncknow) return;


    ads::CDockWidget *cmdprocessarea = new ads::CDockWidget("Процесс");
    KodoTerm *cmdprocess = new KodoTerm();

    switch (process) {
    case TypeProcess::Cmd:
        cmdprocess->setProgram("cmd.exe");
        cmdprocessarea->setWindowTitle("Командная строка");
        cmdprocessarea->setIcon(QIcon(":/source/img/application_osx_terminal.png"));
        break;
    case TypeProcess::Root:
        cmdprocess->setProgram(QApplication::applicationDirPath() + "/root_intall/bin/root.exe");
        cmdprocessarea->setWindowTitle("Root Executeble");
        cmdprocessarea->setIcon(QIcon(":/source/img/rootIcon.ico"));
        break;
    case TypeProcess::RootXCMD:
        cmdprocess->setProgram(QApplication::applicationDirPath() + "/root_intall/rootxCMD.exe");
        cmdprocessarea->setWindowTitle("Командная строка разработчика RootX");
        cmdprocessarea->setIcon(QIcon(":/source/img/application_osx_terminal.png"));
        break;
    default:
        break;
    }


    cmdprocessarea->setWidget(cmdprocess);
    cmdprocessarea->setFeature(ads::CDockWidget::DockWidgetDeleteOnClose, true);
    cmdprocessarea->setFeature(ads::CDockWidget::DockWidgetMovable, true);

    ads::CDockManager* dockManager = resolveDockManager(targetConsoleDock);
    ads::CDockAreaWidget* targetArea = targetConsoleDock ? targetConsoleDock->dockAreaWidget() : nullptr;
    if (targetArea)
        dockManager->addDockWidget(ads::CenterDockWidgetArea, cmdprocessarea, targetArea);
    else
        dockManager->addDockWidget(ads::BottomDockWidgetArea, cmdprocessarea);

    cmdprocess->start();
    cmdprocessarea->raise();
}


ConsoleArea::~ConsoleArea()
{
    delete ui;
}
