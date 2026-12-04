#ifndef MACROS_H
#define MACROS_H

#include <QWidget>
#include "Models/Head/filemanager.h"
#include "Models/Lib/Scintilla/ScintillaEdit.h"
#include "Models/Head/Object/robject.h"
#include "Models/Head/codearea.h"
#include "Models/Head/mainwindow.h"
namespace Ui {
class Macros;
}

class Macros : public QWidget,  public RObject
{
    Q_OBJECT

public:
    explicit Macros(FileManager::RootObj obj = {}, QWidget *parent = nullptr, MainWindow *mainwindow = nullptr);
    ~Macros();
private slots:
    void on_pushButton_clicked();

private:
    Ui::Macros *ui;
    CodeArea *codeEditor;
    MainWindow *m_mainwindow;
    QFile *file;
};
#endif // MACROS_H
