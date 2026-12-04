#include "Models/Head/editor.h"
#include "ui_mainwindow.h"
#include "ui_editor.h"
#include "Models/Lib/QAdvanceddocking/DockManager.h"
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
#include <TObject.h>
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
#include <QStringList>
#include <algorithm>
#include <cctype>
#include <cstring>
#include <QUrl>
#include <QUrlQuery>
#include <QRegularExpression>

void Editor::setupCodeEditor(TObject *robj) {
    qDebug() << "[CODE] setupCodeEditor begin";
    if (!robj) return;

    // «Макрос» показываем только после выбора объекта в дереве
    if (codeDock)
        codeDock->toggleView(true);


    if (codeEditor) {
        ui->verticalLayout_9->removeWidget(codeEditor);
        codeEditor->deleteLater();
        codeEditor = nullptr;
    }

    codeEditor = new CodeArea();


    ui->verticalLayout_9->addWidget(codeEditor);
    qDebug() << "[CODE] editor created & added";

    QString cppCode;
    if (canEditObject(robj)) {
        std::stringstream buffer;
        if (robj->InheritsFrom("TCanvas") || robj->InheritsFrom("TPad")) {
            auto *pad = static_cast<TVirtualPad*>(robj);
            pad->Modified(kFALSE);
            pad->SavePrimitive(buffer, "");
            std::string cleanCode = buffer.str();
            size_t lastClosingBrace = cleanCode.find_last_of('}');
            if (lastClosingBrace != std::string::npos) {
                cleanCode = cleanCode.substr(0, lastClosingBrace + 1);
            }

            cppCode = QString::fromStdString(cleanCode);
        } else {
            // Для одиночных объектов (TGraph, TH1F и т.д.)
            robj->SavePrimitive(buffer, "");
            cppCode = QString::fromStdString(buffer.str());
        }

    }
    if (!cppCode.isEmpty()) {
        codeEditor->setupContent(cppCode);
    } else {
        QString info = QString("// Object: %1 (%2)\n// Name: %3")
        .arg(robj->ClassName() ? robj->ClassName() : "")
            .arg(robj->IsA() ? robj->IsA()->GetName() : "")
            .arg(QString::fromUtf8(robj->GetName()));
        // setText() ничего не делает, пока ScintillaEdit не создан,
        // поэтому используем setupContent() — он его создаёт.
        codeEditor->setupContent(info);
    }

    if (ScintillaEdit *editor = codeEditor->getCodeEditor())
        editor->colourise(0, -1);
    qDebug() << "[CODE] setupCodeEditor end";
}

void Editor::on_lockcode_button_clicked() {
    if (!codeEditor)
        return;
    const bool locked = codeEditor->getCodeEditor()->readOnly();
    codeEditor->getCodeEditor()->setReadOnly(!locked);
}


bool Editor::canEditObject(TObject *obj) {
    if (!obj)
        return false;
    return obj->InheritsFrom("TH1") || obj->InheritsFrom("TGraph") ||
           obj->InheritsFrom("TF1") || obj->InheritsFrom("TTree") ||
           obj->InheritsFrom("TCanvas") || obj->InheritsFrom("TBox") ||
           obj->InheritsFrom("TEllipse") || obj->InheritsFrom("TText");
}

