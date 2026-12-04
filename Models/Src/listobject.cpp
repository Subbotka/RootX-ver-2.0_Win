#include "Models/Head/listobject.h"
#include "Models/Head/mainwindow.h"
#include <QApplication>
#include <QCursor>
#include <QDebug>
#include <QDrag>
#include <QLabel>
#include <QLayout>
#include <QMenu>
#include <QMimeData>
#include <QPushButton>
#include <QStandardItemModel>
#include <QTreeView>
#include "ui_listobject.h"
#include <QDesktopServices>
#include <QClipboard>
#include <QDir>
#include <QRandomGenerator>
#include "Models/Head/notify.h"
#include "Models/Head/htmltooltip.h"

namespace {

const char* const kObjectButtonStyle =
    "QPushButton {"
    "  background-color: #868789;"
    "  border: 1px solid #757678;"
    "  border-radius: 4px;"
    "  text-align: left;"
    "  padding: 6px 12px;"
    "  font-size: 14px;"
    "  font-weight: bold;"
    "  color: #FFFFFF;"
    "  outline: none;"
    "}"
    "QPushButton:hover {"
    "  background-color: #757678;"
    "  border: 1px solid #757678;"
    "  outline: none;"
    "}"
    "QPushButton:pressed {"
    "  background-color: #636466;"
    "  border: 1px solid #636466;"
    "  outline: none;"
    "}"
    "QPushButton:focus {"
    "  border: 1px solid #757678;"
    "  outline: none;"
    "}";

const char* const kHeaderButtonStyle =
    "QPushButton {"
    "  background-color: #868789;"
    "  border: 1px solid #757678;"
    "  border-radius: 4px;"
    "  padding: 5px 12px;"
    "  font-size: 12px;"
    "  font-weight: bold;"
    "  color: #FFFFFF;"
    "}"
    "QPushButton:hover { background-color: #757678; }"
    "QPushButton:pressed { background-color: #636466; }";

const char* const kProjectPanelStyle =
    "QWidget#ProjectPanel {"
    "  background-color: #B5B0A5;"
    "  border: 1px solid #9E998F;"
    "  border-radius: 6px;"
    "}";

const char* const kProjectHeaderStyle =
    "QWidget#ProjectHeader {"
    "  background-color: #FFF1B4;"
    "  border-bottom: 1px solid #E0D6BA;"
    "}";

const char* const kTreeStyle =
    "QTreeView {"
    "  background-color: #FFFAED;"
    "  padding: 5px;"
    "  outline: 0;"
    "  border: none;"
    "}"
    "QTreeView::item {"
    "  margin-bottom: 4px;"
    "  outline: 0;"
    "  font-size: 14px;"
    "  font-weight: bold;"
    "}"
    "QTreeView::item:hover {"
    "  background-color: transparent;"
    "  color: palette(text);"
    "}";

QIcon iconForType(FileManager::Type type)
{
    switch (type) {
    case FileManager::Executable:
        return QIcon(":/source/img/ocircle.png");
    case FileManager::Side:
        return QIcon(":/source/img/bcircle.png");
    case FileManager::Macros:
        return QIcon(":/source/img/page_white_c.png");
    default:
        return QIcon();
    }
}

QString tooltipForType(FileManager::Type type)
{
    switch (type) {
    case FileManager::Executable:
        return QStringLiteral("Исполняемый файл");
    case FileManager::Side:
        return QStringLiteral("Внешний файл");
    case FileManager::Macros:
        return QStringLiteral("Макрос файл");
    default:
        return QString();
    }
}

} // namespace

ListObject::ListObject(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ListObject)
    , selectedobj(nullptr)
    , updateTimer(nullptr)
    , lastRevision(0)
    , btnPressed(false)
    , statusActivWidget(false)
{
    ui->setupUi(this);
    ui->widget->hide();
    new HtmlToolTip(ui->info_button, "qrc:/source/webside/tooltips/listObjects.html");
    updateTimer = new QTimer(this);
    connect(updateTimer, &QTimer::timeout, this, [this]() {
        this->updateFileList(false);
    });
    updateTimer->start(100);
    connect(ui->lineEdit, &QLineEdit::textChanged, this, [this](const QString& text) {
        this->updateFileList(true, text);
    });

    if (qApp) qApp->installEventFilter(this);
}

ListObject::~ListObject()
{
    if (qApp) qApp->removeEventFilter(this);
    delete selectedobj;
    selectedobj = nullptr;
    delete ui;
}

void ListObject::setupSelectedObject() {
    if (!selectedobj) return;
    ui->widget->show();
    ui->selectObj->setText(selectedobj->fileName);
    ui->selectObj->setIcon(iconForType(selectedobj->type));
    ui->selectObj->setToolTip(tooltipForType(selectedobj->type));
}

void ListObject::updateFileList(bool isRef, const QString& findtext) {
    FileManager& fileManager = MainWindow::core()->m_filemanager;
    const QString filter = (isRef && !findtext.isNull()) ? findtext : ui->lineEdit->text();
    if (!isRef && fileManager.Revision == lastRevision && filter == lastFilter)
        return;

    lastRevision = fileManager.Revision;
    lastFilter = filter;

    while (QLayoutItem* item = ui->verticalLayout_4->takeAt(0)) {
        if (QWidget* widget = item->widget())
            widget->deleteLater();
        delete item;
    }
    auto makeObjectButton = [this](const FileManager::RootObj& obj,
                                   const QString& text,
                                   int height) -> QPushButton* {
        QPushButton* btn = new QPushButton(text);
        btn->setFixedHeight(height);
        btn->setStyleSheet(kObjectButtonStyle);
        btn->setFocusPolicy(Qt::NoFocus);
        btn->setContextMenuPolicy(Qt::CustomContextMenu);
        btn->setIcon(iconForType(obj.type));
        btn->setToolTip(tooltipForType(obj.type));

        const QString fileName = obj.fileName;
        const QString filePath = obj.filePath;
        const FileManager::Type type = obj.type;

        connect(btn, &QPushButton::pressed, this,
                [this, btn, fileName, filePath, type]() {
            tempData = FileManager::RootObj(fileName, filePath, type);
            statusActivWidget = true;

            delete selectedobj;
            selectedobj = new FileManager::RootObj(fileName, filePath, type);
            setupSelectedObject();

            btnPressed = true;
            MainWindow::core()->m_workingArea->canvasArea->raise();
            MainWindow::core()->DrawClue(true);

            QDrag drag(btn);
            QMimeData* mime = new QMimeData; // владельцем становится QDrag
            mime->setText(filePath);
            drag.setMimeData(mime);
            drag.setPixmap(btn->grab());
            drag.exec(Qt::CopyAction);
        });

        return btn;
    };

    auto attachObjectMenu = [this](QPushButton* btn, FileManager::RootObj robj) {
        QMenu* menu = new QMenu(btn);
        QAction* deleteAction = menu->addAction(QStringLiteral("Закрыть"));
        deleteAction->setIcon(QIcon(":/source/img/delete.png"));
        connect(deleteAction, &QAction::triggered, this, [this, robj]() {
            FileManager& manager = MainWindow::core()->m_filemanager;
            const int index = manager.getIndexElement(
                FileManager::RootObj(QString(), robj.filePath, FileManager::Executable));
            if (index < 0)
                return;

            if (selectedobj && selectedobj->filePath == robj.filePath) {
                delete selectedobj;
                selectedobj = nullptr;
                ui->widget->hide();
            }

            manager.DelObject(index);
            updateFileList(true);
        });
        QAction* showFolder = menu->addAction(QStringLiteral("Показать в папке"));
        showFolder->setIcon(QIcon(":/source/img/folder.png"));
        connect(showFolder, &QAction::triggered, this, [this, robj]() {
            QDesktopServices::openUrl(QUrl::fromLocalFile(QFileInfo(robj.filePath).path()));
        });

        QMenu *copy = menu->addMenu("Скопировать");
        copy->setIcon(QIcon(":/source/img/script_save.png"));
        QAction* сopyName = copy->addAction(QStringLiteral("Название"));
        connect(сopyName, &QAction::triggered, this, [this, robj]() {
            QGuiApplication::clipboard()->setText(robj.fileName);
        });
        QAction* сopyPath = copy->addAction(QStringLiteral("Путь"));
        connect(сopyPath, &QAction::triggered, this, [this, robj]() {
            QGuiApplication::clipboard()->setText(robj.filePath);
        });

        QMenu *create = menu->addMenu("Создание");
        create->setIcon(QIcon(":/source/img/brick_edit.png"));
        QAction* createObj = create->addAction(QStringLiteral("Объекта на поле"));
        createObj->setIcon(QIcon(":/source/img/application_go.png"));
        connect(createObj, &QAction::triggered, this, [this, robj]() {
            MainWindow::core()->tracer_file(MainWindow::core()->m_workingArea->ui->area, robj);
        });
        if (robj.type == FileManager::Executable) {
            QAction* createMacros = create->addAction(QStringLiteral("Макроса"));
            createMacros->setIcon(QIcon(":/source/img/page_white_c.png"));
            connect(createMacros, &QAction::triggered, this, [this, robj]() {
                QString fileName = QFileInfo(robj.fileName).completeBaseName() + ".c";
                QString filePath = QDir::cleanPath(QFileInfo(robj.filePath).path() + "/" + fileName);

                if (QFile::exists(filePath)) {
                    QMessageBox::StandardButton reply = QMessageBox::question(
                        this,
                        "Ошибка",
                        QString("Файл уже существует, создать новый?\nИмя файла: %1").arg(robj.fileName),
                        QMessageBox::Yes | QMessageBox::No
                        );
                    if (reply == QMessageBox::Yes) {
                        QString uid = QString::number(QRandomGenerator::global()->bounded(0, 1000));
                        fileName = QFileInfo(robj.fileName).completeBaseName() + uid + ".c";
                        filePath = QDir::cleanPath(QFileInfo(robj.filePath).path() + "/" + fileName);
                    }
                    if (reply == QMessageBox::No) {
                        return;
                    }
                }
                bool isGood = false; // Заглушка.
                QString safeFilePath = QDir::fromNativeSeparators(robj.filePath);

                QString scriptTemplate = QString(R"(
void %1() {
    TFile *file = TFile::Open("%2");
    if (!file || file->IsZombie()) {
        std::cout << "Ошибка открытия файла!" << std::endl;
        return;
    }

    // Пиши макрос с кайфом💗 !
}
)").arg(QFileInfo(fileName).completeBaseName(), safeFilePath);


                QFile file(filePath);
                if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
                    if (file.write(scriptTemplate.toUtf8()) != -1) {
                        isGood = true;
                        Notify::Show("Макрос создан", "Макрос успешно создан и добавлен в список объктов", Notify::Ok, 6000);
                    }
                    file.close();
                }
                if (isGood) {
                    MainWindow::core()->m_filemanager.AddObject(fileName, filePath, FileManager::Macros);
                    Refresh();
                }
            });

            QAction* openEditor = menu->addAction(QStringLiteral("Открыть в редакторе"));
            openEditor->setIcon(QIcon(":/source/img/image_edit.png"));
            connect(openEditor, &QAction::triggered, this, [this]() {
                Notify::Show("В разработке...", "Ждите...",  Notify::Error);
            });
        }
        if (robj.type == FileManager::Side) {
            QAction* createRoot = create->addAction(QStringLiteral("Конвентировать в оболочку ROOT"));
            createRoot->setIcon(QIcon(":/source/img/rootIcon.ico"));
            connect(createRoot, &QAction::triggered, this, [this]() {
                Notify::Show("В разработке...", "Ждите...",  Notify::Error);
            });
        }
        connect(btn, &QPushButton::customContextMenuRequested, btn, [menu](const QPoint&) {
            menu->exec(QCursor::pos());
        });
    };

    auto attachProjectMenu = [this](QPushButton* btn, int projectIndex, const QString& filePath) {
        QMenu* menu = new QMenu(btn);
        QAction* deleteAction = menu->addAction(QStringLiteral("Закрыть"));

        connect(deleteAction, &QAction::triggered, this, [this, projectIndex, filePath]() {
            if (MainWindow::core()->m_filemanager.DelProjectObject(projectIndex, filePath))
                updateFileList(true);
        });

        connect(btn, &QPushButton::customContextMenuRequested, btn, [menu](const QPoint&) {
            menu->exec(QCursor::pos());
        });
    };

    // --- Общий список объектов -------------------------------------------
    const int objectCount = static_cast<int>(fileManager.ObjectList.size());
    for (int i = 0; i < objectCount; ++i) {
        const FileManager::RootObj obj = fileManager.ObjectList[i];
        if (!filter.isEmpty() && !obj.fileName.contains(filter, Qt::CaseInsensitive))
            continue;

        const QString text = QStringLiteral("    %1 | # %2").arg(obj.fileName).arg(i + 1);
        QPushButton* btn = makeObjectButton(obj, text, 60);
        attachObjectMenu(btn, obj);
        ui->verticalLayout_4->addWidget(btn);
    }

    // --- Панели проектов --------------------------------------------------
    const int projectCount = static_cast<int>(fileManager.ProjectList.size());
    for (int p = 0; p < projectCount; ++p) {
        const FileManager::RootProj& proj = fileManager.ProjectList[p];

        QWidget* projPanel = new QWidget();
        projPanel->setObjectName("ProjectPanel");
        projPanel->setStyleSheet(kProjectPanelStyle);
        projPanel->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);

        QVBoxLayout* mainLayout = new QVBoxLayout(projPanel);
        mainLayout->setContentsMargins(0, 0, 0, 0);
        mainLayout->setSpacing(0);

        QWidget* customHeader = new QWidget(projPanel);
        customHeader->setObjectName("ProjectHeader");
        customHeader->setStyleSheet(kProjectHeaderStyle);

        QHBoxLayout* headerLayout = new QHBoxLayout(customHeader);
        headerLayout->setContentsMargins(15, 6, 15, 6);
        headerLayout->setSpacing(8);

        QLabel* headerLabel = new QLabel(proj.projName, customHeader);
        headerLabel->setStyleSheet(
            "font-size: 14px; font-weight: bold; color: #333333;"
            " border: none; background: transparent;");
        headerLayout->addWidget(headerLabel);
        headerLayout->addStretch();


        QPushButton* addBtn = new QPushButton(customHeader);
        addBtn->setStyleSheet(kHeaderButtonStyle);
        addBtn->setIcon(QIcon(":/source/img/add.png"));
        addBtn->setIconSize(QSize(16,16));
        addBtn->setMaximumSize(QSize(16,16));
        addBtn->setFocusPolicy(Qt::NoFocus);
        headerLayout->addWidget(addBtn);

        connect(addBtn, &QPushButton::clicked, this, [this, jsonPath = proj.jsonPath]() {
            MainWindow::core()->m_filemanager.ShowFileFolder(jsonPath);
        });


        mainLayout->addWidget(customHeader);

        QTreeView* tree = new QTreeView(projPanel);
        mainLayout->addWidget(tree);
        tree->setHeaderHidden(true);
        tree->setEditTriggers(QAbstractItemView::NoEditTriggers);
        tree->setFocusPolicy(Qt::NoFocus);
        tree->setStyleSheet(kTreeStyle);
        tree->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        tree->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

        QStandardItemModel* model = new QStandardItemModel(tree);
        tree->setModel(model);

        QStandardItem* rootNode = model->invisibleRootItem();
        QStandardItem* exeBranch = new QStandardItem(QStringLiteral("Исполняемый"));
        QStandardItem* macBranch = new QStandardItem(QStringLiteral("Макрос"));
        QStandardItem* sideBranch = new QStandardItem(QStringLiteral("Внешний"));
        rootNode->appendRow(exeBranch);
        rootNode->appendRow(macBranch);
        rootNode->appendRow(sideBranch);

        auto appendProjectObjects = [&](QStandardItem* branch,
                                        const std::vector<FileManager::RootObj>& objects) -> int {
            for (const FileManager::RootObj& obj : objects) {
                QStandardItem* childItem = new QStandardItem();
                branch->appendRow(childItem);

                QPushButton* btn = makeObjectButton(obj, obj.fileName, 30);
                attachProjectMenu(btn, p, obj.filePath);
                tree->setIndexWidget(model->indexFromItem(childItem), btn);
            }
            return static_cast<int>(objects.size());
        };

        int rowCount = 3; // три ветки
        rowCount += appendProjectObjects(exeBranch, proj.exeObjList);
        rowCount += appendProjectObjects(macBranch, proj.macrosObjList);
        rowCount += appendProjectObjects(sideBranch, proj.sideObjList);

        tree->expandAll();


        const int rowHeight = 34;
        tree->setFixedHeight(rowCount * rowHeight + 2 * tree->frameWidth() + 8);

        ui->verticalLayout_4->addWidget(projPanel);
    }
}

FileManager::RootObj ListObject::getObj() {
    if (!selectedobj) {
        return FileManager::RootObj{};
    }
    return {selectedobj->fileName, selectedobj->filePath,
            static_cast<FileManager::Type>(selectedobj->type)};
}

bool ListObject::eventFilter(QObject* obj, QEvent* event) {
    if (event->type() == QEvent::MouseButtonRelease) {
        QMouseEvent* mouseEvent = static_cast<QMouseEvent*>(event);

        if (mouseEvent->button() == Qt::LeftButton) {

            QPoint globalPos = QCursor::pos();
            QPoint localPos = MainWindow::core()->m_workingArea->ui->area->mapFromGlobal(globalPos);
            bool inRect = MainWindow::core()->m_workingArea->ui->area->rect().contains(localPos);
            MainWindow::core()->DrawClue(false);

            if (inRect && btnPressed) {
                if (statusActivWidget) {
                    MainWindow::core()->tracer_file(MainWindow::core()->m_workingArea->ui->area, tempData);
                    tempData = FileManager::RootObj{};
                    statusActivWidget = false;
                } else {
                    qDebug() << "Провал: statusActivWidget равен false";
                }
                btnPressed = false;
                return true;
            }

            btnPressed = false;
        }
    }

    return QWidget::eventFilter(obj, event);
}

void ListObject::on_add_button_clicked()
{
    MainWindow::core()->m_filemanager.ShowFileFolder();
}

void ListObject::on_update_button_clicked()
{
    Refresh();
}

void ListObject::on_delete_button_clicked()
{
    if (!selectedobj) return;

    FileManager& fileManager = MainWindow::core()->m_filemanager;
    const int index = fileManager.getIndexElement(getObj());
    qDebug() << index;

    if (index >= 0)
        fileManager.DelObject(index);

    Refresh();
    ui->widget->hide();
    delete selectedobj;
    selectedobj = nullptr;
}

QWidget* ListObject::getWidget() {
    return ui->area;
}

void ListObject::Refresh() {
    updateFileList(true);
}

void ListObject::on_create_button_clicked()
{

}
