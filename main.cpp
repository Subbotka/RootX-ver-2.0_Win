#include "Models/Head/mainwindow.h"
#include "Models/Head/loading.h"
#include <QApplication>
#include <QGuiApplication>
#include "TApplication.h"
#include <QSplashScreen>
#include <QSettings>

int main(int argc, char *argv[])
{
    QCoreApplication::setOrganizationName("DataTreeCorporation");
    QCoreApplication::setApplicationName("RootX");
    QApplication qtApp(argc, argv);
    Q_INIT_RESOURCE(KodoTermThemes);

    // int root_argc = 2;
    // char* root_argv[] = { argv[0], (char*)"-b", nullptr };
    // TApplication *app = new TApplication("uno", &root_argc, root_argv);
    MainWindow w;


    QStringList args = qtApp.arguments();
    if (args.size() > 1) {
        QString filePath = args.at(1);
        QFileInfo fileInfo(filePath);
        QString fileName = fileInfo.fileName();
        QString extension = fileName.section('.', -1);

        if (extension == "root") {
            w.m_filemanager.AddObject(fileName,filePath, FileManager::Executable);
        }
        else if (extension == "json") {
            w.m_filemanager.AddProject(filePath);
        }
        else if (extension == "csv") {
            w.m_filemanager.AddObject(fileName,filePath, FileManager::Side);
        }
        else if (extension == "c" || extension == "cpp" || extension == "C") {
            w.m_filemanager.AddObject(fileName,filePath, FileManager::Macros);
        }
    }



    QSettings::setDefaultFormat(QSettings::IniFormat);
    QSettings settings;

    bool IsFirstStart = settings.value("first_run", true).toBool();
    if (IsFirstStart) {
        settings.setValue("first_run", false);
        settings.sync();
    }

    Loading *loadingScreen = new Loading(&w, nullptr);
    loadingScreen->Draw(2, IsFirstStart);

    return qtApp.exec();
}