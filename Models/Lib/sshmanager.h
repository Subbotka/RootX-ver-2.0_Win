#ifndef SSHMANAGER_H
#define SSHMANAGER_H

#include <QWidget>
#include "Models/Lib/sshcontroller.h"
#include <QStandardItemModel>
#include <QTreeView>
#include <QIcon>
#include <QModelIndex>
namespace Ui {
class SshManager;
}

class SshManager : public QWidget
{
    Q_OBJECT

public:
    explicit SshManager(QWidget *parent = nullptr, SshController *shhdata = nullptr);
    ~SshManager();

private slots:
    void onItemExpanded(const QModelIndex &index);
    void onTreeDoubleClicked(const QModelIndex &index);
private:
    void buildTree();
    void loadChildren(QStandardItem *parentItem, const QString &path);

    Ui::SshManager *ui;
    SshController *m_ssh;
    QStandardItemModel *m_model;
    QTreeView *m_treeView;
    QIcon m_folderIcon;
    QIcon m_fileIcon;
};

#endif // SSHMANAGER_H
