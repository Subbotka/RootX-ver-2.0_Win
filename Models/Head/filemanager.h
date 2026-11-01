#ifndef FILEMANAGER_H
#define FILEMANAGER_H
#include <QString>
#include <QtGlobal>
#include <vector>
#include <QFileSystemWatcher>
class FileManager
{
public:
    enum Type {
        Executable,
        Side,
        Macros,
        Project,
        Zombies,

    };

    struct RootObj {
        QString fileName;
        QString filePath;
        Type type;
        RootObj() : type(Executable) {}
        RootObj(QString fn, QString fp, Type t) : fileName(fn), filePath(fp), type(t) {};
    };
    struct RootProj {
        QString projName;
        QString jsonPath;
        std::vector<RootObj> exeObjList;
        std::vector<RootObj> sideObjList;
        std::vector<RootObj> macrosObjList;
    };

    int ObjDataCount = 0;
    int ProjDataCount = 0;
    // Увеличивается при любом изменении ObjectList/ProjectList.
    // ListObject по нему понимает, что список нужно пересобрать.
    quint64 Revision = 0;
    std::vector<RootProj> ProjectList;
    std::vector<RootObj> ObjectList;
    void AddObject(const QString& fileName, const QString& filePath, const Type &type, const QString& jsonFile = "");
    void DelObject( int index = -1, const QString& jsonFile = "");
    void AddProject(const QString& jsonFile);
    bool DelProjectObject(int projectIndex, const QString& filePath);
    bool ShowFileFolder(const QString &jsonPath = "");
    void MoveObj(const QString oldPaths, const QString newPath);
    void CreateFolder(QString path);
    int getIndexElement(RootObj obj);
    FileManager();
private:
    QFileSystemWatcher* watcher;
    void onFileChanged(const QString &oldPath, const QString &freshPath);
    bool isThere(RootObj obj);

};

#endif // FILEMANAGER_H
