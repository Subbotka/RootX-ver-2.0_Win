#ifndef LISTOBJECT_H
#define LISTOBJECT_H

#include <QWidget>
#include <QPoint>
#include <Models/Head/filemanager.h>
namespace Ui {
class ListObject;
}

class ListObject : public QWidget
{
    Q_OBJECT

public:
    explicit ListObject(QWidget *parent = nullptr);
    ~ListObject();
    FileManager::RootObj getObj();
    QWidget* getWidget();
    void Refresh();
protected:
    bool eventFilter(QObject* obj, QEvent* event) override;
private slots:
    void on_add_button_clicked();
    void on_update_button_clicked();
    void on_delete_button_clicked();

    void on_create_button_clicked();

private:
    void updateFileList(bool isRef = false, const QString& findtext = QString());
    void setupSelectedObject();
    Ui::ListObject *ui;
    FileManager::RootObj *selectedobj;
    FileManager::RootObj tempData;
    QTimer* updateTimer;
    quint64 lastRevision;
    QString lastFilter;
    bool btnPressed;
    bool statusActivWidget;
};

#endif // LISTOBJECT_H
