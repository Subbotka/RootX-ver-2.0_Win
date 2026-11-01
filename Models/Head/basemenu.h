#ifndef BASEMENU_H
#define BASEMENU_H
#include <QWidget>
#include <QFile>
#include <QTreeWidget>
#include "Models/Head/filemanager.h"
class ToolTabBar;
namespace Ui {
class BaseMenu;
}
class BaseMenu : public QWidget
{
    Q_OBJECT
public:
    enum StageCreate {
      WeChoose, // Выбираем  что создаем Root Macros Проект
      Placement, // Указываем название и путь
    };
    explicit BaseMenu(QWidget *parent = nullptr, ToolTabBar *tabmenu = nullptr);
    ~BaseMenu();
    static void WriteDataFile(QString nameFile, QString pathFile, QString dataFile, QString TypeFile);
    void ShowCreatedWidget(bool marker = true);
private slots:
    void on_treeWidget_itemClicked(QTreeWidgetItem *item, int column);
    void on_open_button_clicked();
    void on_create_button_clicked();

private:
    Ui::BaseMenu *ui;
    ToolTabBar* m_tooltabmenu;
    void SetTreeDataFile();
    bool isValidData(const QString &nameFile);
    void Create(StageCreate stage, FileManager::Type type = FileManager::Zombies);

};

#endif // BASEMENU_H
