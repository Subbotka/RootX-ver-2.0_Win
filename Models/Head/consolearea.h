#ifndef CONSOLEAREA_H
#define CONSOLEAREA_H

#include <QWidget>
#include "Models/Lib/QAdvanceddocking/DockWidget.h"
#include "Models/Lib/QAdvanceddocking/DockManager.h"
#include "Models/Lib/KodeTerm/KodoTerm.hpp"

class Macros;

namespace Ui {
class ConsoleArea;
}

class ConsoleArea : public QWidget
{
    Q_OBJECT

public:
    enum TypeProcess {
        Uncknow,
        Cmd,
        Root,
        RootXCMD,
    };
    explicit ConsoleArea(QWidget *parent = nullptr,  ads::CDockManager* dockManager = nullptr);
    void CreateProcess(ConsoleArea::TypeProcess process, ads::CDockWidget* targetConsoleDock);
    void CreatePost(const QString &filePath, ads::CDockWidget* targetConsoleDock);
    ~ConsoleArea();
    static ads::CDockWidget* postPage;
    static KodoTerm* postponement;

private:
    ads::CDockManager* resolveDockManager(ads::CDockWidget* targetConsoleDock) const;
    Ui::ConsoleArea *ui;
    ads::CDockManager* m_dockManager;
protected:
    bool eventFilter(QObject *watched, QEvent *event) override;
};

#endif // CONSOLEAREA_H
