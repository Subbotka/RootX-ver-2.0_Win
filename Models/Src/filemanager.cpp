#include "Models/Head/filemanager.h"
#include <QFileDialog>
#include <QFileInfo>
#include <QDebug>
#include <QDir>
#include <QStringList>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QByteArray>
#include <algorithm>
#include "Models/Head/BaseMenu.h"
#include <QFileSystemWatcher>
#include <QObject>
#include <QThread>
#include "Models/Head/mainwindow.h"
#include "Models/Head/listobject.h"

namespace {

// Имя папки проекта для каждого типа объекта.
QString projectCategoryForType(FileManager::Type type)
{
    switch (type) {
    case FileManager::Executable:
        return QStringLiteral("Executable");
    case FileManager::Side:
        return QStringLiteral("Side");
    case FileManager::Macros:
        return QStringLiteral("Macros");
    default:
        return QString();
    }
}

// Рядом с .json всегда должны существовать папки категорий.
// Если их нет — создаём.
bool ensureProjectFolders(const QString& projectDirPath)
{
    if (projectDirPath.isEmpty())
        return false;

    QDir projectDir(projectDirPath);
    if (!projectDir.exists() && !projectDir.mkpath(QStringLiteral("."))) {
        qWarning() << "Не удалось создать папку проекта:" << projectDirPath;
        return false;
    }

    const QStringList categories = QStringList()
        << QStringLiteral("Executable")
        << QStringLiteral("Side")
        << QStringLiteral("Macros");

    for (const QString& category : categories) {
        if (!projectDir.exists(category) && !projectDir.mkpath(category)) {
            qWarning() << "Не удалось создать папку категории:" << category;
            return false;
        }
    }

    return true;
}

} // namespace

FileManager::FileManager() {
    watcher = new QFileSystemWatcher();
    QObject::connect(watcher, &QFileSystemWatcher::fileChanged, [this](const QString &path) {

        QThread::msleep(50);
        QFileInfo fileInfo(path);
        QString freshPath = fileInfo.absoluteFilePath();
        if (freshPath.isEmpty()) {
            freshPath = QDir::cleanPath(path);
        }

        qDebug() << "[FileManager] fileChanged:" << path << "->" << freshPath;
        this->onFileChanged(path, freshPath);
    });
}

bool FileManager::ShowFileFolder(const QString &jsonPath) {
    QString filter = "Все файлы (*.root *.c *.cpp *.json *.csv);;"
                     "Файлы аналитики (*.root *.json);;"
                     "ROOT файлы (*.root);;"
                     "JSON файлы (*.json);;"
                     "CSV файлы (*.csv);;"
                     "Макрос файлы (*.cpp *.c)";

    QString fileName = QFileDialog::getOpenFileName(
        nullptr,
        "Открыть файл проекта или данных",
        "",
        filter
        );

    if (fileName.isEmpty()) return false;
    QFileInfo fileInfo(fileName);
    QString extension = fileInfo.suffix().toLower();
    QString pureName = fileInfo.fileName();

    qDebug() << "Выбран файл:" << pureName << "Расширение:" << extension << "ProjectPath " << jsonPath;
    if (extension == "root") {
        if (!jsonPath.isEmpty()) {
            AddObject(pureName, fileName, Executable, jsonPath);
            return true;
        }
        AddObject(pureName, fileName, Executable);
        QDate date = QDate::currentDate();
        BaseMenu::WriteDataFile(pureName, fileName, date.toString(), "Исполняемый файл");
        return true;
    }
    else if (extension == "json") {
        QFile file(fileName);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            qWarning() << "Не удалось открыть JSON файл для чтения";
            return true;
        }

        QString content = QString::fromUtf8(file.readAll());
        file.close();
        AddProject(fileName);
        QDate date = QDate::currentDate();
        BaseMenu::WriteDataFile(pureName, fileName, date.toString(), "Проект");
        return true;
    }
    else if (extension == "csv") {
        if (!jsonPath.isEmpty()) {
            AddObject(pureName, fileName, Side, jsonPath);
            return true;
        }
        AddObject(pureName, fileName, Side);
        QDate date = QDate::currentDate();
        BaseMenu::WriteDataFile(pureName, fileName, date.toString(), "Внешний файл");
        return true;
    }
    else if (extension == "c" || extension == "cpp") {
        if (!jsonPath.isEmpty()) {
            AddObject(pureName, fileName, Macros, jsonPath);
            return true;
        }
        AddObject(pureName, fileName, Macros);
        QDate date = QDate::currentDate();
        BaseMenu::WriteDataFile(pureName, fileName, date.toString(), "Макрос файл");
        return true;
    }
    else {
        qWarning() << "Критическая ошибка: Выбран неподдерживаемый формат файла!";
        return false;
    }
    return false;
}

void FileManager::AddObject(const QString &fileName, const QString &filePath, const Type &type, const QString &jsonFile) {
    if (!jsonFile.isEmpty()) {
        const QFileInfo sourceInfo(filePath);
        if (!sourceInfo.exists() || !sourceInfo.isFile()) {
            qWarning() << "AddObject: файл не найден:" << filePath;
            return;
        }

        const QFileInfo projectInfo(jsonFile);
        QString jsonPath;
        QString projectDirPath;
        if (projectInfo.isDir()) {
            projectDirPath = projectInfo.absoluteFilePath();
            const QStringList jsonFiles = QDir(projectDirPath).entryList(
                QStringList() << "*.json", QDir::Files, QDir::Name);
            if (!jsonFiles.isEmpty())
                jsonPath = QDir(projectDirPath).filePath(jsonFiles.first());
        } else {
            jsonPath = projectInfo.absoluteFilePath();
            projectDirPath = projectInfo.absolutePath();
        }

        const QString categoryKey = projectCategoryForType(type);
        if (categoryKey.isEmpty()) {
            qWarning() << "AddObject: этот тип объекта не относится к проекту";
            return;
        }
        if (!ensureProjectFolders(projectDirPath)) {
            qWarning() << "AddObject: не удалось подготовить папки проекта:" << projectDirPath;
            return;
        }
        const QString destinationPath = QDir::cleanPath(
            QDir(QDir(projectDirPath).filePath(categoryKey)).filePath(sourceInfo.fileName()));

        const QString sourcePath = QDir::cleanPath(sourceInfo.absoluteFilePath());
        const QString canonicalSource = sourceInfo.canonicalFilePath();
        const QString canonicalDestination = QFileInfo(destinationPath).canonicalFilePath();

        const bool sameFile = !canonicalSource.isEmpty()
            && !canonicalDestination.isEmpty()
            && canonicalSource.compare(canonicalDestination, Qt::CaseInsensitive) == 0;

        if (!sameFile) {
            if (QFile::exists(destinationPath) && !QFile::remove(destinationPath)) {
                qWarning() << "AddObject: не удалось перезаписать файл:" << destinationPath;
                return;
            }
            if (!QFile::copy(sourcePath, destinationPath)) {
                qWarning() << "AddObject: не удалось скопировать файл:"
                           << sourcePath << "->" << destinationPath;
                return;
            }
        }
        const QString relativePath = categoryKey + "/" + sourceInfo.fileName();
        bool jsonUpdated = false;

        if (!jsonPath.isEmpty()) {
            QFile file(jsonPath);
            if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
                qWarning() << "AddObject: не удалось открыть JSON:" << jsonPath;
            } else {
                const QByteArray jsonData = file.readAll();
                file.close();

                QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonData);
                if (jsonDoc.isNull() || !jsonDoc.isObject()) {
                    qWarning() << "AddObject: невалидный JSON:" << jsonPath;
                } else {
                    QJsonObject rootObject = jsonDoc.object();
                    QJsonArray objectsArray = rootObject["Objects"].toArray();

                    QJsonObject projectObject = objectsArray.isEmpty()
                        ? QJsonObject()
                        : objectsArray.at(0).toObject();

                    QJsonObject categoryObj = projectObject[categoryKey].toObject();
                    QJsonArray filesArray = categoryObj["Files"].toArray();

                    const QString cleanRelative = QDir::cleanPath(relativePath);
                    bool alreadyExists = false;
                    for (const QJsonValue& value : filesArray) {
                        const QString storedPath = value.toString();
                        if (QDir::cleanPath(storedPath) == cleanRelative
                            || QDir::cleanPath(QDir(projectDirPath).filePath(storedPath)) == destinationPath) {
                            alreadyExists = true;
                            break;
                        }
                    }

                    if (alreadyExists) {
                        qDebug() << "AddObject: файл уже есть в категории" << categoryKey;
                    } else {
                        filesArray.append(relativePath);
                        categoryObj["Files"] = filesArray;
                        projectObject[categoryKey] = categoryObj;

                        if (objectsArray.isEmpty())
                            objectsArray.append(projectObject);
                        else
                            objectsArray.replace(0, projectObject);
                        rootObject["Objects"] = objectsArray;

                        if (file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
                            file.write(QJsonDocument(rootObject).toJson(QJsonDocument::Indented));
                            file.close();
                            jsonUpdated = true;
                        } else {
                            qWarning() << "AddObject: не удалось записать JSON:" << jsonPath;
                        }
                    }
                }
            }
        }

        const QString cleanJsonPath = QDir::cleanPath(jsonPath);
        for (RootProj& project : ProjectList) {
            if (QDir::cleanPath(project.jsonPath) != cleanJsonPath)
                continue;

            std::vector<RootObj>* objects = nullptr;
            switch (type) {
            case FileManager::Executable:
                objects = &project.exeObjList;
                break;
            case FileManager::Side:
                objects = &project.sideObjList;
                break;
            case FileManager::Macros:
                objects = &project.macrosObjList;
                break;
            default:
                break;
            }
            if (!objects)
                break;

            const RootObj newObject(sourceInfo.fileName(), destinationPath, type);
            const auto existing = std::find_if(objects->begin(), objects->end(),
                                               [&destinationPath](const RootObj& obj) {
                                                   return QDir::cleanPath(obj.filePath) == destinationPath;
                                               });
            if (existing != objects->end())
                *existing = newObject;
            else
                objects->push_back(newObject);
            break;
        }

        if (jsonUpdated)
            qDebug() << "AddObject:" << relativePath << "добавлен в проект" << jsonPath;

        ++Revision;
        return;
    }
    RootObj obj = {fileName, filePath, type};
    const int existingIndex = getIndexElement(obj);
    if (existingIndex >= 0)
        DelObject(existingIndex);

    ObjectList.push_back(obj);
    if (!watcher->files().contains(obj.filePath))
        watcher->addPath(obj.filePath);

    ObjDataCount = static_cast<int>(ObjectList.size());
    ++Revision;

    qDebug() << "List Add Obj" << "\n";
    for (int i = 0; i < static_cast<int>(ObjectList.size()); ++i) {
        qDebug() << ObjectList[i].fileName <<  i <<   "\n";
    }
}
void FileManager::onFileChanged(const QString &oldPath, const QString &freshPath) {
    const QString oldNorm = QDir::cleanPath(oldPath);
    const QString freshNorm = QDir::cleanPath(freshPath.isEmpty() ? oldPath : freshPath);


    for (size_t i = 0; i < ObjectList.size(); ++i) {
        if (QDir::cleanPath(ObjectList[i].filePath) == oldNorm) {
            if (QFileInfo(freshNorm).exists()) {
                if (oldNorm != freshNorm) {
                    if (watcher->files().contains(ObjectList[i].filePath)) {
                        watcher->removePath(ObjectList[i].filePath);
                    }
                    ObjectList[i].filePath = freshNorm;
                    ++Revision;
                }
                if (!watcher->files().contains(ObjectList[i].filePath)) {
                    watcher->addPath(ObjectList[i].filePath);
                }
                return;
            } else {
                if (watcher->files().contains(ObjectList[i].filePath)) {
                    watcher->removePath(ObjectList[i].filePath);
                }
                DelObject(getIndexElement(ObjectList[i]));
                QMessageBox::warning(nullptr, "Внимание", oldPath + "\nЭтот файл был удалён или перемещён и больше не отслеживается");
                MainWindow::core()->m_listObj->Refresh();
                return;
            }
        }
    }



    if (QFileInfo(freshNorm).exists() && !watcher->files().contains(freshNorm)) {
        watcher->addPath(freshNorm);
        return;
    }
    QMessageBox::warning(nullptr, "Внимание", oldPath + "\nЭтот файл больше не отслеживается т.к был изменён извне");
    MainWindow::core()->m_listObj->Refresh();
}



void FileManager::DelObject(int index, const QString &jsonFile) {
    if (!jsonFile.isEmpty())
        return;

    if (index < 0 || index >= static_cast<int>(ObjectList.size())) {
        qWarning() << "DelObject: неверный индекс" << index;
        return;
    }

    qDebug() << "Объект удаляется из общего списка";
    const QString path = ObjectList[index].filePath;
    if (watcher->files().contains(path))
        watcher->removePath(path);

    ObjectList.erase(ObjectList.begin() + index);
    ObjDataCount = static_cast<int>(ObjectList.size());
    ++Revision;

    qDebug() << "List Dell Obj" << "\n";
    for (int i = 0; i < static_cast<int>(ObjectList.size()); ++i) {
        qDebug() << ObjectList[i].fileName <<  i <<   "\n";
    }
}
int FileManager::getIndexElement(RootObj obj){
    for (int i = 0; i < ObjectList.size(); i +=1) {
        if (QDir::cleanPath(obj.filePath) == QDir::cleanPath(ObjectList[i].filePath)) {
            return i;
        }
    }
    return -1;
}
bool FileManager::isThere(RootObj obj) {

    for (int i = 0; i < ObjectList.size(); i +=1) {
        if (QDir::cleanPath(obj.filePath) == QDir::cleanPath(ObjectList[i].filePath)) {
            return true;
        }
    }
    return false;
}

bool isValidFile(const QString &fullPath) {
    QFileInfo fileInfo(fullPath);


    if (!fileInfo.exists()) {
        qDebug() << "Ошибка: Файл не существует по пути:" << fullPath;
        return false;
    }


    if (!fileInfo.isFile()) {
        qDebug() << "Ошибка: Указанный путь ведет к папке, а не к файлу!";
        return false;
    }

    QFile file(fullPath);
    if (file.open(QIODevice::ReadOnly)) {
        file.close();
        return true;
    } else {
        return false;
    }
}
void FileManager::AddProject(const QString& projectPath) {
    // В проект могут передать как сам .json, так и папку проекта
    // (так делает BaseMenu после создания нового проекта).
    QString jsonFile = projectPath;
    const QFileInfo projectInfo(projectPath);
    if (projectInfo.isDir()) {
        const QStringList candidates = QDir(projectPath).entryList(
            QStringList() << "*.json", QDir::Files, QDir::Name);
        if (candidates.isEmpty()) {
            qWarning() << "В папке проекта нет JSON-файла:" << projectPath;
            return;
        }
        jsonFile = QDir(projectPath).filePath(candidates.first());
    }

    // Папки категорий должны существовать рядом с .json.
    if (!ensureProjectFolders(QFileInfo(jsonFile).absolutePath()))
        qWarning() << "AddProject: не удалось создать папки категорий для" << jsonFile;

    // Дальше работаем с абсолютным путём, чтобы сравнение проектов было надёжным.
    jsonFile = QFileInfo(jsonFile).absoluteFilePath();
    const QString cleanJsonPath = QDir::cleanPath(jsonFile);
    for (const RootProj& project : ProjectList) {
        if (QDir::cleanPath(project.jsonPath) == cleanJsonPath) {
            qWarning() << "Проект уже загружен:" << jsonFile;
            return;
        }
    }

    QFile file(jsonFile);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Не удалось открыть файл проекта:" << jsonFile;
        return;
    }
    const QByteArray jsonData = file.readAll();
    file.close();

    const QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonData);
    if (jsonDoc.isNull() || !jsonDoc.isObject()) {
        qWarning() << "Ошибка: Невалидный JSON в файле" << jsonFile;
        return;
    }

    const QJsonObject rootObject = jsonDoc.object();
    QString localProjectPath = rootObject["Path"].toString();
    if (localProjectPath.endsWith('/') || localProjectPath.endsWith('\\'))
        localProjectPath.chop(1);

    RootProj newProject;
    newProject.projName = rootObject["ProjectName"].toString();
    newProject.jsonPath = jsonFile;

    if (newProject.projName.isEmpty())
        newProject.projName = QFileInfo(jsonFile).completeBaseName();

    const auto appendFiles = [&](const QJsonArray& files,
                                 const QStringList& extensions,
                                 FileManager::Type type,
                                 std::vector<RootObj>& target) {
        for (const QJsonValue& value : files) {
            const QString relativePath = value.toString();
            if (relativePath.isEmpty())
                continue;

            const QString fullPath = QDir(localProjectPath).filePath(relativePath);
            if (!isValidFile(fullPath))
                continue;

            const QFileInfo fileInfo(fullPath);
            const QString extension = fileInfo.suffix().toLower();
            if (!extensions.contains(extension))
                continue;

            RootObj newObj;
            newObj.fileName = fileInfo.fileName();
            newObj.filePath = QDir::cleanPath(fullPath);
            newObj.type = type;
            target.push_back(newObj);
        }
    };

    const QJsonArray objectsArray = rootObject["Objects"].toArray();
    for (const QJsonValue& value : objectsArray) {
        const QJsonObject currentObject = value.toObject();

        const QJsonObject executableObj = currentObject["Executable"].toObject();
        appendFiles(executableObj["Files"].toArray(),
                    QStringList() << "root",
                    FileManager::Executable, newProject.exeObjList);

        const QJsonObject sideObj = currentObject["Side"].toObject();
        appendFiles(sideObj["Files"].toArray(),
                    QStringList() << "csv",
                    FileManager::Side, newProject.sideObjList);

        const QJsonObject macrosObj = currentObject["Macros"].toObject();
        appendFiles(macrosObj["Files"].toArray(),
                    QStringList() << "c" << "cpp",
                    FileManager::Macros, newProject.macrosObjList);
    }

    ProjectList.push_back(newProject);
    ProjDataCount = static_cast<int>(ProjectList.size());
    ++Revision;
}

bool FileManager::DelProjectObject(int projectIndex, const QString& filePath) {
    if (projectIndex < 0 || projectIndex >= static_cast<int>(ProjectList.size()))
        return false;

    RootProj& project = ProjectList[projectIndex];
    const QString target = QDir::cleanPath(filePath);

    const auto removeFrom = [&target](std::vector<RootObj>& objects) -> bool {
        const auto it = std::find_if(objects.begin(), objects.end(),
                                     [&target](const RootObj& obj) {
                                         return QDir::cleanPath(obj.filePath) == target;
                                     });
        if (it == objects.end())
            return false;
        objects.erase(it);
        return true;
    };

    const bool removed = removeFrom(project.exeObjList)
                      || removeFrom(project.sideObjList)
                      || removeFrom(project.macrosObjList);

    if (removed)
        ++Revision;

    return removed;
}
void moveFile(const QString &oldPath, const QString &newFolder) {
    if (QFile::rename(oldPath, newFolder)) {
        qDebug() << "Файл успешно переброшен!";
    } else {
        qDebug() << "Ошибка переноса. Проверьте пути, или не открыт ли файл.";
    }
}

void FileManager::CreateFolder(QString path) {
    QFileInfo info(path);
    QString fileName = info.fileName();
    if (!fileName.isEmpty() && fileName.contains('.')) {
        path = QDir::cleanPath(info.absolutePath() + "/" + info.baseName());
    } else {
        path = QDir::cleanPath(path);
    }
    QDir dir;
    if (!dir.exists(path)) {
        if (dir.mkpath(path)) {
            qDebug() << "Папка успешно создана:" << path; // Создаст /home/.../Документы/titanc
        } else {
            qDebug() << "Не удалось создать папку:" << path;
        }
    } else {
        qDebug() << "Папка уже существует:" << path;
    }
}





