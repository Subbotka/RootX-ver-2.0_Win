#include "Models/Head/Object/macros.h"
#include "Models/Head/ConsoleArea.h"
#include "Models/Head/htmltooltip.h"
#include "ui_macros.h"


Macros::Macros(FileManager::RootObj obj, QWidget *parent, MainWindow *mainwindow) :
    QWidget(parent),
    ui(new Ui::Macros),
    RObject(obj, false),
    m_mainwindow(mainwindow),
    file(nullptr)
{
    ui->setupUi(this);
    new HtmlToolTip(ui->button_info, "qrc:/source/webside/tooltips/macros.html");
    QString content;
    QFile srcFile(obj.filePath);
    if (srcFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&srcFile);
        in.setEncoding(QStringConverter::Utf8);
        content = in.readAll();
    } else {
        qWarning() << "Не удалось открыть файл:" << obj.filePath;
        content = "// Ошибка: Не удалось загрузить файл\n// " + obj.filePath;
    }
    codeEditor = new CodeArea();
    codeEditor->setupContent(content);
    ui->verticalLayout_2->addWidget(codeEditor);
}

Macros::~Macros() {
    delete ui;
}

void Macros::on_pushButton_clicked()
{
    if (!m_mainwindow || !m_mainwindow->m_consoleArea)
        return;

    QFile outFile(obj.filePath);
    if (outFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        const QByteArray contentBytes = codeEditor->getCodeEditor()->get_text_range(0, codeEditor->getCodeEditor()->textLength());
        outFile.write(contentBytes);
        outFile.close();
    } else {
        qWarning() << "Не удалось открыть файл:" << obj.filePath;
    }

    m_mainwindow->m_consoleArea->CreatePost(obj.filePath, m_mainwindow->m_consoleDock);
}