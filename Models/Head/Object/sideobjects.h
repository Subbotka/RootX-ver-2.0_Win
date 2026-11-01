#ifndef SIDEOBJECTS_H
#define SIDEOBJECTS_H

#include <QWidget>
#include <QVector>
#include "Models/Lib/draggablewidget.h"
#include "Models/Head/filemanager.h"
#include "Models/Head/Object/robject.h"
class MainWindow;
class SpreadSheet;
namespace Ui {
class SideObjects;
}
class SideObjects : public DraggableWidget , public RObject
{
    Q_OBJECT

public:
    explicit SideObjects(QWidget *parent = nullptr, MainWindow *mainwindow = nullptr, const FileManager::RootObj &obj = {});
    ~SideObjects();
    MainWindow *m_mainwindow;
    Ui::SideObjects *ui;
private:
    void CSVToArray(const QString &filepath);

    QVector<QVector<QString>> data;

    SpreadSheet *m_table;


};

#endif // SIDEOBJECTS_H
