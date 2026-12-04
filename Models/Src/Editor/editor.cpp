#include "Models/Head/editor.h"
#include "Models/Head/ConsoleArea.h"
#include "Models/Head/Object/executableobjects.h"
#include "Models/Head/listobject.h"
#include "Models/Head/mainwindow.h"
#include "ui_mainwindow.h"
#include "ui_editor.h"
#include <QPushButton>
#include <QToolButton>
#include "Models/Head/notify.h"
#include <TFile.h>
#include <TKey.h>
#include <TROOT.h>
#include <TH1.h>
#include <TAxis.h>
#include <TH2.h>
#include <TH3.h>
#include <TGraph.h>
#include <TGraphErrors.h>
#include <TGraphAsymmErrors.h>
#include <TGraphBentErrors.h>
#include <TGraphPolar.h>
#include <TGraph2D.h>
#include <TGraphQQ.h>
#include <TBox.h>
#include <TEllipse.h>
#include <TArc.h>
#include <TCurlyLine.h>
#include <TCrown.h>
#include <TCanvas.h>
#include <TAttLine.h>
#include <TAttFill.h>
#include <TAttMarker.h>
#include <TAttText.h>
#include <TFrame.h>
#include <TColor.h>
#include <TF1.h>
#include <TTree.h>
#include <TBranch.h>
#include <TLeaf.h>
#include <TDirectory.h>
#include <TClass.h>
#include <TMethod.h>
#include <TMethodArg.h>
#include <TMethodCall.h>
#include <TNamed.h>
#include <TPad.h>
#include <TPaveText.h>
#include <TPaveStats.h>
#include <TPaveLabel.h>
#include <TText.h>
#include <TLegend.h>
#include <QFont>
#include <QColor>
#include <QTimer>
#include <QLayout>
#include <QProcess>
#include <QFileInfo>
#include <QFile>
#include <sstream>
#include <QSet>
#include <memory>
#include "Models/Lib/flowlayout.h"
#include "Models/Lib/QAdvanceddocking/DockManager.h"
#include "Models/Lib/QAdvanceddocking/DockAreaWidget.h"
#include "Models/Lib/QAdvanceddocking/DockSplitter.h"
#include "Models/Lib/QPropertybrowser/qtpropertymanager.h"
#include "Models/Lib/QPropertybrowser/qtvariantproperty.h"
#include "Models/Lib/QPropertybrowser/qttreepropertybrowser.h"
#include <QUrl>
#include <QUrlQuery>
#include <QRegularExpression>
#include <QSet>
#include "TMultiGraph.h"
#include <QtConcurrent>
#include <QFutureWatcher>
#include <tuple>
#include <QGraphicsOpacityEffect>
namespace {
// Версия раскладки доков. Если меняется набор/имена доков или логика
// восстановления, версию нужно увеличить — старое состояние будет
// проигнорировано и применится раскладка по умолчанию.
constexpr int kDockStateVersion = 1;
}


Editor::Editor(QWidget *parent, ExecutableObjects *obj)
    : QWidget(parent)
    , ui(new Ui::Editor)
    , exeobj(obj)
    , codeEditor(nullptr)
    , drawobj(nullptr)
    , m_openFile(nullptr)
    , editorPropety(nullptr)
    , mainProp(nullptr)
    , m_nameObjProp(nullptr)
    , objDock(nullptr)
{
    ui->setupUi(this);
    this->setAttribute(Qt::WA_DeleteOnClose);

    AddCategotyList();
    setupLoadingTree(true);
    setupTree();
    ui->title_lable->setText(exeobj->getRObj().fileName);
    ui->path_lable->setText(exeobj->getRObj().filePath);
    QGraphicsOpacityEffect *opacityEffect = new QGraphicsOpacityEffect( ui->path_lable);
    opacityEffect->setOpacity(0.5);
    ui->path_lable->setGraphicsEffect(opacityEffect);

    ads::CDockManager::setAutoHideConfigFlags({
        ads::CDockManager::AutoHideFeatureEnabled,
        ads::CDockManager::DockAreaHasAutoHideButton,
        ads::CDockManager::AutoHideHasMinimizeButton,
        ads::CDockManager::AutoHideCloseOnOutsideMouseClick});

    m_dockManager = new ads::CDockManager(ui->core);
    m_dockManager->setStyleSheet(
        "ads--CAutoHideTab { background-color: #ffeb99; color: #000000; }"
        "ads--CAutoHideTab:hover, ads--CAutoHideTab:selected { background-color: #ffeb99; }"
        "ads--CAutoHideSideBar { background-color: #2b2b2b; }"
        "ads--CDockAreaTitleBar { background-color: #ffeb99; color: #000000; }"
        "ads--CDockWidgetTab { background-color: #ffeb99; color: #000000; }"
        "ads--CDockWidgetTab[activeTab=\"true\"] { background-color: #ffeb99; color: #000000; }");

    centerDock = new ads::CDockWidget("Рабочая область");
    centerDock->setObjectName("editorCenterDock");
    centerDock->setWidget(ui->fill_widget);

    codeDock = new ads::CDockWidget("Primitive C-код");
    codeDock->setObjectName("editorCodeDock");
    codeDock->setWidget(ui->codeSide);

    listobjDock = new ads::CDockWidget("Панель объектов");
    listobjDock->setObjectName("editorNavDock");
    listobjDock->setWidget(ui->left_widget);

    treedock = new ads::CDockWidget("Инспектор объектов");
    treedock->setObjectName("panelDock"); // по этому имени setupEditor ищет область дерева
    treedock->setWidget(ui->right_widget);

    objDock = new ads::CDockWidget("Список объектов");
    objDock->setObjectName("editorObjDock");

    m_editorDock = new ads::CDockWidget("Редактировать");
    m_editorDock->setObjectName("editorDock");

    for (ads::CDockWidget *dock : {centerDock, codeDock, listobjDock, treedock, objDock, m_editorDock}) {
        dock->setFeature(ads::CDockWidget::DockWidgetClosable, false);
    }

    m_dockManager->addDockWidget(ads::CenterDockWidgetArea, centerDock);
    m_dockManager->addDockWidget(ads::LeftDockWidgetArea, listobjDock, centerDock->dockAreaWidget());
    m_dockManager->addDockWidget(ads::RightDockWidgetArea, treedock, centerDock->dockAreaWidget());
    m_dockManager->addDockWidget(ads::BottomDockWidgetArea, codeDock, centerDock->dockAreaWidget());
    m_dockManager->addDockWidget(ads::BottomDockWidgetArea, m_editorDock, treedock->dockAreaWidget());
    m_dockManager->addDockWidget(ads::LeftDockWidgetArea, objDock, centerDock->dockAreaWidget());

    auto *editorHint = new QLabel(tr("Выберите объект в дереве"), this);
    editorHint->setAlignment(Qt::AlignCenter);
    m_editorDock->setWidget(editorHint);

    if (QLayoutItem *li = ui->horizontalLayout_5->takeAt(0)) {
        QWidget *pizda = li->widget();
        delete li;
        if (pizda)
            pizda->deleteLater();
    }
    ui->horizontalLayout_5->addWidget(m_dockManager);
    QSettings settings;
    settings.beginGroup("Editor");

    if (settings.contains("geometry")) {
        restoreGeometry(settings.value("geometry").toByteArray());
    }

    bool isSave = false;
    if (settings.contains("dockManagerState") && m_dockManager) {
        isSave = m_dockManager->restoreState(
            settings.value("dockManagerState").toByteArray(), kDockStateVersion);
    }
    settings.endGroup();

    m_needDefaultDockSizes = !isSave;

    if (!isSave) {
        QTimer::singleShot(50, this, [this]() {
            // Раскладка по умолчанию
            if (listobjDock && m_dockManager)
                listobjDock->setAutoHide(true, ads::SideBarLeft);
            if (objDock && m_dockManager)
                objDock->setAutoHide(true, ads::SideBarLeft);
        });
    }
    if (codeDock)
        codeDock->toggleView(false);
    if (m_editorDock)
        m_editorDock->toggleView(false);
}

Editor::~Editor()
{
    saveDockState();
    if (theard_addObjectTree && theard_addObjectTree->isRunning()) {
        theard_addObjectTree->requestInterruption();
        theard_addObjectTree->wait();
    }
    if (m_variantManager) {
        disconnect(m_variantManager, nullptr, this, nullptr);
        m_variantManager->deleteLater();
        m_variantManager = nullptr;
    }
    if (m_dockManager) {
        m_dockManager->dockAreasRemoved();
        delete m_dockManager;
        m_dockManager = nullptr;
    }
    if (m_openFile) {
        m_openFile->Close();
        delete m_openFile;
        m_openFile = nullptr;
    }

    delete ui;
}


void Editor::setupLoadingTree(bool flag) {
    if (ui->treeWidget) {
        ui->treeWidget->setVisible(!flag);
    }

    if (!ui->core_tree_widget) return;

    QLabel *lbl = ui->core_tree_widget->findChild<QLabel*>("hintLabel");

    if (lbl) {
        if (auto *oldAnim = lbl->findChild<QPropertyAnimation*>("fadeOutAnim")) {
            oldAnim->stop();
            oldAnim->deleteLater();
        }
    }

    if (flag) {
        if (!lbl) {
            lbl = new QLabel("Идет загрузка древа...\nПожалуйста, подождите", ui->core_tree_widget);
            lbl->setObjectName("hintLabel");
            lbl->setAlignment(Qt::AlignCenter);
            lbl->setAttribute(Qt::WA_TransparentForMouseEvents);
            lbl->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
            lbl->setStyleSheet(
                "QLabel {"
                "  border: 3px dashed rgba(128, 128, 128, 255);"
                "  background-color: rgba(128, 128, 128, 30);"
                "  color: #757678;"
                "  font-weight: bold;"
                "  font-size: 14pt;"
                "}"
                );
            lbl->setGraphicsEffect(new QGraphicsOpacityEffect(lbl));

            if (ui->core_tree_widget->layout()) {
                ui->core_tree_widget->layout()->addWidget(lbl);
            } else {
                lbl->setGeometry(ui->core_tree_widget->rect());
            }
        }

        if (auto *effect = qobject_cast<QGraphicsOpacityEffect*>(lbl->graphicsEffect())) {
            effect->setOpacity(1.0);
        }

        lbl->raise();
        lbl->show();
        return;
    }

    if (!lbl) return;

    auto *effect = qobject_cast<QGraphicsOpacityEffect*>(lbl->graphicsEffect());
    if (!effect) {
        lbl->deleteLater();
        return;
    }

    auto *anim = new QPropertyAnimation(effect, "opacity", lbl);
    anim->setObjectName("fadeOutAnim");
    anim->setDuration(300);
    anim->setStartValue(effect->opacity());
    anim->setEndValue(0.0);
    anim->setEasingCurve(QEasingCurve::OutQuad);

    QObject::connect(anim, &QPropertyAnimation::finished, lbl, &QWidget::deleteLater);

    anim->start(QAbstractAnimation::DeleteWhenStopped);
}

void Editor::saveDockState()
{
    if (m_dockStateSaved || !m_dockManager)
        return;

    QSettings settings;
    settings.beginGroup("Editor");
    settings.setValue("geometry", saveGeometry());
    settings.setValue("dockManagerState", m_dockManager->saveState(kDockStateVersion));
    settings.endGroup();
    settings.sync();

    m_dockStateSaved = true;
}

void Editor::applyDefaultDockSizes(bool force)
{
    if (!m_dockManager)
        return;

    auto ensureAreaSize = [force](ads::CDockWidget *dock) {
        if (!dock || dock->isClosed())
            return;

        ads::CDockAreaWidget *area = dock->dockAreaWidget();
        if (!area)
            return;

        ads::CDockSplitter *splitter = area->parentSplitter();
        if (!splitter || splitter->count() != 2)
            return;

        const int index = splitter->indexOf(area);
        if (index < 0)
            return;

        const int total = splitter->orientation() == Qt::Vertical
            ? splitter->height() : splitter->width();
        const QList<int> sizes = splitter->sizes();
        if (total <= 0 || (!force && sizes.value(index) > 0))
            return;

        const int areaSize = total / 3;
        splitter->setSizes(index == 0
            ? QList<int>{areaSize, total - areaSize}
            : QList<int>{total - areaSize, areaSize});
    };
    ensureAreaSize(m_editorDock);
    ensureAreaSize(codeDock);
}

void Editor::on_close_button_clicked()
{
    saveDockState();

    if (exeobj) {
        TObject *freshObj = gROOT->FindObject(exeobj->getRObj().filePath.toUtf8().constData());
        if (!freshObj) {
            TIter next(gROOT->GetList());
            TObject *o;
            while ((o = next())) {
                if (QString::fromUtf8(o->GetName()).contains(exeobj->getRObj().filePath)) {
                    freshObj = o;
                    break;
                }
            }
        }
        if (freshObj && canDrawinCanvas(freshObj)) {
            exeobj->setupCanvas(freshObj);
        } else if (drawobj && canDrawinCanvas(drawobj)) {
            exeobj->setupCanvas(drawobj);
        }
    }

    if (exeobj->isOpenEditor) {
        detachMainPanels();
        MainWindow::core()->restoreMainPanels();
        // MainWindow::core()->ui->toolBar->show();
        MainWindow::core()->m_workingArea->ui->area->show();
        delete this;
        exeobj->isOpenEditor = false;
        return;
    }
    exeobj->isOpenEditor = false;
    delete this;
}

void Editor::attachMainPanels(MainWindow *mw)
{
    if (m_panelsAttached || !mw || !mw->m_dockManager)
        return;
    m_panelsAttached = true;
    if (!objDock) {
        objDock = new ads::CDockWidget("Список объектов");
        objDock->setObjectName("editorObjDock");
        objDock->setFeature(ads::CDockWidget::DockWidgetClosable, false);
        m_dockManager->addDockWidget(ads::LeftDockWidgetArea, objDock);
    }

    if (auto *listObj = mw->m_listObj)
        objDock->setWidget(listObj->getWidget());
}

void Editor::detachMainPanels()
{
    if (!m_panelsAttached)
        return;
    m_panelsAttached = false;

    if (!objDock)
        return;
    QWidget *panel = objDock->takeWidget();
    if (panel) {
        ListObject *listObj = (exeobj &&  MainWindow::core())
            ?  MainWindow::core()->m_listObj : nullptr;
        if (listObj && panel != listObj) {
            panel->setParent(listObj);
            if (QLayout *layout = listObj->layout())
                layout->addWidget(panel);
            panel->show();
        }
    }

    if (m_dockManager)
        m_dockManager->removeDockWidget(objDock);
    objDock->deleteLater();
    objDock = nullptr;
}



void Editor::setupCanvas(TObject *robj) {
    QDir dirEngine(QCoreApplication::applicationDirPath());
    dirEngine.cd("root_install/js");
    QString filePath = dirEngine.filePath("index.htm");
    QUrl engineUrl = QUrl::fromLocalFile(filePath);

    QUrlQuery query;
    query.addQueryItem("file", exeobj->getRObj().filePath);
    query.addQueryItem("nobrowser", "true");

    if (robj->InheritsFrom("TBranch")) {
        QString target;
        TBranch* branch = dynamic_cast<TBranch*>(robj);

        if (branch && branch->GetTree()) {
            QString treeName = QString::fromUtf8(branch->GetTree()->GetName());
            QString branchName = QString::fromUtf8(branch->GetName());
            target = treeName + "/" + branchName;
        } else {
            target = QString::fromUtf8(robj->GetName());
        }

        query.addQueryItem("item", target);
        engineUrl.setQuery(query);
        ui->webEngineView->setUrl(engineUrl);
        return;
    }

    QString target = QString("%1;1").arg(QString::fromLatin1(robj->GetName()));
    query.addQueryItem("item", target);

    engineUrl.setQuery(query.toString(QUrl::FullyEncoded), QUrl::StrictMode);
    ui->webEngineView->setUrl(engineUrl);

    qDebug() << "[CANVAS] Standard object url set:" << engineUrl.toString();

}


bool Editor::canDrawinCanvas(TObject *obj) {
    if (!obj) return false;
    return obj->InheritsFrom("TH1")
           || obj->InheritsFrom("THnSparse")
           || obj->InheritsFrom("THStack")
           || obj->InheritsFrom("TGraph")
           || obj->InheritsFrom("TGraph2D")
           || obj->InheritsFrom("TMultiGraph")
           || obj->InheritsFrom("TF1")
           || obj->InheritsFrom("TTree")
           || obj->InheritsFrom("TPie")
           || obj->InheritsFrom("TLegend")
           || obj->InheritsFrom("TPaveText")
           || obj->InheritsFrom("TPaveStats")
           || obj->InheritsFrom("TASImage")
           || obj->InheritsFrom("TCanvas")
           || obj->InheritsFrom("TFrame");
}

void Editor::on_pushButton_2_clicked()
{
    if (ui->left_widget->isVisible()) {
        ui->left_widget->hide();
        return;
    }
    ui->left_widget->show();
}

void Editor::on_add_button_clicked()
{
    if (ui->left_widget->isVisible()) {
        ui->left_widget->hide();
        return;
    }
    ui->left_widget->show();
}

void Editor::on_update_button_clicked()
{
    setupTree();
}



void Editor::on_savebutton_clicked()
{
    if (!codeEditor) { qWarning() << "[Save] editor == null"; return; }
    if (!exeobj) { qWarning() << "[Save] exeobj == null"; return; }
    if (!drawobj) { qWarning() << "[Save] drawobj == null"; return; }
    if (exeobj->getRObj().filePath.isEmpty()) { qWarning() << "[Save] m_filePath is EMPTY"; return; }

    if (m_openFile) {
        m_openFile->Close();
        delete m_openFile;
        m_openFile = nullptr;
    }

    ui->webEngineView->stop();
    ui->webEngineView->setUrl(QUrl("about:blank"));

    auto notify = [this](const QString &title, const QString &text, Notify::Type type) {
        Notify::Show(title, text, type, 6000);
    };

    QString appDir = QCoreApplication::applicationDirPath();
    QString rootExe = appDir + "/root_install/bin/root.exe";

    if (!QFileInfo::exists(rootExe)) {
        notify("Ошибка", "root.exe не найден рядом с приложением:\n" + rootExe, Notify::Error);
        setupTree();
        return;
    }


    QString editorText = QString::fromLatin1(codeEditor->getCodeEditor()->getText(codeEditor->getCodeEditor()->textLength()));
    QString filePath = exeobj->getRObj().filePath;
    QString objName = QString(drawobj->GetName());
    if (objName.isEmpty()) objName = "Graph";
    TObject* savedDrawObj = drawobj;

    // Тип данных для Watcher: bool (завис/нет), int (код возврата), QString (stdout), QString (stderr), QString (путь к макросу), bool (создан ли макрос)
    using ThreadResult = std::tuple<bool, int, QString, QString, QString, bool>;

    auto* watcher = new QFutureWatcher<ThreadResult>(this);


    connect(watcher, &QFutureWatcher<ThreadResult>::finished, this, [this, watcher, notify, savedDrawObj]() {
        // Картеж матьего
        auto [finished, exitCode, outText, errText, macroPath, fileCreated] = watcher->result();

        if (!fileCreated) {
            notify("Ошибка", "Не удалось создать временный макрос:\n" + macroPath, Notify::Error);
            setupTree();
            watcher->deleteLater();
            return;
        }

        if (!finished) {
            notify("Ошибка", "root.exe завис на 120 секунд — процесс завершён принудительно.", Notify::Error);
        } else if (exitCode != 0) {
            notify("Ошибка выполнения макроса",
                   QString("root.exe завершился с кодом %1.\n\n%2\n\n%3")
                       .arg(exitCode)
                       .arg(errText.isEmpty() ? "(stderr пуст)" : errText)
                       .arg(outText.isEmpty() ? "" : outText), Notify::Error);
        } else {
            notify("Готово",
                   QString("Макрос выполнен (код 0).\n\n%1")
                       .arg(outText.isEmpty() ? "Обновляю дерево объектов..." : outText), Notify::Ok);
        }

        QFile::remove(macroPath);
        setupTree();
        if (savedDrawObj) {
            setupCanvas(savedDrawObj);
        }

        watcher->deleteLater();
    });

    notify("Сборка", "Запуск компиляции макроса в фоновом режиме...", Notify::Ok);

    QFuture<ThreadResult> future = QtConcurrent::run([editorText, filePath, objName, rootExe]() -> ThreadResult {
        QString fname = "rootc_code";
        QRegularExpression re("\\bvoid\\s+([A-Za-z_]\\w*)\\s*\\(");
        QRegularExpressionMatch rm = re.match(editorText);
        if (rm.hasMatch())
            fname = rm.captured(1);

        QString injected;
        {
            static const QStringList keywords = {
                "return", "if", "for", "while", "else", "switch", "case", "goto",
                "sizeof", "using", "int", "double", "float", "char", "bool",
                "long", "short", "unsigned", "signed", "void", "auto", "const"
            };

            QSet<QString> alreadyDeclared;
            QRegularExpression declRe(
                "\\b([A-Za-z_]\\w*)\\s*\\*+\\s*([A-Za-z_]\\w*)\\b|"
                "\\b([A-Za-z_]\\w*)\\s+([A-Za-z_]\\w*)\\s*[;=]");
            QRegularExpressionMatchIterator di = declRe.globalMatch(editorText);
            while (di.hasNext()) {
                QRegularExpressionMatch dm = di.next();
                if (!dm.captured(2).isEmpty()) {
                    alreadyDeclared.insert(dm.captured(2));
                } else if (!dm.captured(3).isEmpty() && !dm.captured(4).isEmpty()
                           && !keywords.contains(dm.captured(3))) {
                    alreadyDeclared.insert(dm.captured(4));
                }
            }

            QSet<QString> injectedVars;
            QRegularExpression assignNewRe("\\b([A-Za-z_]\\w*)\\s*=\\s*new\\s+([A-Za-z_]\\w*)\\s*\\(");
            QRegularExpressionMatchIterator ai = assignNewRe.globalMatch(editorText);
            while (ai.hasNext()) {
                QRegularExpressionMatch am = ai.next();
                QString var = am.captured(1);
                QString type = am.captured(2);
                if (alreadyDeclared.contains(var) || injectedVars.contains(var)) continue;
                injectedVars.insert(var);
                injected += "// auto-declared (cstyle):\n";
                injected += type + " *" + var + " = nullptr;\n";
            }
        }

        QString autoSave;
        {
            QString targetFile = QDir::fromNativeSeparators(filePath);
            autoSave += "\n    // --- auto-save: объекты, нарисованные на канвасах ---\n";
            autoSave += "    TFile *asF = TFile::Open(\"" + targetFile + "\", \"UPDATE\");\n";
            autoSave += "    if (asF && !asF->IsZombie()) {\n";
            autoSave += "        TObject *asFound = nullptr;\n";
            autoSave += "        TIter asCi(gROOT->GetListOfCanvases()); TCanvas *asCv;\n";
            autoSave += "        while ((asCv = (TCanvas*)asCi()) && !asFound) {\n";
            autoSave += "            TIter asPi(asCv->GetListOfPrimitives()); TObject *asP;\n";
            autoSave += "            while ((asP = (TObject*)asPi()) && !asFound) {\n";
            autoSave += "                if (!asP) continue;\n";
            autoSave += "                bool sv = asP->InheritsFrom(\"TGraph\") || asP->InheritsFrom(\"TGraph2D\") || asP->InheritsFrom(\"TMultiGraph\") || asP->InheritsFrom(\"TH1\") || asP->InheritsFrom(\"TH2\") || asP->InheritsFrom(\"TH3\") || asP->InheritsFrom(\"TProfile\") || asP->InheritsFrom(\"TF1\") || asP->InheritsFrom(\"TTree\");\n";
            autoSave += "                if (sv) asFound = asP;\n";
            autoSave += "            }\n";
            autoSave += "        }\n";
            autoSave += "        if (asFound) {\n";
            autoSave += "            asF->Delete(\"" + objName + ";*\");\n";
            autoSave += "            asF->cd();\n";
            autoSave += "            asFound->Write(\"" + objName + "\", TObject::kOverwrite);\n";
            autoSave += "        }\n";
            autoSave += "        asF->Purge(); asF->Write(); asF->Close(); delete asF;\n";
            autoSave += "    }\n";
        }

        QByteArray macroContent = injected.toUtf8();
        if (rm.hasMatch()) {
            macroContent = (injected + editorText).toUtf8();
        } else {
            macroContent = ("void " + fname + "() {\n" + injected + editorText + autoSave + "\n}\n").toUtf8();
        }

        QString macroPath = QDir::tempPath() + "/" + fname + ".C";

        QFile macroFile(macroPath);
        if (!macroFile.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
            // Возвращаем кортеж с флагом ошибки создания файла (последний элемент false)
            return { true, -1, "", "", macroPath, false };
        }
        macroFile.write(macroContent);
        macroFile.close();

        QProcess proc;
        proc.setProgram(rootExe);
        proc.setArguments(QStringList() << "-b" << "-l" << "-q" << macroPath);
        proc.start();

        bool finished = proc.waitForFinished(120000);
        if (!finished) {
            proc.kill();
            proc.waitForFinished(3000);
        }

        QByteArray out = proc.readAllStandardOutput();
        QByteArray err = proc.readAllStandardError();

        int exitCode = proc.exitCode();
        QString outText = QString::fromUtf8(out).trimmed();
        QString errText = QString::fromUtf8(err).trimmed();

        if (errText.length() > 900) {
            errText = errText.left(897) + "...";
        }
        return { finished, exitCode, outText, errText, macroPath, true };
    });

    watcher->setFuture(future);
}

