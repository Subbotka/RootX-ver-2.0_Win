#include "Models/Head/editor.h"
#include "ui_editor.h"
#include <QPushButton>
#include <QToolButton>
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
#include <TProfile.h>
#include <TProfile2D.h>
#include <TProfile3D.h>
#include <TGraphMultiErrors.h>
#include <TGraph2DErrors.h>
#include <TGraph2DAsymmErrors.h>
#include <TDiamond.h>
#include <TText.h>
#include <TLegend.h>
#include <QFont>
#include <QColor>
#include <QTimer>
#include <QLayout>
#include <QProcess>
#include <QFileInfo>
#include <QFile>
#include <QSet>
#include <QUrl>
#include <QUrlQuery>
#include <QRegularExpression>
#include <QSet>
#include <TGraphMultiErrors.h>
#include <TGraph2DErrors.h>
#include <TGraph2DAsymmErrors.h>
#include <TDiamond.h>
#include <TLine.h>
#include <TArrow.h>
#include <TCurlyArc.h>
#include <TPolyLine.h>
#include <TPolyMarker.h>
#include <TPave.h>
#include <TLatex.h>
#include "Models/Head/notify.h"
#include "TMultiGraph.h"


void Editor::initData() {

    itemsGistogram.append({
        "Гистограмма для малых значений до 127", "TH1C", "://source/img/chart_line.png",
        [](TFile* file, const QString& objName) {
            TH1C *h = new TH1C(objName.toUtf8().constData(), objName.toUtf8().constData(), 100, -10, 10);
            h->FillRandom("gaus", 1000);
            h->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete h;
        }
    });
    itemsGistogram.append({
        "Гистограмма для средних значений до 32 тысяч", "TH1S", "://source/img/chart_line.png",
        [](TFile* file, const QString& objName) {
            TH1S *h = new TH1S(objName.toUtf8().constData(), objName.toUtf8().constData(), 100, -10, 10);
            h->FillRandom("gaus", 1000);
            h->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete h;
        }
    });
    itemsGistogram.append({
        "Гистограмма для подсчёта целых чисел", "TH1I", "://source/img/chart_line.png",
        [](TFile* file, const QString& objName) {
            TH1I *h = new TH1I(objName.toUtf8().constData(), objName.toUtf8().constData(), 100, -10, 10);
            h->FillRandom("gaus", 1000);
            h->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete h;
        }
    });
    itemsGistogram.append({
        "Стандартная гистограмма для дробных чисел", "TH1F", "://source/img/chart_line.png",
        [](TFile* file, const QString& objName) {
            TH1F *h = new TH1F(objName.toUtf8().constData(), objName.toUtf8().constData(), 100, -10, 10);
            h->FillRandom("gaus", 1000);
            h->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete h;
        }
    });
    itemsGistogram.append({
        "Гистограмма повышенной точности вычислений", "TH1D", "://source/img/chart_line.png",
        [](TFile* file, const QString& objName) {
            TH1D *h = new TH1D(objName.toUtf8().constData(), objName.toUtf8().constData(), 100, -10, 10);
            h->FillRandom("gaus", 1000);
            h->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete h;
        }
    });

    // ==================== 2D ГИСТОГРАММЫ ====================
    itemsGistogram.append({
        "Тепловая карта для малых значений до 127", "TH2C", "://source/img/picture_empty.png",
        [](TFile* file, const QString& objName) {
            TH2C *h = new TH2C(objName.toUtf8().constData(), objName.toUtf8().constData(), 50, -10, 10, 50, -10, 10);
            h->FillRandom("gaus", 1000);
            h->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete h;
        }
    });
    itemsGistogram.append({
        "Тепловая карта для средних значений до 32 тысяч", "TH2S", "://source/img/picture_empty.png",
        [](TFile* file, const QString& objName) {
            TH2S *h = new TH2S(objName.toUtf8().constData(), objName.toUtf8().constData(), 50, -10, 10, 50, -10, 10);
            h->FillRandom("gaus", 1000);
            h->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete h;
        }
    });
    itemsGistogram.append({
        "Тепловая карта для подсчёта целых чисел", "TH2I", "://source/img/picture_empty.png",
        [](TFile* file, const QString& objName) {
            TH2I *h = new TH2I(objName.toUtf8().constData(), objName.toUtf8().constData(), 50, -10, 10, 50, -10, 10);
            h->FillRandom("gaus", 1000);
            h->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete h;
        }
    });
    itemsGistogram.append({
        "Стандартная тепловая карта для дробных чисел", "TH2F", "://source/img/picture_empty.png",
        [](TFile* file, const QString& objName) {
            TH2F *h = new TH2F(objName.toUtf8().constData(), objName.toUtf8().constData(), 50, -10, 10, 50, -10, 10);
            h->FillRandom("gaus", 1000);
            h->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete h;
        }
    });
    itemsGistogram.append({
        "Тепловая карта повышенной точности вычислений", "TH2D", "://source/img/picture_empty.png",
        [](TFile* file, const QString& objName) {
            TH2D *h = new TH2D(objName.toUtf8().constData(), objName.toUtf8().constData(), 50, -10, 10, 50, -10, 10);
            h->FillRandom("gaus", 1000);
            h->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete h;
        }
    });

    // ==================== 3D ГИСТОГРАММЫ ====================
    itemsGistogram.append({
        "Объёмная гистограмма для малых значений до 127", "TH3C", "://source/img/picture_empty.png",
        [](TFile* file, const QString& objName) {
            TH3C *h = new TH3C(objName.toUtf8().constData(), objName.toUtf8().constData(), 30, -10, 10, 30, -10, 10, 30, -10, 10);
            h->FillRandom("gaus", 1000);
            h->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete h;
        }
    });
    itemsGistogram.append({
        "Объёмная гистограмма для средних значений до 32 тысяч", "TH3S", "://source/img/picture_empty.png",
        [](TFile* file, const QString& objName) {
            TH3S *h = new TH3S(objName.toUtf8().constData(), objName.toUtf8().constData(), 30, -10, 10, 30, -10, 10, 30, -10, 10);
            h->FillRandom("gaus", 1000);
            h->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete h;
        }
    });
    itemsGistogram.append({
        "Объёмная гистограмма для подсчёта целых чисел", "TH3I", "://source/img/picture_empty.png",
        [](TFile* file, const QString& objName) {
            TH3I *h = new TH3I(objName.toUtf8().constData(), objName.toUtf8().constData(), 30, -10, 10, 30, -10, 10, 30, -10, 10);
            h->FillRandom("gaus", 1000);
            h->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete h;
        }
    });
    itemsGistogram.append({
        "Стандартная объёмная гистограмма для дробных чисел", "TH3F", "://source/img/picture_empty.png",
        [](TFile* file, const QString& objName) {
            TH3F *h = new TH3F(objName.toUtf8().constData(), objName.toUtf8().constData(), 30, -10, 10, 30, -10, 10, 30, -10, 10);
            h->FillRandom("gaus", 1000);
            h->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete h;
        }
    });
    itemsGistogram.append({
        "Объёмная гистограмма повышенной точности вычислений", "TH3D", "://source/img/picture_empty.png",
        [](TFile* file, const QString& objName) {
            TH3D *h = new TH3D(objName.toUtf8().constData(), objName.toUtf8().constData(), 30, -10, 10, 30, -10, 10, 30, -10, 10);
            h->FillRandom("gaus", 1000);
            h->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete h;
        }
    });

    // ==================== ПРОФИЛИ ====================
    itemsGistogram.append({
        "Линейный график средних значений по интервалам", "TProfile", "://source/img/chart_line.png",
        [](TFile* file, const QString& objName) {
            TProfile *p = new TProfile(objName.toUtf8().constData(), objName.toUtf8().constData(), 100, -10, 10);
            for (int i = 0; i < 1000; i++) p->Fill((rand() % 200 - 100) * 0.1, (rand() % 100) * 0.1);
            p->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete p;
        }
    });
    itemsGistogram.append({
        "Двумерная карта средних значений по ячейкам", "TProfile2D", "://source/img/picture_empty.png",
        [](TFile* file, const QString& objName) {
            TProfile2D *p = new TProfile2D(objName.toUtf8().constData(), objName.toUtf8().constData(), 50, -10, 10, 50, -10, 10);
            for (int i = 0; i < 1000; i++) p->Fill((rand() % 200 - 100) * 0.1, (rand() % 200 - 100) * 0.1, (rand() % 100) * 0.1);
            p->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete p;
        }
    });
    itemsGistogram.append({
        "Трёхмерная сетка средних значений по объёму", "TProfile3D", "://source/img/picture_empty.png",
        [](TFile* file, const QString& objName) {
            TProfile3D *p = new TProfile3D(objName.toUtf8().constData(), objName.toUtf8().constData(), 30, -10, 10, 30, -10, 10, 30, -10, 10);
            for (int i = 0; i < 1000; i++) p->Fill((rand() % 200 - 100) * 0.1, (rand() % 200 - 100) * 0.1, (rand() % 200 - 100) * 0.1, (rand() % 100) * 0.1);
            p->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete p;
        }
    });

    // ==================== ГРАФИКИ ====================
    itemsGraph.append({
        "Обычный линейный график по точкам", "TGraph", "://source/img/chart_curve.png",
        [](TFile* file, const QString& objName) {
            TGraph *g = new TGraph(100);
            g->SetName(objName.toUtf8().constData());
            for (int i = 0; i < 100; i++) g->SetPoint(i, i, sin(i * 0.1) * 100);
            g->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete g;
        }
    });
    itemsGraph.append({
        "График с симметричными погрешностями измерений", "TGraphErrors", "://source/img/chart_curve.png",
        [](TFile* file, const QString& objName) {
            TGraphErrors *g = new TGraphErrors(100);
            g->SetName(objName.toUtf8().constData());
            for (int i = 0; i < 100; i++) {
                g->SetPoint(i, i, sin(i * 0.1) * 100);
                g->SetPointError(i, 0.1, 1.0);
            }
            g->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete g;
        }
    });
    itemsGraph.append({
        "График с разными погрешностями вверх и вниз", "TGraphAsymmErrors", "://source/img/chart_curve.png",
        [](TFile* file, const QString& objName) {
            TGraphAsymmErrors *g = new TGraphAsymmErrors(100);
            g->SetName(objName.toUtf8().constData());
            for (int i = 0; i < 100; i++) {
                g->SetPoint(i, i, sin(i * 0.1) * 100);
                g->SetPointError(i, 0.1, 0.1, 1.0, 1.0);
            }
            g->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete g;
        }
    });
    itemsGraph.append({
        "График с наклонными осями погрешностей", "TGraphBentErrors", "://source/img/chart_curve.png",
        [](TFile* file, const QString& objName) {
            TGraphBentErrors *g = new TGraphBentErrors(100);
            g->SetName(objName.toUtf8().constData());
            for (int i = 0; i < 100; i++) {
                g->SetPoint(i, i, sin(i * 0.1) * 100);
                g->SetPointError(i, 0.1, 0.1, 1.0, 1.0, 0.01, 0.01);
            }
            g->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete g;
        }
    });
    itemsGraph.append({
        "График с несколькими уровнями погрешностей", "TGraphMultiErrors", "://source/img/chart_curve.png",
        [](TFile* file, const QString& objName) {
            TGraphMultiErrors *g = new TGraphMultiErrors(objName.toUtf8().constData(), objName.toUtf8().constData(), 100, 2);
            for (int i = 0; i < 100; i++) {
                g->SetPoint(i, i, sin(i * 0.1) * 100);
                g->SetPointEX(i, 0.1, 0.1);
                g->SetPointEY(i, 0, 1.0, 1.0);
                g->SetPointEY(i, 1, 2.0, 2.0);
            }
            g->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete g;
        }
    });
    itemsGraph.append({
        "Круговой график в полярных координатах", "TGraphPolar", "://source/img/chart_curve.png",
        [](TFile* file, const QString& objName) {
            TGraphPolar *g = new TGraphPolar(100);
            g->SetName(objName.toUtf8().constData());
            for (int i = 0; i < 100; i++) {
                g->SetPoint(i, i * 0.1, sin(i * 0.1) * 100);
            }
            g->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete g;
        }
    });
    itemsGraph.append({
        "График сравнения двух наборов данных", "TGraphQQ", "://source/img/chart_curve.png",
        [](TFile* file, const QString& objName) {
            TGraphQQ *g = new TGraphQQ();
            g->SetName(objName.toUtf8().constData());
            for (int i = 0; i < 100; i++) {
                g->SetPoint(i, i * 1.0, i * 1.0 + (rand() % 10 - 5));
            }
            g->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete g;
        }
    });
    itemsGraph.append({
        "Набор из нескольких наложенных графиков", "TMultiGraph", "://source/img/chart_curve.png",
        [](TFile* file, const QString& objName) {
            TMultiGraph *mg = new TMultiGraph(objName.toUtf8().constData(), objName.toUtf8().constData());
            TGraph *g1 = new TGraph(50);
            TGraph *g2 = new TGraph(50);
            for (int i = 0; i < 50; i++) {
                g1->SetPoint(i, i, sin(i * 0.1) * 100);
                g2->SetPoint(i, i, cos(i * 0.1) * 100);
            }
            mg->Add(g1);
            mg->Add(g2);
            mg->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete mg;
        }
    });
    itemsGraph.append({
        "Объёмная поверхность по координатам точек", "TGraph2D", "://source/img/picture_empty.png",
        [](TFile* file, const QString& objName) {
            TGraph2D *g = new TGraph2D(100);
            g->SetName(objName.toUtf8().constData());
            for (int i = 0; i < 100; i++) {
                g->SetPoint(i, i, sin(i * 0.1) * 100, cos(i * 0.1) * 50);
            }
            g->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete g;
        }
    });
    itemsGraph.append({
        "Объёмная поверхность с симметричными погрешностями", "TGraph2DErrors", "://source/img/picture_empty.png",
        [](TFile* file, const QString& objName) {
            TGraph2DErrors *g = new TGraph2DErrors(100);
            g->SetName(objName.toUtf8().constData());
            for (int i = 0; i < 100; i++) {
                g->SetPoint(i, i, sin(i * 0.1) * 100, cos(i * 0.1) * 50);
                g->SetPointError(i, 0.1, 0.1, 1.0);
            }
            g->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete g;
        }
    });
    itemsGraph.append({
        "Объёмная поверхность с разными погрешностями", "TGraph2DAsymmErrors", "://source/img/picture_empty.png",
        [](TFile* file, const QString& objName) {
            TGraph2DAsymmErrors *g = new TGraph2DAsymmErrors(100);
            g->SetName(objName.toUtf8().constData());
            for (int i = 0; i < 100; i++) {
                g->SetPoint(i, i, sin(i * 0.1) * 100, cos(i * 0.1) * 50);
                g->SetPointError(i, 0.1, 0.1, 0.1, 0.1, 1.0, 1.0);
            }
            g->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete g;
        }
    });

    // ==================== ФИГУРЫ И КАНВАС ====================
    itemsShapes.append({
        "Пустой холст для рисования", "TCanvas", "://source/img/palette.png",
        [](TFile* file, const QString& objName) {
            TCanvas *c = new TCanvas(objName.toUtf8().constData(), objName.toUtf8().constData(), 800, 600);
            c->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete c;
        }
    });
    itemsShapes.append({
        "Прямоугольник с заливкой", "TBox", "://source/img/palette.png",
        [](TFile* file, const QString& objName) {
            TCanvas *c = new TCanvas(objName.toUtf8().constData(), objName.toUtf8().constData(), 800, 600);
            TBox *box = new TBox(0.2, 0.2, 0.8, 0.8);
            box->SetFillColor(kBlue);
            box->Draw();
            c->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete c;
        }
    });
    itemsShapes.append({
        "Информационная панель со скруглёнными краями", "TPave", "://source/img/palette.png",
        [](TFile* file, const QString& objName) {
            TCanvas *c = new TCanvas(objName.toUtf8().constData(), objName.toUtf8().constData(), 800, 600);
            TPave *pave = new TPave(0.2, 0.3, 0.8, 0.7, 4, "br");
            pave->SetFillColor(kCyan - 10);
            pave->Draw();
            c->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete c;
        }
    });
    itemsShapes.append({
        "Эллипс или круг", "TEllipse", "://source/img/palette.png",
        [](TFile* file, const QString& objName) {
            TCanvas *c = new TCanvas(objName.toUtf8().constData(), objName.toUtf8().constData(), 800, 600);
            TEllipse *ellipse = new TEllipse(0.5, 0.5, 0.3, 0.2);
            ellipse->SetFillColor(kRed);
            ellipse->Draw();
            c->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete c;
        }
    });
    itemsShapes.append({
        "Дуга или сектор круга", "TArc", "://source/img/palette.png",
        [](TFile* file, const QString& objName) {
            TCanvas *c = new TCanvas(objName.toUtf8().constData(), objName.toUtf8().constData(), 800, 600);
            TArc *arc = new TArc(0.5, 0.5, 0.3, 0, 270);
            arc->SetFillColor(kGreen);
            arc->Draw();
            c->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete c;
        }
    });
    itemsShapes.append({
        "Кольцо или круговой сектор", "TCrown", "://source/img/palette.png",
        [](TFile* file, const QString& objName) {
            TCanvas *c = new TCanvas(objName.toUtf8().constData(), objName.toUtf8().constData(), 800, 600);
            TCrown *crown = new TCrown(0.5, 0.5, 0.2, 0.4);
            crown->SetFillColor(kYellow);
            crown->Draw();
            c->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete c;
        }
    });
    itemsShapes.append({
        "Ромб с заливкой", "TDiamond", "://source/img/palette.png",
        [](TFile* file, const QString& objName) {
            TCanvas *c = new TCanvas(objName.toUtf8().constData(), objName.toUtf8().constData(), 800, 600);
            TDiamond *diamond = new TDiamond(0.2, 0.2, 0.8, 0.8);
            diamond->SetFillColor(kMagenta);
            diamond->Draw();
            c->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete c;
        }
    });
    itemsShapes.append({
        "Прямая линия", "TLine", "://source/img/palette.png",
        [](TFile* file, const QString& objName) {
            TCanvas *c = new TCanvas(objName.toUtf8().constData(), objName.toUtf8().constData(), 800, 600);
            TLine *line = new TLine(0.2, 0.2, 0.8, 0.8);
            line->SetLineWidth(3);
            line->Draw();
            c->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete c;
        }
    });
    itemsShapes.append({
        "Стрелка направления", "TArrow", "://source/img/palette.png",
        [](TFile* file, const QString& objName) {
            TCanvas *c = new TCanvas(objName.toUtf8().constData(), objName.toUtf8().constData(), 800, 600);
            TArrow *arrow = new TArrow(0.2, 0.2, 0.8, 0.8, 0.03, "|>");
            arrow->SetLineWidth(2);
            arrow->Draw();
            c->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete c;
        }
    });
    itemsShapes.append({
        "Волнистая линия", "TCurlyLine", "://source/img/palette.png",
        [](TFile* file, const QString& objName) {
            TCanvas *c = new TCanvas(objName.toUtf8().constData(), objName.toUtf8().constData(), 800, 600);
            TCurlyLine *cline = new TCurlyLine(0.1, 0.5, 0.9, 0.5, 0.05, 0.02);
            cline->SetWavy();
            cline->Draw();
            c->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete c;
        }
    });
    itemsShapes.append({
        "Волнистая дуга", "TCurlyArc", "://source/img/palette.png",
        [](TFile* file, const QString& objName) {
            TCanvas *c = new TCanvas(objName.toUtf8().constData(), objName.toUtf8().constData(), 800, 600);
            TCurlyArc *carc = new TCurlyArc(0.5, 0.5, 0.3, 0, 180, 0.05, 0.02);
            carc->SetWavy();
            carc->Draw();
            c->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete c;
        }
    });
    itemsShapes.append({
        "Ломаная линия из нескольких отрезков", "TPolyLine", "://source/img/palette.png",
        [](TFile* file, const QString& objName) {
            TCanvas *c = new TCanvas(objName.toUtf8().constData(), objName.toUtf8().constData(), 800, 600);
            Double_t x[4] = {0.2, 0.4, 0.6, 0.8};
            Double_t y[4] = {0.2, 0.7, 0.3, 0.8};
            TPolyLine *pline = new TPolyLine(4, x, y);
            pline->SetLineWidth(3);
            pline->Draw();
            c->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete c;
        }
    });
    itemsShapes.append({
        "Набор маркеров по координатам", "TPolyMarker", "://source/img/palette.png",
        [](TFile* file, const QString& objName) {
            TCanvas *c = new TCanvas(objName.toUtf8().constData(), objName.toUtf8().constData(), 800, 600);
            Double_t x[5] = {0.2, 0.35, 0.5, 0.65, 0.8};
            Double_t y[5] = {0.3, 0.6, 0.4, 0.7, 0.5};
            TPolyMarker *pm = new TPolyMarker(5, x, y);
            pm->SetMarkerStyle(20);
            pm->SetMarkerSize(2);
            pm->SetMarkerColor(kBlue);
            pm->Draw();
            c->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete pm;
            delete c;
        }
    });
    itemsShapes.append({
        "Текстовая подпись", "TText", "://source/img/palette.png",
        [](TFile* file, const QString& objName) {
            TCanvas *c = new TCanvas(objName.toUtf8().constData(), objName.toUtf8().constData(), 800, 600);
            TText *text = new TText(0.5, 0.5, "Пример текста");
            text->SetTextAlign(22);
            text->SetTextSize(0.06);
            text->Draw();
            c->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete c;
        }
    });
    itemsShapes.append({
        "Математическая формула", "TLatex", "://source/img/palette.png",
        [](TFile* file, const QString& objName) {
            TCanvas *c = new TCanvas(objName.toUtf8().constData(), objName.toUtf8().constData(), 800, 600);
            TLatex *latex = new TLatex(0.5, 0.5, "E = mc^{2}, #int_{0}^{#infty} e^{-x} dx = 1");
            latex->SetTextAlign(22);
            latex->SetTextSize(0.06);
            latex->Draw();
            c->Write(objName.toUtf8().constData(), TObject::kOverwrite);
            delete c;
        }
    });



    category = {
        {"Гистограммы", itemsGistogram},
        {"Графы", itemsGraph},
        {"Фигуры", itemsShapes}
    };
}

void Editor::AddCategotyList() {
    initData();

    ui->listAddItem_tree->setColumnCount(2);
    ui->listAddItem_tree->header()->setStretchLastSection(false);
    ui->listAddItem_tree->header()->setSectionResizeMode(0, QHeaderView::Stretch);
    ui->listAddItem_tree->header()->setSectionResizeMode(1, QHeaderView::ResizeToContents);

    ui->listAddItem_tree->setHeaderHidden(true);
    ui->listAddItem_tree->setRootIsDecorated(false);
    ui->listAddItem_tree->setIndentation(0);
    ui->listAddItem_tree->setAnimated(true);
    auto addItemToCategory = [this](QTreeWidgetItem *parent, const QString &leftText, const QString &rightText, const QString &iconPath,  int catIndex, int itemIndex   ) {
        QTreeWidgetItem *item = new QTreeWidgetItem(parent);
        item->setText(0, leftText);
        item->setIcon(0, QIcon(iconPath));
        item->setText(1, rightText);
        item->setTextAlignment(1, Qt::AlignRight | Qt::AlignVCenter);
        item->setData(0, Qt::UserRole, catIndex);
        item->setData(0, Qt::UserRole + 1, itemIndex);
        item->setSizeHint(0, QSize(0, 30));
    };

    for (int i = 0; i < category.size(); i +=1 ) {
        QTreeWidgetItem *buttonsCategory = new QTreeWidgetItem(ui->listAddItem_tree);
        buttonsCategory->setText(0, category[i].name);
        buttonsCategory->setTextAlignment(0, Qt::AlignCenter);
        buttonsCategory->setSizeHint(0, QSize(0, 24));
        buttonsCategory->setExpanded(true);
        buttonsCategory->setData(0, Qt::UserRole, -1);

        for (int j = 0; j < category[i].items.size(); j += 1) {
            addItemToCategory(buttonsCategory, category[i].items[j].name, category[i].items[j].desc, category[i].items[j].iconPath, i, j);
        }
    }
    QObject::connect(ui->listAddItem_tree, &QTreeWidget::itemDoubleClicked, this, [this](QTreeWidgetItem *item, int column) {
        Q_UNUSED(column);
        int catIndex = item->data(0, Qt::UserRole).toInt();

        if (catIndex == -1) {
            item->setExpanded(!item->isExpanded());
            return;
        }


        int itemIndex = item->data(0, Qt::UserRole + 1).toInt();
        const auto &selectedItem = category[catIndex].items[itemIndex];

        if (exeobj->getRObj().filePath.isEmpty()) return;
        QString filePath = exeobj->getRObj().filePath;
        QString objType = selectedItem.name;

        TFile *file = TFile::Open(filePath.toLocal8Bit().constData(), "UPDATE");
        if (!file || file->IsZombie()) {
            return;
        }

        QString objName = objType + "_" + QString::number(QDateTime::currentSecsSinceEpoch());

        if (selectedItem.createAction) {
            selectedItem.createAction(file, objName);
            setupTree();
            if (file->GetListOfKeys()->Contains(objName.toUtf8().constData()))
                Notify::Show(
                    "Успешно",
                    QString("Объект <b>%1</b> успешно добавлен в %2").arg(objType.toHtmlEscaped(), filePath),
                    Notify::Ok,
                    6000
                );
        }

        file->Close();
        delete file;

    });





}

