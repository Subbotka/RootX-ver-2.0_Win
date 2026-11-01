#include "Models/Lib/sshmanager.h"
#include "ui_sshmanager.h"
#include <QStandardItem>
#include <QFileIconProvider>
#include <QHeaderView>
#include <QVBoxLayout>
#include <QWidget>
#include <QTreeView>
#include <QFileDialog>
#include <QMessageBox>
SshManager::SshManager(QWidget *parent, SshController *sshdata)
    : QWidget(parent)
    , ui(new Ui::SshManager)
    , m_ssh(sshdata)
{
    ui->setupUi(this);

    m_treeView = new QTreeView(this);
    ui->verticalLayout->addWidget(m_treeView);

    m_model = new QStandardItemModel(this);
    m_model->setHorizontalHeaderLabels({"Имя", "Размер"});

    m_treeView->setModel(m_model);
    m_treeView->setHeaderHidden(false);
    m_treeView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_treeView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_treeView->header()->setStretchLastSection(true);
    m_treeView->setStyleSheet(R"(
    QTreeView {
        alternate-background-color: #FFF1B4;
    }
    QTreeView::item {
        padding-top: 8px;
        padding-bottom: 8px;
        border-bottom: 1px solid #D9D9D9;
    }

    QHeaderView::section {
        background-color: #FFF1B4;
        padding: 4px;
        border: 1px solid #1e3f70;
    }
    )");


    connect(m_treeView, &QTreeView::doubleClicked, this, &SshManager::onTreeDoubleClicked);
    connect(m_treeView, &QTreeView::expanded, this, &SshManager::onItemExpanded);

    QFileIconProvider iconProv;
    m_folderIcon = iconProv.icon(QFileIconProvider::Folder);
    m_fileIcon = iconProv.icon(QFileIconProvider::File);

    // if (!m_ssh) {
    //     m_ssh = new SshController(this);
    //     if (!m_ssh->connectToHost(user)) {
    //         delete m_treeView;
    //         m_treeView = nullptr;
    //         delete m_model;
    //         m_model = nullptr;
    //         return;
    //     }
    // } else {
    //     if (m_ssh->parent() != this) {
    //         m_ssh->setParent(this);
    //     }
    //     if (!m_ssh->isConnected()) {
    //         if (!m_ssh->connectToHost(user)) {
    //             delete m_treeView;
    //             m_treeView = nullptr;
    //             delete m_model;
    //             m_model = nullptr;
    //             return;
    //         }
    //     }
    // }

    buildTree();
}

SshManager::~SshManager()
{
    delete ui;
}

void SshManager::buildTree()
{
    if (!m_treeView)
        return;

    m_model->clear();
    m_model->setHorizontalHeaderLabels({"Имя", "Размер"});

    QStandardItem *rootItem = new QStandardItem(m_folderIcon, "/");
    rootItem->setData("/", Qt::UserRole);
    rootItem->setData(true, Qt::UserRole + 1);
    rootItem->setEditable(false);

    QStandardItem *sizeRoot = new QStandardItem("-");
    sizeRoot->setEditable(false);

    m_model->appendRow({rootItem, sizeRoot});

    QStandardItem *dummy = new QStandardItem("...");
    dummy->setEditable(false);
    rootItem->appendRow({dummy, new QStandardItem("")});

    m_treeView->expand(m_model->index(0, 0));
}

void SshManager::onItemExpanded(const QModelIndex &index)
{
    if (!index.isValid())
        return;

    QStandardItem *item = m_model->itemFromIndex(index);
    if (!item)
        return;

    if (item->data(Qt::UserRole + 2).toBool())
        return;

    if (item->hasChildren()) {
        QModelIndex childIdx = m_model->index(0, 0, index);
        if (childIdx.isValid() && m_model->data(childIdx).toString() == "...") {
            item->removeRow(0);
        }
    }

    QString path = item->data(Qt::UserRole).toString();
    loadChildren(item, path);
    item->setData(true, Qt::UserRole + 2);
}

void SshManager::loadChildren(QStandardItem *parentItem, const QString &path)
{
    if (!m_ssh->isConnected())
        return;

    auto list = m_ssh->getFileList(path);

    for (const auto &f : list) {
        QStandardItem *nameItem = new QStandardItem(f.isDir ? m_folderIcon : m_fileIcon, f.name);
        nameItem->setEditable(false);

        QString childPath;
        if (path == "/") {
            childPath = "/" + f.name;
        } else if (path.endsWith("/")) {
            childPath = path + f.name;
        } else {
            childPath = path + "/" + f.name;
        }

        nameItem->setData(childPath, Qt::UserRole);
        nameItem->setData(f.isDir, Qt::UserRole + 1);

        QString sizeStr = "-";
        if (!f.isDir) {
            if (f.size < 1024) {
                sizeStr = QString::number(f.size) + " B";
            } else if (f.size < 1024 * 1024) {
                sizeStr = QString::number(f.size / 1024.0, 'f', 1) + " KB";
            } else if (f.size < 1024 * 1024 * 1024) {
                sizeStr = QString::number(f.size / (1024.0 * 1024.0), 'f', 1) + " MB";
            } else {
                sizeStr = QString::number(f.size / (1024.0 * 1024.0 * 1024.0), 'f', 2) + " GB";
            }
        }

        QStandardItem *sizeItem = new QStandardItem(sizeStr);
        sizeItem->setEditable(false);

        parentItem->appendRow({nameItem, sizeItem});

        if (f.isDir) {
            QStandardItem *dummy = new QStandardItem("...");
            dummy->setEditable(false);
            nameItem->appendRow({dummy, new QStandardItem("")});
        }
    }
}
void SshManager::onTreeDoubleClicked(const QModelIndex &index)
{
    if (!index.isValid()) return;
    QStandardItem *item = m_model->itemFromIndex(index.sibling(index.row(), 0));
    if (!item) return;

    bool isDir = item->data(Qt::UserRole + 1).toBool();
    if (isDir) return;

    QString remotePath = item->data(Qt::UserRole).toString();
    QString fileName = item->text();
    QString localPath = QFileDialog::getSaveFileName(this, "Сохранить файл", fileName);
    if (localPath.isEmpty()) return;

    if (m_ssh->downloadFile(remotePath, localPath)) {
        QMessageBox::information(this, "Успешно", "Файл скачан");
    } else {
        QMessageBox::critical(this, "Ошибка", "Не удалось скачать файл");
    }
}


