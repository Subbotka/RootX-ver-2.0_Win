#ifndef WORKINGAREA_H
#define WORKINGAREA_H

#include <QWidget>
#include "Models/Lib/QAdvanceddocking/DockManager.h"
#include "ui_workingarea.h"

namespace Ui {
class WorkingArea;
}

class WorkingArea : public QWidget
{
    Q_OBJECT

public:

    explicit WorkingArea(QWidget *parent = nullptr);
    ~WorkingArea();
    bool AddWidget(QWidget *widget, const QString& title, const QString& iconPath, const QString &objname, bool isDublicate = false);
    bool isOpenedPage(const QString& objname);
    void ClosePage(const QString& objname);
    ads::CDockManager* m_dockManager;
    ads::CDockWidget* canvasArea; // Пока не знаю зачем
    Ui::WorkingArea *ui;
private:



};

#endif // WORKINGAREA_H
