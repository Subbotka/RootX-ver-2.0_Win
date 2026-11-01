#include "Models/Head/workingarea.h"
#include "ui_workingarea.h"
WorkingArea::WorkingArea(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::WorkingArea)
{
    ui->setupUi(this);
    m_dockManager = new ads::CDockManager(this);

    ads::CDockManager::setConfigFlag(ads::CDockManager::AlwaysShowTabs, true);

    canvasArea = new ads::CDockWidget(tr("Рабочая область"));
    canvasArea->setWidget(ui->area);
    canvasArea->setFeatures(ads::CDockWidget::NoDockWidgetFeatures);
    m_dockManager->addDockWidget(ads::CenterDockWidgetArea, canvasArea);
}

WorkingArea::~WorkingArea()
{
    delete ui;
}

bool WorkingArea::AddWidget(QWidget *widget, const QString& title, const QString& iconPath, const QString& objname, bool isDublicate) {
    if (!widget) return false;

    if (isDublicate) { // Проверка на дубликаты !!!
        qDebug() << "[DockManager] Зашли в проверку на дубликаты" << objname;
        if (isOpenedPage(objname)) {
            qDebug() << "[DockManager] Объект с таким именим существуте" << objname;
            ClosePage(objname);
        }
        qDebug() << "[DockManager] Присвоили имя объекту: " << objname;
    }

    ads::CDockWidget *newWork = new ads::CDockWidget(title);
    newWork->setIcon(QIcon(iconPath));
    newWork->setTabToolTip(objname);
    newWork->setObjectName(objname);
    newWork->setParent(this);

    QWidget *titlebar = widget->findChild<QWidget*>("topPanel_widget");
    if (titlebar) {
        titlebar->hide();
    }

    newWork->setWidget(widget);
    newWork->setFeature(ads::CDockWidget::DockWidgetDeleteOnClose, true);
    newWork->setFeature(ads::CDockWidget::DockWidgetClosable, true);
    newWork->setFeature(ads::CDockWidget::DockWidgetMovable, true);
    ads::CDockAreaWidget* targetArea = canvasArea->dockAreaWidget();
    m_dockManager->addDockWidget(ads::CenterDockWidgetArea, newWork, targetArea);
    newWork->raise();
    return true;
}


bool WorkingArea::isOpenedPage(const QString& objname) {
    QMap<QString, ads::CDockWidget*> allDocks = m_dockManager->dockWidgetsMap();
    for (auto it = allDocks.begin(); it != allDocks.end(); ++it) {
        ads::CDockWidget* dockWidget = it.value();
        if (dockWidget && !dockWidget->isClosed()) {
            if (dockWidget->objectName() == objname) {
                return true;
            }
        }
    }
    return false;
}

void WorkingArea::ClosePage(const QString& objname) {
    // Закрывает вкладку по её objectName (используется редактором SSH-сессий).

    QMap<QString, ads::CDockWidget*> allDocks = m_dockManager->dockWidgetsMap();
    ads::CDockWidget* dockPage = allDocks.value(objname, nullptr);

    if (dockPage) {
        dockPage->closeDockWidget();
        qDebug() << "[DockManager] Удален объект вкладки с названием " << objname;
        return;
    }
    qDebug() << "[DockManager] Неудалось найти выбранный элемент для удаления:" << objname;
}






