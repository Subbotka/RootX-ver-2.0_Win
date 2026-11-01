#include "Models/Head/basemenu.h"
#include "Models/Head/tooltabbar.h"
#include "ui_basemenu.h"
#include "ui_tooltabbar.h"
#include "ui_mainwindow.h"
#include <QListWidget>
#include <QTimer>
#include <QLineEdit>
#include <QFile>
#include <QTextStream>
#include <TFile.h>

namespace {

void ClearLayout(QLayout *layout)
{
    if (!layout)
        return;

    while (QLayoutItem *item = layout->takeAt(0)) {
        if (QWidget *w = item->widget()) {
            w->hide();
            w->deleteLater();
        } else if (QLayout *child = item->layout()) {
            ClearLayout(child);
        }

        delete item;
    }
}

} // namespace

BaseMenu::BaseMenu(QWidget *parent, ToolTabBar *tabmenu)
    : QWidget(parent)
    , ui(new Ui::BaseMenu)
    , m_tooltabmenu(tabmenu)
{
    ui->setupUi(this);
    SetTreeDataFile();
}

BaseMenu::~BaseMenu()
{
    delete ui;
}

void BaseMenu::SetTreeDataFile() {

    QString dataFileName = QCoreApplication::applicationDirPath() + "/dataobjandproj.ini";
    QSettings settings(dataFileName, QSettings::IniFormat);

    QStringList itemsList = settings.childGroups();
    std::reverse(itemsList.begin(), itemsList.end());

    for (const QString &uid : itemsList) {
        QTreeWidgetItem *items = new QTreeWidgetItem(ui->treeWidget);
        settings.beginGroup(uid);
        QString name = settings.value("name").toString();
        QString path = settings.value("path").toString();
        QString date = settings.value("date").toString();
        QString type = settings.value("type").toString();

        items->setText(0, name);
        items->setText(1, date);
        items->setText(2, type);
        items->setText(3, path);

        QString extension = name.section('.', -1);
        if (extension == "root") {
            items->setIcon(0, QIcon(":/source/img/rootIcon.ico"));
        }
        else if (extension == "c" || extension == "C" || extension == "cpp") {
            items->setIcon(0, QIcon(":/source/img/page_white_c.png"));
        }
        else if (extension == "csv") {
            items->setIcon(0, QIcon(":/source/img/database_table.png"));
        }
        else if (extension == "json") {
            items->setIcon(0, QIcon(":/source/img/folder.png"));
        }
        else {
            items->setIcon(0, QIcon(":/source/img/exclamation.png"));
        }
        settings.endGroup();
    }
}


void BaseMenu::WriteDataFile(QString nameFile, QString pathFile, QString dataOpenFile, QString TypeFile) {

    QString dataFileName = QCoreApplication::applicationDirPath() + "/dataobjandproj.ini";
    QSettings settings(dataFileName, QSettings::IniFormat);

    QString newUID = QUuid::createUuid().toString();
    settings.setValue(newUID + "/name", nameFile);
    settings.setValue(newUID + "/path", pathFile);
    settings.setValue(newUID + "/date", dataOpenFile);
    settings.setValue(newUID + "/type", TypeFile);
}

void BaseMenu::on_treeWidget_itemClicked(QTreeWidgetItem *item, int column)
{
    if (!m_tooltabmenu) return;

    QString extension = item->text(0).section('.', -1);
    if (extension == "root") {
        qDebug() << "Открытие через меню";
        m_tooltabmenu->m_mainwindow->m_filemanager.AddObject(item->text(0), item->text(3), FileManager::Executable);
    }
    else if (extension == "json") {
        qDebug() << "Открытие через меню";
        QFile file(item->text(3));
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            qWarning() << "Не удалось открыть JSON файл для чтения";

        }
        QString content = QString::fromUtf8(file.readAll());
        file.close();
        m_tooltabmenu->m_mainwindow->m_filemanager.AddProject(item->text(3));

    }
    else if (extension == "csv") {
        m_tooltabmenu->m_mainwindow->m_filemanager.AddObject(item->text(0), item->text(3),  FileManager::Side);
    }
    else if (extension == "c" || extension == "cpp" || extension == "C") {
        m_tooltabmenu->m_mainwindow->m_filemanager.AddObject(item->text(0), item->text(3),  FileManager::Macros);
    }
    m_tooltabmenu->ui->tabWidget->setCurrentIndex(1);
    m_tooltabmenu->m_mainwindow->ui->mainborder->show();
    this->close();
}

void BaseMenu::ShowCreatedWidget(bool marker) {
    QWidget* w = this->findChild<QWidget*>("creator_widget");

    if (!marker) {
        if (w) delete w;
        ui->fillwidget->show();
        ui->leftwidget->show();
        return;
    }
    ui->fillwidget->hide();
    ui->leftwidget->hide();

    QWidget *fill = new QWidget(this);
    fill->setStyleSheet("background-color:#FFFAED;");
    fill->setObjectName("creator_widget");
    ui->horizontalLayout_2->addWidget(fill);

    fill->show();

    Create(WeChoose);

}


void BaseMenu::on_open_button_clicked()
{
    if (!m_tooltabmenu) return;

    if (m_tooltabmenu->m_mainwindow->m_filemanager.ShowFileFolder()) {
        m_tooltabmenu->ui->tabWidget->setCurrentIndex(1);
        m_tooltabmenu->m_mainwindow->ui->mainborder->show();
        this->close();
    }
}

void BaseMenu::Create(StageCreate stage, FileManager::Type type) {
    QWidget* fill = this->findChild<QWidget*>("creator_widget");
    if (!fill) {
        ShowCreatedWidget(false);
        return;
    }


    QWidget* main = fill->findChild<QWidget*>("mainWidget");
    QGridLayout* fillLayout = qobject_cast<QGridLayout*>(fill->layout());
    if (!main) {
        if (fillLayout) delete fillLayout;

        fillLayout = new QGridLayout(fill);
        fillLayout->setContentsMargins(0, 0, 0, 0);
        fillLayout->setSpacing(0);

        main = new QWidget(fill);
        main->setObjectName("mainWidget");
        main->setStyleSheet(
            "#mainWidget { background-color: #FFFAED; border: 1px solid #DCDCDC; border-radius: 8px; }"
            "QLabel, QListWidget { background: transparent; border: none; }"
            "QListWidget::item:hover {"
            "  background: #FFF1B4;"
            "  border: none;"
            "}"
            "QListWidget::item:selected, QListWidget::item:selected:active {"
            "  background: #FFF1B4;"
            "  border: none;"
            "  color: #000000;"
            "}"
            );


        fillLayout->addWidget(main, 1, 1);

        // Настройка пропорций (50% экрана)
        fillLayout->setRowStretch(0, 1);
        fillLayout->setRowStretch(1, 3);
        fillLayout->setRowStretch(2, 1);
        fillLayout->setColumnStretch(0, 1);
        fillLayout->setColumnStretch(1, 3);
        fillLayout->setColumnStretch(2, 1);

        QVBoxLayout* mainLayout = new QVBoxLayout(main);
        mainLayout->setObjectName("mainVerticalLayout");
        mainLayout->setContentsMargins(5, 5, 5, 5);

        QLabel *title = new QLabel(main);
        title->setObjectName("mainTitleLabel");

        QFont titleFont = title->font();
        titleFont.setBold(true);
        titleFont.setPointSize(12);
        title->setFont(titleFont);

        mainLayout->addWidget(title, 0, Qt::AlignLeft | Qt::AlignTop);
        main->show();
    }


    QVBoxLayout* mainLayout = qobject_cast<QVBoxLayout*>(main->layout());
    QLabel* title = main->findChild<QLabel*>("mainTitleLabel");


    if (mainLayout) {
        while (mainLayout->count() > 1) {
            QLayoutItem *item = mainLayout->takeAt(mainLayout->count() - 1);
            if (!item)
                break;

            if (QWidget *w = item->widget()) {
                w->hide();
                w->deleteLater();
            } else if (QLayout *child = item->layout()) {
                ClearLayout(child);
            }
            // Для вложенного layout item == child: удаляем один раз, здесь.
            delete item;
        }
    }
    QString buttonStyle =
        "QPushButton {"
        "  background-color: #868789;"
        "  border: 1px solid #757678;"
        "  border-radius: 4px;"
        "  text-align: left;"
        "  padding: 6px 12px;"
        "  font-size: 14px;"
        "  font-weight: bold;"
        "  color: #FFFFFF;"
        "}"
        "QPushButton:hover { background-color: #757678; }"
        "QPushButton:pressed { background-color: #636466; }";


    switch (stage) {
    case WeChoose: {
        if (title) title->setText(tr("Создание: Выбор типа"));

        QHBoxLayout* hLayout = new QHBoxLayout();
        QListWidget *listobj = new QListWidget(main);
        listobj->setIconSize(QSize(24, 24));
        listobj->setObjectName("listObj");
        listobj->setSpacing(4);
        listobj->setStyleSheet("QListWidget#listObj {border: 1px solid #DCDCDC;}");
        hLayout->addWidget(listobj);

        QPushButton* cancelBtn = new QPushButton(main);
        QPushButton* nextBtn = new QPushButton(main);
        cancelBtn->setText(tr("Отмена"));
        nextBtn->setText(tr("Выбрать"));
        cancelBtn->setStyleSheet(buttonStyle);
        nextBtn->setStyleSheet(buttonStyle);

        QHBoxLayout* buttonLayout = new QHBoxLayout();
        buttonLayout->addStretch(1);
        buttonLayout->addWidget(cancelBtn);
        buttonLayout->addWidget(nextBtn);

        QLabel *desc = new QLabel(main);
        desc->setAlignment(Qt::AlignTop | Qt::AlignLeft);
        desc->setWordWrap(true);
        hLayout->addWidget(desc);

        hLayout->setStretch(0, 4);
        hLayout->setStretch(1, 6);

        QIcon iconRoot(":/source/img/rootIcon.ico");
        listobj->addItem(new QListWidgetItem(iconRoot, tr("Root")));
        QIcon iconMacros(":/source/img/page_white_c.png");
        listobj->addItem(new QListWidgetItem(iconMacros, tr("Macros")));
        QIcon iconProject = main->style()->standardIcon(QStyle::SP_DirIcon);
        listobj->addItem(new QListWidgetItem(iconProject, tr("Проект")));


        connect(listobj, &QListWidget::itemClicked, this, [this, listobj, desc](QListWidgetItem *item) {
            int index = listobj->row(item);
            switch (index) {
            case 0:
                desc->setText(tr("Здесь, вообще-то, так-то, на минуточку должно быть описание Root Cern"));
                break;
            case 1:
                desc->setText(tr("Здесь, вообще-то, так-то, на минуточку должно быть описание Макросов"));
                break;
            case 2:
                desc->setText(tr("Здесь, вообще-то, так-то, на минуточку должно быть описание Проекта"));
                break;
            default:
                break;
            }
        });

        connect(nextBtn, &QPushButton::clicked, this, [this, listobj]() {
            if (!listobj->currentItem())
                return;

            int selected = listobj->currentRow();
            FileManager::Type type = FileManager::Zombies;
            switch (selected) {
            case 0:
                type = FileManager::Executable;
                break;
            case 1:
                type = FileManager::Macros;
                break;
            case 2:
                type = FileManager::Project;
                break;
            default:
                return;
            }

            Create(Placement, type);

        });

        connect(cancelBtn, &QPushButton::clicked, this, [this]() {
            QTimer::singleShot(0, this, [this]() {
                ShowCreatedWidget(false);
            });
        });

        mainLayout->addLayout(hLayout, 0);
        mainLayout->addStretch(1);
        mainLayout->addLayout(buttonLayout);
        break;
    }

    case Placement: {
        if (type == FileManager::Zombies) return;
        if (title) title->setText(tr("Создание: Выбор расположения"));

        QVBoxLayout *VLayout = new QVBoxLayout();
        VLayout->setContentsMargins(10, 10, 10, 10);
        VLayout->setSpacing(12);

        QLabel *desc = new QLabel(main);
        desc->setAlignment(Qt::AlignCenter);
        desc->setWordWrap(true);
        desc->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Expanding);

        VLayout->addWidget(desc, 1);
        VLayout->addSpacing(20);

        QHBoxLayout *HLayoutBoxName = new QHBoxLayout();
        QLabel *nameObj = new QLabel(main);
        nameObj->setText("Название: ");
        QLineEdit *nameEdit = new QLineEdit(main);
        nameEdit->setMaxLength(25);
        nameEdit->setPlaceholderText("Укажите название");
        HLayoutBoxName->addWidget(nameObj);
        HLayoutBoxName->addWidget(nameEdit, 1);

        QPushButton* cancelBtn = new QPushButton(main);
        QPushButton* nextBtn = new QPushButton(main);
        cancelBtn->setText(tr("Назад"));
        nextBtn->setText(tr("Выбрать"));
        cancelBtn->setStyleSheet(buttonStyle);
        nextBtn->setStyleSheet(buttonStyle);

        QHBoxLayout* buttonLayout = new QHBoxLayout();
        buttonLayout->addStretch(1);
        buttonLayout->addWidget(cancelBtn);
        buttonLayout->addWidget(nextBtn);


        QHBoxLayout *HLayoutBoxPath = new QHBoxLayout();
        QLabel *pathObj = new QLabel(main);
        pathObj->setText("Путь: ");
        QLineEdit *pathEdit = new QLineEdit(main);
        pathEdit->setPlaceholderText("Укажите путь до папки");
        HLayoutBoxPath->addWidget(pathObj);
        HLayoutBoxPath->addWidget(pathEdit, 1);
        QPushButton *selPath = new QPushButton(main);
        selPath->setMaximumSize(QSize(32,32));
        selPath->setText("///");
        HLayoutBoxPath->addWidget(selPath);

        QHBoxLayout *HLayoutBoxLog = new QHBoxLayout();
        QLabel *icon = new QLabel(main);
        icon->setPixmap(QPixmap(":/source/img/exclamation.png").scaled(16, 16, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        icon->setFixedSize(16, 16);
        HLayoutBoxLog->addWidget(icon);

        QLabel *text = new QLabel(main);
        text->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        text->setStyleSheet("background-color: #FFE8E8;"
                            "border: 1px solid #E57373;"
                            "border-radius: 6px;"
                            "padding: 4px 8px;");
        HLayoutBoxLog->addWidget(text, 1);
        text->hide();
        icon->hide();

        VLayout->addLayout(HLayoutBoxName);
        VLayout->addLayout(HLayoutBoxPath);
        VLayout->addLayout(HLayoutBoxLog);
        VLayout->addSpacing(20);
        VLayout->addLayout(buttonLayout);

        connect(selPath, &QPushButton::clicked, this, [this, pathEdit]() {

            QString dirPath = QFileDialog::getExistingDirectory(
                this,
                tr("Выберите папку для сохранения"),
                "C:\\",
                QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks
                );

            if (!dirPath.isEmpty()) {
                pathEdit->setText(dirPath);
            }
        });
        connect(nextBtn, &QPushButton::clicked, this, [this, type, nameEdit, pathEdit, desc, text, icon]() {

            QString fileName = nameEdit->text().trimmed();
            if (fileName.isEmpty()) {
                text->show();
                icon->show();
                text->setText("Ошибка: Поле имени не должно быть пустым");
                return;
            }

            QRegularExpression regExp("^[a-zA-Z][a-zA-Z0-9_]*$");
            if (!regExp.match(fileName).hasMatch()) {
                text->show();
                icon->show();
                text->setText( "Ошибка: Разрешены только английские буквы, цифры и '_'. Начинаться должно с буквы!");
                return;
            }

            switch (type) {
            case FileManager::Executable: {
                QString filePath = QDir::cleanPath(pathEdit->text() + "/" + fileName + ".root");

                if (QFile::exists(filePath)) {
                    text->show();
                    icon->show();
                    text->setText(tr("Ошибка: Файл с таким именем уже существует в этой папке!"));
                    break;
                }

                TFile* file = TFile::Open(filePath.toLocal8Bit().constData(), "RECREATE");

                if (file && !file->IsZombie()) {
                    MainWindow::core()->m_filemanager.AddObject(fileName + ".root", filePath, FileManager::Executable);

                    if (m_tooltabmenu) {
                        m_tooltabmenu->ui->tabWidget->setCurrentIndex(1);
                        if (m_tooltabmenu->m_mainwindow && m_tooltabmenu->m_mainwindow->ui && m_tooltabmenu->m_mainwindow->ui->mainborder) {
                            m_tooltabmenu->m_mainwindow->ui->mainborder->show();
                        }
                    }

                    file->Close();
                    delete file;

                    ShowCreatedWidget(false);
                    this->close();
                    break;
                } else {
                    text->show();
                    icon->show();
                    text->setText(tr("Ошибка: Не удалось создать ROOT файл. Проверьте путь или права доступа."));
                    if (file) delete file;
                }
                break;
            }
            case FileManager::Macros: {
                QString filePath = QDir::cleanPath(pathEdit->text() + "/" + fileName + ".c");

                if (QFile::exists(filePath)) {
                    text->show();
                    icon->show();
                    text->setText(tr("Ошибка: Макрос с таким именем уже существует в этой папке!"));
                    break;
                }

                QString scriptTemplate = QString(
                                             "\nvoid %1() {\n"
                                             "    //  Пиши свои макросы с кайфом !\n"
                                             "}\n").arg(fileName);

                QFile file(filePath);
                if (file.open(QIODevice::WriteOnly | QIODevice::Text) && file.write(scriptTemplate.toUtf8()) != -1) {
                    file.close();

                    if (!m_tooltabmenu) return;
                    MainWindow::core()->m_filemanager.AddObject(fileName + ".c", filePath, FileManager::Macros);

                    m_tooltabmenu->ui->tabWidget->setCurrentIndex(1);
                    if (m_tooltabmenu->m_mainwindow && m_tooltabmenu->m_mainwindow->ui && m_tooltabmenu->m_mainwindow->ui->mainborder) {
                        m_tooltabmenu->m_mainwindow->ui->mainborder->show();
                    }

                    ShowCreatedWidget(false);
                    this->close();
                    break;
                } else {
                    text->show();
                    icon->show();
                    text->setText(tr("Ошибка: Не удалось создать файл макроса. Проверьте путь."));
                }
                break;
            }

            case FileManager::Project: {
                QString projectDirPath = QDir::cleanPath(pathEdit->text() + "/" + fileName);
                QDir projectDir(projectDirPath);


                if (projectDir.exists()) {
                    text->show();
                    icon->show();
                    text->setText(tr("Ошибка: Проект с таким именем уже существует!"));
                    break;
                }

                if (!projectDir.mkpath(".")) {
                    text->show();
                    icon->show();
                    text->setText(tr("Ошибка: Не удалось создать папку проекта. Проверьте права доступа."));
                    break;
                }
                projectDir.mkdir("Executable");
                projectDir.mkdir("Side");
                projectDir.mkdir("Macros");
                QString jsonFilePath = projectDirPath + "/" + fileName + ".json";


                QString jsonTemplate = QString(
                                           "{\n"
                                           "  \"ProjectName\": \"%1\",\n"
                                           "  \"Version\": \"1.0\",\n"
                                           "  \"Path\": \"%2\",\n"
                                           "  \"Objects\": [\n"
                                           "    {\n"
                                           "      \"Executable\": {\n"
                                           "        \"Files\": []\n"
                                           "      },\n"
                                           "      \"Side\": {\n"
                                           "        \"Files\": []\n"
                                           "      },\n"
                                           "      \"Macros\": {\n"
                                           "        \"Files\": []\n"
                                           "      }\n"
                                           "    }\n"
                                           "  ]\n"
                                           "}\n").arg(fileName, projectDirPath);


                QFile file(jsonFilePath);
                if (file.open(QIODevice::WriteOnly | QIODevice::Text) && file.write(jsonTemplate.toUtf8()) != -1) {
                    file.close();

                    if (!m_tooltabmenu) return;

                    MainWindow::core()->m_filemanager.AddProject(projectDirPath);


                    m_tooltabmenu->ui->tabWidget->setCurrentIndex(1);
                    if (m_tooltabmenu->m_mainwindow && m_tooltabmenu->m_mainwindow->ui && m_tooltabmenu->m_mainwindow->ui->mainborder) {
                        m_tooltabmenu->m_mainwindow->ui->mainborder->show();
                    }

                    ShowCreatedWidget(false);
                    this->close();
                    break;
                } else {
                    text->show();
                    icon->show();
                    text->setText(tr("Ошибка: Не удалось создать файл конфигурации проекта."));
                }
                break;
            }

            default:
                break;
            }
        });
        connect(cancelBtn, &QPushButton::clicked, this, [this]() {
            Create(WeChoose);
        });
        switch (type) {
        case FileManager::Executable:
            desc->setText(tr("Здесь, вообще-то, так-то, на минуточку должно быть описание Root Cern"));
            break;
        case FileManager::Macros:
            desc->setText(tr("Здесь, вообще-то, так-то, на минуточку должно быть описание Макросов"));
            break;
        case FileManager::Project:
            desc->setText(tr("Здесь, вообще-то, так-то, на минуточку должно быть описание Проекта"));
            break;
        default:
            break;
        }
        mainLayout->addLayout(VLayout);
        break;
    }
    default:
        break;
    }
}









void BaseMenu::on_create_button_clicked()
{
    ShowCreatedWidget();
}

