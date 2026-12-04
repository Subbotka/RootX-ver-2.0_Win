#include "Models/Head/codearea.h"

#include <QSet>
#include <QWidget>
#include <QHash>
#include <QStringList>
#include <QDebug>
#include <QByteArray>
#include <QFile>
#include <QTextStream>
#include <QShortcut>
#include <QKeySequence>
#include <QWidget>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QRegularExpression>
#include <QCursor>
#include <algorithm>
#include <cctype>
#include <cstring>
#include <memory>

#define COLREF(r,g,b) ((r) | ((g) << 8) | ((b) << 16))

namespace {
enum StyleId {
    STY_DEFAULT = 0,
    STY_KEYWORD,
    STY_TYPE,
    STY_COMMENT,
    STY_COMMENTLINE,
    STY_STRING,
    STY_CHAR,
    STY_NUMBER,
    STY_PREPROC,
    STY_OPERATOR,
    STY_LAMBDA
};
constexpr int kDefaultStyle = 32;

bool isIdentStart(unsigned char c)   { return std::isalpha(c) || c == '_'; }
bool isIdentChar(unsigned char c)    { return std::isalnum(c) || c == '_'; }
bool isBracketChar(char c)           { return c == '(' || c == ')' || c == '[' || c == ']' || c == '{' || c == '}'; }
bool isOperatorChar(unsigned char c) { return std::strchr("+-*/%=<>!&|^~?:;,.()[]{}", c) != nullptr; }

const QSet<QString> &cppKeywords() {
    static const QSet<QString> kw = {
        "alignas", "alignof", "and", "and_eq", "asm", "auto", "bitand", "bitor", "bool", "break", "case",
        "catch", "char", "char8_t", "char16_t", "char32_t", "class", "compl", "concept", "const", "consteval",
        "constexpr", "constinit", "const_cast", "continue", "co_await", "co_return", "co_yield", "decltype",
        "default", "delete", "do", "double", "dynamic_cast", "else", "enum", "explicit", "export", "extern",
        "false", "float", "for", "friend", "goto", "if", "inline", "int", "long", "mutable", "namespace", "new",
        "noexcept", "not", "not_eq", "nullptr", "operator", "or", "or_eq", "private", "protected", "public",
        "register", "reinterpret_cast", "requires", "return", "short", "signed", "sizeof", "static",
        "static_assert", "static_cast", "struct", "switch", "template", "this", "thread_local", "throw",
        "true", "try", "typedef", "typeid", "typename", "union", "unsigned", "using", "virtual", "void",
        "volatile", "wchar_t", "while", "xor", "xor_eq"
    };
    return kw;
}

const QSet<QString> &cppTypes() {
    static const QSet<QString> tp = {
        "size_t", "ssize_t", "ptrdiff_t", "intptr_t", "uintptr_t", "int8_t", "int16_t", "int32_t", "int64_t",
        "uint8_t", "uint16_t", "uint32_t", "uint64_t", "Int_t", "UInt_t", "Float_t", "Double_t", "Bool_t",
        "Long64_t", "ULong64_t", "Option_t", "std", "string", "wstring", "u8string", "vector",
        "array", "deque", "list", "map", "multimap", "set", "multiset", "unordered_map", "unordered_set",
        "pair", "tuple", "shared_ptr", "unique_ptr", "weak_ptr", "optional", "variant", "function",
        "iostream", "istream", "ostream", "sstream", "stringstream", "ifstream", "ofstream", "fstream",
        "thread", "mutex"
    };
    return tp;
}

const QSet<QString> &rootKeywords() {
    static const QSet<QString> kw = {
        "TH1F", "TH1D", "TH1I", "TH2F", "TH2D", "TH3F", "TGraph", "TGraphErrors", "TMultiGraph",
        "TCanvas", "TPad", "TFile", "TTree", "TBranch", "TChain", "TF1", "TF2", "TLegend", "TLatex",
        "TLine", "TArrow", "TStyle", "TRandom", "TRandom3", "TMath", "TVector3", "TLorentzVector",
        "gROOT", "gPad", "gStyle", "gSystem", "gApplication",
        "Fill", "SetBinContent", "GetBinContent", "SetBinError", "GetBinError", "GetNbinsX",
        "SetEntries", "GetEntries", "GetMean", "GetRMS", "Integral", "Scale", "Fit",
        "SetLineColor", "SetLineWidth", "SetLineStyle", "SetFillColor", "SetFillStyle",
        "SetMarkerStyle", "SetMarkerColor", "SetMarkerSize", "Draw", "DrawClone", "Update", "Modified",
        "GetXaxis", "GetYaxis", "GetZaxis", "SetTitle", "SetLabelFont", "SetLabelSize",
        "SetTitleSize", "SetTitleOffset", "SetTitleFont", "SetRangeUser",
        "Open", "Get", "Write", "Close", "cd", "ls", "Print", "SaveAs", "SavePrimitive",
        "SetBranchAddress", "GetEntry", "Branch", "Project"
    };
    return kw;
}

// Справочник сигнатур и описаний для Hover-подсказок и CallTips при вводе '('
const QHash<QString, QString> &rootDocs() {
    static const QHash<QString, QString> docs = {
        {"TH1F", "TH1F(const char* name, const char* title, Int_t nbinsx, Double_t xlow, Double_t xup)\n1D гистограмма с точностью float (4 байта на бин)."},
        {"TH1D", "TH1D(const char* name, const char* title, Int_t nbinsx, Double_t xlow, Double_t xup)\n1D гистограмма с точностью double (8 байт на бин)."},
        {"TH2F", "TH2F(const char* name, const char* title, Int_t nbinsx, Double_t xlow, Double_t xup, Int_t nbinsy, Double_t ylow, Double_t yup)\n2D гистограмма (float)."},
        {"TGraph", "TGraph(Int_t n, const Double_t* x, const Double_t* y)\nГрафик по массивам координат X и Y."},
        {"TGraphErrors", "TGraphErrors(Int_t n, const Double_t* x, const Double_t* y, const Double_t* ex, const Double_t* ey)\nГрафик с погрешностями по осям X и Y."},
        {"TCanvas", "TCanvas(const char* name, const char* title, Int_t ww, Int_t wh)\nОкно/холст для отрисовки графиков и гистограмм."},
        {"TFile", "TFile::Open(const char* name, Option_t* option = \"\", const char* ftitle = \"\", Int_t compress = 1)\nОткрытие или создание ROOT-файла (\"READ\", \"RECREATE\", \"UPDATE\")."},
        {"TTree", "TTree(const char* name, const char* title, Int_t splitlevel = 99)\nДерево данных ROOT для хранения событий и ветвей."},
        {"TF1", "TF1(const char* name, const char* formula, Double_t xmin, Double_t xmax)\n1D функция для аппроксимации (Fit) и отрисовки."},
        {"TLegend", "TLegend(Double_t x1, Double_t y1, Double_t x2, Double_t y2, const char* header = \"\")\nЛегенда графика в нормализованных координатах [0..1]."},
        {"Fill", "Int_t Fill(Double_t x, Double_t w = 1)\nДобавляет значение x (с весом w) в гистограмму или заполняет дерево."},
        {"SetBinContent", "void SetBinContent(Int_t bin, Double_t content)\nУстанавливает значение в указанный бин (1..NbinsX; 0 — underflow)."},
        {"GetBinContent", "Double_t GetBinContent(Int_t bin) const\nВозвращает содержимое указанного бина."},
        {"Fit", "TFitResultPtr Fit(const char* formula, Option_t* option = \"\", Option_t* goption = \"\", Double_t xmin = 0, Double_t xmax = 0)\nАппроксимирует гистограмму или график функцией (например, \"gaus\", \"pol1\", \"expo\")."},
        {"Draw", "void Draw(Option_t* option = \"\")\nОтрисовывает объект на текущем TPad/TCanvas (опции: \"HIST\", \"SAME\", \"E\", \"COLZ\", \"AP\")."},
        {"SetLineColor", "void SetLineColor(Color_t lcolor)\nЗадает цвет линии (kRed, kBlue, kGreen, kBlack и т.д.)."},
        {"SetLineWidth", "void SetLineWidth(Width_t lwidth)\nЗадает толщину линии в пикселях."},
        {"SetMarkerStyle", "void SetMarkerStyle(Style_t mstyle)\nЗадает форму маркера (20 — круг, 21 — квадрат, 22 — треугольник)."},
        {"SetRangeUser", "void SetRangeUser(Double_t ufirst, Double_t ulast)\nЗадает видимый диапазон оси в пользовательских единицах."},
        {"SaveAs", "void SaveAs(const char* filename, Option_t* option = \"\") const\nСохраняет холст или объект в файл (.png, .pdf, .root, .C)."},
        {"SetBranchAddress", "Int_t SetBranchAddress(const char* bname, void* add)\nСвязывает ветвь TTree с переменной в памяти перед чтением GetEntry()."},
        {"GetEntry", "Int_t GetEntry(Long64_t entry = 0, Int_t getall = 0)\nСчитывает событие с номером entry из TTree в привязанные переменные."}
    };
    return docs;
}
QByteArray buildCompletionList(const QByteArray &docText) {
    QSet<QString> wordSet;
    for (const QString &w : cppKeywords())  wordSet.insert(w);
    for (const QString &w : cppTypes())     wordSet.insert(w);
    for (const QString &w : rootKeywords()) wordSet.insert(w);

    const char *p = docText.constData();
    const int n = docText.size();
    for (int i = 0; i < n;) {
        if (isIdentStart(static_cast<unsigned char>(p[i]))) {
            int j = i + 1;
            while (j < n && isIdentChar(static_cast<unsigned char>(p[j]))) j++;
            if (j - i >= 3) {
                wordSet.insert(QString::fromLatin1(p + i, j - i));
            }
            i = j;
        } else {
            i++;
        }
    }

    QStringList words = wordSet.values();
    std::sort(words.begin(), words.end(), [](const QString &a, const QString &b) {
        return a.compare(b, Qt::CaseInsensitive) < 0;
    });
    return words.join('?').toUtf8();
}

// Раскраска C++ с поддержкой лямбда-выражений `[capture](params)`
QByteArray styleCpp(const QByteArray &text) {
    const int n = text.size();
    QByteArray styles(n, static_cast<char>(STY_DEFAULT));
    if (n <= 0) return styles;
    const char *p = text.constData();

    for (int i = 0; i < n;) {
        const unsigned char c = static_cast<unsigned char>(p[i]);
        if (c == '/' && i + 1 < n && p[i + 1] == '/') {
            int j = i; while (j < n && p[j] != '\n' && p[j] != '\r') j++;
            std::fill(styles.begin() + i, styles.begin() + j, STY_COMMENTLINE);
            i = j; continue;
        }
        if (c == '/' && i + 1 < n && p[i + 1] == '*') {
            int j = i + 2; while (j < n && !(p[j] == '*' && j + 1 < n && p[j + 1] == '/')) j++;
            j = (j + 1 < n) ? j + 2 : n;
            std::fill(styles.begin() + i, styles.begin() + j, STY_COMMENT);
            i = j; continue;
        }
        if (c == '"') {
            int j = i + 1; while (j < n && p[j] != '"') { if (p[j] == '\\') j++; j++; }
            if (j < n) j++;
            std::fill(styles.begin() + i, styles.begin() + j, STY_STRING);
            i = j; continue;
        }
        if (c == '\'') {
            int j = i + 1; while (j < n && p[j] != '\'') { if (p[j] == '\\') j++; j++; }
            if (j < n) j++;
            std::fill(styles.begin() + i, styles.begin() + j, STY_CHAR);
            i = j; continue;
        }
        if (c == '#' && (i == 0 || p[i - 1] == '\n')) {
            int j = i; while (j < n && p[j] != '\n') j++;
            std::fill(styles.begin() + i, styles.begin() + j, STY_PREPROC);
            i = j; continue;
        }
        if (c == '[') {
            int prev = i - 1;
            while (prev >= 0 && (p[prev] == ' ' || p[prev] == '\t')) prev--;
            bool canBeLambda = (prev < 0) || (!isIdentChar(static_cast<unsigned char>(p[prev])) && p[prev] != ')' && p[prev] != ']');
            if (canBeLambda) {
                int j = i + 1;
                int depth = 1;
                while (j < n && depth > 0 && p[j] != '\n' && p[j] != ';') {
                    if (p[j] == '[') depth++;
                    else if (p[j] == ']') depth--;
                    j++;
                }
                int after = j;
                while (after < n && (p[after] == ' ' || p[after] == '\t')) after++;
                if (depth == 0 && after < n && (p[after] == '(' || p[after] == '{')) {
                    std::fill(styles.begin() + i, styles.begin() + j, STY_LAMBDA);
                    i = j;
                    continue;
                }
            }
        }
        if (isIdentStart(c)) {
            int j = i;
            while (j < n && isIdentChar(static_cast<unsigned char>(p[j]))) j++;
            const QString word = QString::fromLatin1(p + i, j - i);
            char st = STY_DEFAULT;
            if (cppKeywords().contains(word) || rootKeywords().contains(word)) st = STY_KEYWORD;
            else if (cppTypes().contains(word)) st = STY_TYPE;
            std::fill(styles.begin() + i, styles.begin() + j, st);
            i = j;
            continue;
        }
        if (std::isdigit(c)) {
            int j = i;
            while (j < n && (isIdentChar(static_cast<unsigned char>(p[j])) || p[j] == '.' || p[j] == '\'')) j++;
            std::fill(styles.begin() + i, styles.begin() + j, STY_NUMBER);
            i = j;
            continue;
        }
        if (isOperatorChar(c)) {
            styles[i] = STY_OPERATOR;
            i++;
            continue;
        }
        i++;
    }
    return styles;
}
} // namespace

CodeArea::CodeArea(QWidget *parent) :
    QWidget(parent),
    codeEditor(nullptr),
    vericalLay(new QVBoxLayout(this))
{
}


void CodeArea::setupContent(const QString &str) {
    auto *searchBar = new QWidget(this);
    searchBar->setStyleSheet("background-color:#FFFAED;");
    searchBar->setVisible(false);
    auto *searchLayout = new QHBoxLayout(searchBar);
    searchLayout->setContentsMargins(4, 4, 4, 4);
    searchLayout->setSpacing(4);

    auto *findEdit = new QLineEdit(searchBar);
    findEdit->setPlaceholderText("Найти (Enter — далее)...");
    auto *replaceEdit = new QLineEdit(searchBar);
    replaceEdit->setPlaceholderText("Заменить на...");
    auto *btnNext = new QPushButton(searchBar);
    btnNext->setIcon(QIcon(":/source/img/bullet_arrow_down.png"));
    auto *btnPrev = new QPushButton(searchBar);
    btnPrev->setIcon(QIcon(":/source/img/bullet_arrow_up.png"));
    auto *btnReplace = new QPushButton("Заменить", searchBar);
    auto *btnReplaceAll = new QPushButton("Все", searchBar);
    auto *lblMatches = new QLabel("", searchBar);
    auto *btnCloseSearch = new QPushButton(searchBar);
    btnCloseSearch->setIcon(QIcon(":/source/img/close.png"));
    btnNext->setFixedWidth(28);
    btnPrev->setFixedWidth(28);
    btnCloseSearch->setFixedWidth(28);
    searchLayout->addWidget(findEdit);
    searchLayout->addWidget(btnPrev);
    searchLayout->addWidget(btnNext);
    searchLayout->addWidget(replaceEdit);
    searchLayout->addWidget(btnReplace);
    searchLayout->addWidget(btnReplaceAll);
    searchLayout->addWidget(lblMatches);
    searchLayout->addWidget(btnCloseSearch);
    vericalLay->addWidget(searchBar);
    codeEditor = new ScintillaEdit(this);
    vericalLay->addWidget(codeEditor);

    codeEditor->setCodePage(65001);
    codeEditor->styleSetFont(kDefaultStyle, "Consolas");
    codeEditor->styleSetSize(kDefaultStyle, 11);
    codeEditor->styleSetFore(kDefaultStyle, COLREF(0x00, 0x00, 0x00));
    codeEditor->styleSetBack(kDefaultStyle, COLREF(0xFF, 0xFF, 0xFF));
    codeEditor->styleClearAll();
    codeEditor->setTabWidth(4);
    codeEditor->setUseTabs(false);
    codeEditor->setIndentationGuides(SC_IV_LOOKBOTH);
    codeEditor->setCaretLineVisible(true);
    codeEditor->setCaretLineBack(COLREF(0xF0, 0xF4, 0xF8));
    codeEditor->setMultipleSelection(true);
    codeEditor->setAdditionalSelectionTyping(true);
    codeEditor->setMultiPaste(SC_MULTIPASTE_EACH);
    codeEditor->setMouseDwellTime(400);

    auto setStyle = [this](int style, long fore, bool bold, bool italic) {
        codeEditor->styleSetFore(style, fore);
        codeEditor->styleSetBold(style, bold);
        codeEditor->styleSetItalic(style, italic);
    };
    setStyle(STY_DEFAULT,     COLREF(0x00, 0x00, 0x00), false, false);
    setStyle(STY_KEYWORD,     COLREF(0x00, 0x00, 0xFF), true,  false);
    setStyle(STY_TYPE,        COLREF(0x2B, 0x91, 0xAF), true,  false);
    setStyle(STY_COMMENT,     COLREF(0x00, 0x80, 0x00), false, true);
    setStyle(STY_COMMENTLINE, COLREF(0x00, 0x80, 0x00), false, true);
    setStyle(STY_STRING,      COLREF(0xA3, 0x15, 0x15), false, false);
    setStyle(STY_CHAR,        COLREF(0xA3, 0x15, 0x15), false, false);
    setStyle(STY_NUMBER,      COLREF(0x09, 0x86, 0x58), false, false);
    setStyle(STY_PREPROC,     COLREF(0x80, 0x00, 0x80), false, false);
    setStyle(STY_OPERATOR,    COLREF(0x22, 0x22, 0x22), false, false);
    setStyle(STY_LAMBDA,      COLREF(0x79, 0x5E, 0x26), true,  false);

    codeEditor->callTipSetBack(COLREF(0xFA, 0xFA, 0xD2));
    codeEditor->callTipSetFore(COLREF(0x1E, 0x1E, 0x1E));
    codeEditor->callTipSetForeHlt(COLREF(0x00, 0x00, 0xFF));

    codeEditor->styleSetFore(STYLE_BRACELIGHT, COLREF(0x00, 0x00, 0xFF));
    codeEditor->styleSetBack(STYLE_BRACELIGHT, COLREF(0xD8, 0xE8, 0xFF));
    codeEditor->styleSetBold(STYLE_BRACELIGHT, true);
    codeEditor->styleSetFore(STYLE_BRACEBAD,   COLREF(0xFF, 0x00, 0x00));
    codeEditor->styleSetBack(STYLE_BRACEBAD,   COLREF(0xFF, 0xD8, 0xD8));

    codeEditor->indicSetStyle(0, INDIC_ROUNDBOX);
    codeEditor->indicSetFore(0, COLREF(0xFF, 0xA0, 0x00));
    codeEditor->indicSetAlpha(0, 60);
    codeEditor->indicSetStyle(1, INDIC_FULLBOX);
    codeEditor->indicSetFore(1, COLREF(0xFF, 0xD7, 0x00));
    codeEditor->indicSetAlpha(1, 110);

    auto updateLineNumberWidth = [this] {
        const long lines = codeEditor->lineCount();
        int digits = 1;
        long n = lines - 1;
        while (n >= 10) { digits++; n /= 10; }
        const long width = qBound(28L, 8L * digits + 10L, 70L);
        codeEditor->setMarginWidthN(0, width);
    };
    codeEditor->setMarginTypeN(0, SC_MARGIN_NUMBER);
    codeEditor->styleSetFore(STYLE_LINENUMBER, COLREF(0x78, 0x78, 0x78));
    codeEditor->styleSetBack(STYLE_LINENUMBER, COLREF(0xF5, 0xF5, 0xF5));
    updateLineNumberWidth();

    codeEditor->setMarginTypeN(1, SC_MARGIN_SYMBOL);
    codeEditor->setMarginMaskN(1, SC_MASK_FOLDERS);
    codeEditor->setMarginWidthN(1, 16);
    codeEditor->setMarginSensitiveN(1, true);
    codeEditor->setFoldMarginColour(true, COLREF(0xF5, 0xF5, 0xF5));
    codeEditor->setFoldMarginHiColour(true, COLREF(0xF5, 0xF5, 0xF5));

    codeEditor->markerDefine(SC_MARKNUM_FOLDER,        SC_MARK_BOXPLUS);
    codeEditor->markerDefine(SC_MARKNUM_FOLDEROPEN,    SC_MARK_BOXMINUS);
    codeEditor->markerDefine(SC_MARKNUM_FOLDEREND,     SC_MARK_BOXPLUSCONNECTED);
    codeEditor->markerDefine(SC_MARKNUM_FOLDERMIDTAIL, SC_MARK_TCORNER);
    codeEditor->markerDefine(SC_MARKNUM_FOLDEROPENMID, SC_MARK_BOXMINUSCONNECTED);
    codeEditor->markerDefine(SC_MARKNUM_FOLDERSUB,     SC_MARK_VLINE);
    codeEditor->markerDefine(SC_MARKNUM_FOLDERTAIL,    SC_MARK_LCORNER);
    codeEditor->setAutomaticFold(SC_AUTOMATICFOLD_SHOW | SC_AUTOMATICFOLD_CLICK | SC_AUTOMATICFOLD_CHANGE);

    // --- Поиск: подсветка всех совпадений ---
    auto highlightAllMatches = [this, findEdit, lblMatches] {
        const long len = codeEditor->textLength();
        codeEditor->setIndicatorCurrent(1);
        codeEditor->indicatorClearRange(0, len);
        const QByteArray query = findEdit->text().toUtf8();
        if (query.isEmpty()) {
            lblMatches->setText("");
            return;
        }
        int count = 0;
        long pos = 0;
        codeEditor->setSearchFlags(0);
        while (pos < len) {
            codeEditor->setTargetRange(pos, len);
            const long found = codeEditor->searchInTarget(query.size(), query.constData());
            if (found < 0) break;
            codeEditor->indicatorFillRange(found, query.size());
            pos = found + query.size();
            count++;
        }
        lblMatches->setText(count > 0 ? QString("%1 совп.").arg(count) : "Не найдено");
    };

    // --- Поиск: переход к следующему/предыдущему ---
    auto findNext = [this, findEdit](bool forward) {
        const QByteArray query = findEdit->text().toUtf8();
        if (query.isEmpty()) return;
        const long len = codeEditor->textLength();
        codeEditor->setSearchFlags(0);
        if (forward) {
            codeEditor->setTargetRange(codeEditor->selectionEnd(), len);
            long found = codeEditor->searchInTarget(query.size(), query.constData());
            if (found < 0) {
                codeEditor->setTargetRange(0, len);
                found = codeEditor->searchInTarget(query.size(), query.constData());
            }
            if (found >= 0) {
                codeEditor->setSel(found, found + query.size());
                codeEditor->scrollCaret();
            }
        } else {
            codeEditor->setTargetRange(codeEditor->selectionStart(), 0);
            long found = codeEditor->searchInTarget(query.size(), query.constData());
            if (found < 0) {
                codeEditor->setTargetRange(len, 0);
                found = codeEditor->searchInTarget(query.size(), query.constData());
            }
            if (found >= 0) {
                codeEditor->setSel(found, found + query.size());
                codeEditor->scrollCaret();
            }
        }
    };

    connect(findEdit, &QLineEdit::textChanged, this, [highlightAllMatches, findNext](const QString &) {
        highlightAllMatches();
        findNext(true);
    });
    connect(findEdit, &QLineEdit::returnPressed, this, [findNext] { findNext(true); });
    connect(btnNext, &QPushButton::clicked, this, [findNext] { findNext(true); });
    connect(btnPrev, &QPushButton::clicked, this, [findNext] { findNext(false); });

    connect(btnReplace, &QPushButton::clicked, this,
            [this, findEdit, replaceEdit, findNext, highlightAllMatches] {
                const QByteArray query = findEdit->text().toUtf8();
                if (query.isEmpty()) return;
                if (codeEditor->get_text_range(codeEditor->selectionStart(), codeEditor->selectionEnd()) == query) {
                    codeEditor->replaceSel(replaceEdit->text().toUtf8().constData());
                    highlightAllMatches();
                }
                findNext(true);
            });

    connect(btnReplaceAll, &QPushButton::clicked, this,
            [this, findEdit, replaceEdit, highlightAllMatches] {
                const QByteArray query = findEdit->text().toUtf8();
                const QByteArray repl = replaceEdit->text().toUtf8();
                if (query.isEmpty()) return;
                codeEditor->beginUndoAction();
                long pos = 0;
                codeEditor->setSearchFlags(0);
                while (pos < codeEditor->textLength()) {
                    codeEditor->setTargetRange(pos, codeEditor->textLength());
                    const long found = codeEditor->searchInTarget(query.size(), query.constData());
                    if (found < 0) break;
                    codeEditor->replaceTarget(repl.size(), repl.constData());
                    pos = found + repl.size();
                }
                codeEditor->endUndoAction();
                highlightAllMatches();
            });

    connect(btnCloseSearch, &QPushButton::clicked, this, [this, searchBar] {
        searchBar->setVisible(false);
        codeEditor->setIndicatorCurrent(1);
        codeEditor->indicatorClearRange(0, codeEditor->textLength());
        codeEditor->QWidget::setFocus();
    });

    // --- Горячие клавиши поиска/замены ---
    new QShortcut(QKeySequence::Find, this, [this, searchBar, findEdit, replaceEdit] {
        searchBar->setVisible(true);
        replaceEdit->setVisible(false);
        const QByteArray sel = codeEditor->get_text_range(codeEditor->selectionStart(), codeEditor->selectionEnd());
        if (!sel.isEmpty() && !sel.contains('\n')) findEdit->setText(QString::fromUtf8(sel));
        findEdit->setFocus();
        findEdit->selectAll();
    });
    new QShortcut(QKeySequence::Replace, this, [this, searchBar, findEdit, replaceEdit] {
        searchBar->setVisible(true);
        replaceEdit->setVisible(true);
        findEdit->setFocus();
        findEdit->selectAll();
    });
    new QShortcut(QKeySequence(Qt::Key_Escape), searchBar, [btnCloseSearch] {
        btnCloseSearch->click();
    }, Qt::WidgetWithChildrenShortcut);

    // --- Автодополнение по Ctrl+Space ---
    new QShortcut(QKeySequence("Ctrl+Space"), codeEditor, [this] {
        const long pos = codeEditor->currentPos();
        long start = pos;
        while (start > 0 && isIdentChar(static_cast<unsigned char>(codeEditor->charAt(start - 1)))) start--;
        const QByteArray fullDoc = codeEditor->get_text_range(0, codeEditor->textLength());
        codeEditor->autoCShow(pos - start, buildCompletionList(fullDoc));
    }, Qt::WidgetShortcut);

    // --- Комментирование Ctrl+/ ---
    new QShortcut(QKeySequence("Ctrl+/"), codeEditor, [this] {
        const long startLine = codeEditor->lineFromPosition(codeEditor->selectionStart());
        long endLine = codeEditor->lineFromPosition(codeEditor->selectionEnd());
        if (endLine > startLine && codeEditor->selectionEnd() == codeEditor->positionFromLine(endLine)) endLine--;
        codeEditor->beginUndoAction();
        bool allCommented = true;
        for (long line = startLine; line <= endLine; ++line) {
            const QByteArray text = codeEditor->getLine(line).trimmed();
            if (!text.isEmpty() && !text.startsWith("//")) { allCommented = false; break; }
        }
        for (long line = startLine; line <= endLine; ++line) {
            const long indentPos = codeEditor->lineIndentPosition(line);
            if (allCommented) {
                if (codeEditor->get_text_range(indentPos, indentPos + 2) == "//") {
                    const int removeLen = (codeEditor->charAt(indentPos + 2) == ' ') ? 3 : 2;
                    codeEditor->deleteRange(indentPos, removeLen);
                }
            } else {
                codeEditor->insertText(indentPos, "// ");
            }
        }
        codeEditor->endUndoAction();
    }, Qt::WidgetShortcut);

    // --- Дублирование строки Ctrl+D ---
    new QShortcut(QKeySequence("Ctrl+D"), codeEditor, [this] {
        codeEditor->lineDuplicate();
    }, Qt::WidgetShortcut);

    // --- Hover-подсказки (dwell) ---
    connect(codeEditor, &ScintillaEditBase::dwellStart, this, [this](int, int) {
        const QPoint localPos = codeEditor->mapFromGlobal(QCursor::pos());
        const long hoverPos = codeEditor->charPositionFromPointClose(localPos.x(), localPos.y());
        if (hoverPos < 0) return;
        const long wordStart = codeEditor->wordStartPosition(hoverPos, true);
        const long wordEnd   = codeEditor->wordEndPosition(hoverPos, true);
        if (wordEnd <= wordStart) return;
        const QString word = QString::fromUtf8(codeEditor->get_text_range(wordStart, wordEnd));
        if (rootDocs().contains(word)) {
            codeEditor->callTipShow(wordStart, rootDocs().value(word).toUtf8().constData());
        } else {
            const QByteArray fullDoc = codeEditor->get_text_range(0, codeEditor->textLength());
            const QRegularExpression declRe(
                QStringLiteral(R"((?:^|\n)[ \t]*([A-Za-z_][\w:<>&\s\*]*\b%1\b[^\n;{]*))")
                    .arg(QRegularExpression::escape(word)));
            const QRegularExpressionMatch m = declRe.match(QString::fromUtf8(fullDoc));
            if (m.hasMatch()) {
                const QString decl = m.captured(1).trimmed();
                if (decl != word) {
                    codeEditor->callTipShow(wordStart, ("Объявление:\n" + decl).toUtf8().constData());
                    // В будущем нужно оформить так, переменная тип значение цена (сколько байт)
                }
            }
        }
    });
    connect(codeEditor, &ScintillaEditBase::dwellEnd, this, [this](int, int) {
        if (codeEditor->callTipActive()) {
            codeEditor->callTipCancel();
        }
    });

    // --- Настройки автодополнения ---
    codeEditor->autoCSetSeparator('?');
    codeEditor->autoCSetIgnoreCase(true);
    codeEditor->autoCSetAutoHide(true);

    struct EditorState { bool inEditAction = false; };
    auto state = std::make_shared<EditorState>();

    connect(codeEditor, &ScintillaEditBase::linesAdded, this, [updateLineNumberWidth] {
        updateLineNumberWidth();
    });

    // --- Подсветка синтаксиса ---
    connect(codeEditor, &ScintillaEditBase::styleNeeded, this, [this](Scintilla::Position position) {
        long upTo = static_cast<long>(position);
        const long length = codeEditor->textLength();
        if (upTo > length) upTo = length;
        if (upTo <= 0) return;
        long startLine = codeEditor->lineFromPosition(codeEditor->endStyled());
        while (startLine > 0 && codeEditor->styleAt(codeEditor->positionFromLine(startLine) - 1) == STY_COMMENT) {
            startLine--;
        }
        const long from = codeEditor->positionFromLine(startLine);
        const QByteArray text = codeEditor->get_text_range(from, upTo);
        const QByteArray styles = styleCpp(text);
        const int n = styles.size();
        codeEditor->startStyling(from, static_cast<int>(0x1F));
        int i = 0;
        while (i < n) {
            const char st = styles.at(i);
            int j = i + 1;
            while (j < n && styles.at(j) == st) j++;
            codeEditor->setStyling(j - i, static_cast<int>(st));
            i = j;
        }

        // Складывание блоков по { }
        const long totalLines = codeEditor->lineCount();
        int level = SC_FOLDLEVELBASE;
        for (long line = 0; line < totalLines; ++line) {
            int nextLevel = level;
            const long lineStart = codeEditor->positionFromLine(line);
            const long lineEnd = codeEditor->lineEndPosition(line);
            for (long p = lineStart; p < lineEnd; ++p) {
                if (static_cast<int>(codeEditor->styleAt(p)) == STY_OPERATOR) {
                    const char ch = static_cast<char>(codeEditor->charAt(p));
                    if (ch == '{') nextLevel++;
                    else if (ch == '}') nextLevel = std::max(SC_FOLDLEVELBASE, nextLevel - 1);
                }
            }
            int flags = level;
            if (nextLevel > level) flags |= SC_FOLDLEVELHEADERFLAG;
            codeEditor->setFoldLevel(line, flags);
            level = nextLevel;
        }
    });

    // --- Обработка ввода символов ---
    connect(codeEditor, &ScintillaEditBase::charAdded, this, [this, state](int ch) {
        if (state->inEditAction) return;
        const char c = static_cast<char>(ch);
        const long pos = codeEditor->currentPos();

        // Автоотступ при Enter
        if (c == '\r' || c == '\n') {
            const long line = codeEditor->lineFromPosition(pos);
            if (line > 0) {
                const long prevLine = line - 1;
                long indent = codeEditor->lineIndentation(prevLine);
                long prevLineEnd = codeEditor->lineEndPosition(prevLine);
                char lastChar = 0;
                while (prevLineEnd > codeEditor->positionFromLine(prevLine)) {
                    const char checkChar = static_cast<char>(codeEditor->charAt(prevLineEnd - 1));
                    if (checkChar != ' ' && checkChar != '\t' && checkChar != '\r' && checkChar != '\n') {
                        lastChar = checkChar;
                        break;
                    }
                    prevLineEnd--;
                }
                if (lastChar == '{' || lastChar == '(' || lastChar == '[') {
                    indent += codeEditor->tabWidth();
                }
                state->inEditAction = true;
                const char nextChar = static_cast<char>(codeEditor->charAt(pos));
                if (lastChar == '{' && nextChar == '}') {
                    codeEditor->insertText(pos, "\n");
                    const int tabW = static_cast<int>(codeEditor->tabWidth());
                    codeEditor->setLineIndentation(line + 1, std::max(0, static_cast<int>(indent) - tabW));
                }
                codeEditor->setLineIndentation(line, indent);
                codeEditor->gotoPos(codeEditor->positionFromLine(line) + indent);
                state->inEditAction = false;
            }
            return;
        }

        // Не обрабатываем внутри строк/комментариев
        if (pos > 1) {
            const int style = static_cast<int>(codeEditor->styleAt(pos - 2));
            if (style == STY_STRING || style == STY_CHAR || style == STY_COMMENT || style == STY_COMMENTLINE)
                return;
        }

        // CallTip при '(' после идентификатора
        if (c == '(' && pos >= 2) {
            long wordEnd = pos - 1;
            while (wordEnd > 0 && (codeEditor->charAt(wordEnd - 1) == ' ' || codeEditor->charAt(wordEnd - 1) == '\t')) {
                wordEnd--;
            }
            long wordStart = wordEnd;
            while (wordStart > 0 && isIdentChar(static_cast<unsigned char>(codeEditor->charAt(wordStart - 1)))) {
                wordStart--;
            }
            if (wordEnd > wordStart) {
                const QString funcName = QString::fromUtf8(codeEditor->get_text_range(wordStart, wordEnd));
                if (rootDocs().contains(funcName)) {
                    codeEditor->callTipShow(pos, rootDocs().value(funcName).toUtf8().constData());
                }
            }
        } else if (c == ')' && codeEditor->callTipActive()) {
            codeEditor->callTipCancel();
        }

        auto handleOpen = [this, state](char closeChar, long currentPos) {
            if (static_cast<char>(codeEditor->charAt(currentPos)) != closeChar) {
                state->inEditAction = true;
                codeEditor->insertText(currentPos, QByteArray(1, closeChar));
                codeEditor->setSel(currentPos, currentPos);
                state->inEditAction = false;
            }
        };
        auto handleClose = [this, state](char closeChar, long currentPos) {
            if (static_cast<char>(codeEditor->charAt(currentPos)) == closeChar) {
                state->inEditAction = true;
                codeEditor->deleteRange(currentPos, 1);
                state->inEditAction = false;
            }
        };

        switch (c) {
        case '(': handleOpen(')', pos); break;
        case '[': handleOpen(']', pos); break;
        case '{': handleOpen('}', pos); break;
        case ')': handleClose(')', pos); break;
        case ']': handleClose(']', pos); break;
        case '}': handleClose('}', pos); break;
        case '"':
        case '\'':
            if (pos > 1 && isIdentChar(static_cast<unsigned char>(codeEditor->charAt(pos - 2)))) {
                if (static_cast<char>(codeEditor->charAt(pos)) == c) {
                    state->inEditAction = true;
                    codeEditor->deleteRange(pos, 1);
                    state->inEditAction = false;
                }
                break;
            }
            if (static_cast<char>(codeEditor->charAt(pos)) != c) {
                state->inEditAction = true;
                codeEditor->insertText(pos, QByteArray(1, c));
                codeEditor->setSel(pos, pos);
                state->inEditAction = false;
            }
            break;
        }

        // Автодополнение при вводе идентификатора
        if (isIdentChar(static_cast<unsigned char>(c))) {
            const long currentPos = codeEditor->currentPos();
            long startPos = currentPos;
            while (startPos > 0 && isIdentChar(static_cast<unsigned char>(codeEditor->charAt(startPos - 1)))) {
                startPos--;
            }
            if (currentPos - startPos >= 2) {
                const QByteArray fullDoc = codeEditor->get_text_range(0, codeEditor->textLength());
                codeEditor->autoCShow(currentPos - startPos, buildCompletionList(fullDoc));
            }
        }
    });

    // --- Подсветка парных скобок и совпадений выделенного слова ---
    connect(codeEditor, &ScintillaEditBase::updateUi, this, [this] {
        const long pos = codeEditor->currentPos();
        long b1 = -1;
        if (pos > 0 && isBracketChar(static_cast<char>(codeEditor->charAt(pos - 1)))) b1 = pos - 1;
        else if (isBracketChar(static_cast<char>(codeEditor->charAt(pos)))) b1 = pos;
        if (b1 != -1) {
            const long b2 = codeEditor->braceMatch(b1, 0);
            if (b2 != -1) codeEditor->braceHighlight(b1, b2);
            else          codeEditor->braceBadLight(b1);
        } else {
            codeEditor->braceHighlight(-1, -1);
        }

        const long len = codeEditor->textLength();
        codeEditor->setIndicatorCurrent(0);
        codeEditor->indicatorClearRange(0, len);
        const long selStart = codeEditor->selectionStart();
        const long selEnd = codeEditor->selectionEnd();
        if (selEnd > selStart && (selEnd - selStart) <= 64) {
            const QByteArray word = codeEditor->get_text_range(selStart, selEnd).trimmed();
            if (!word.isEmpty() && isIdentStart(static_cast<unsigned char>(word.at(0)))) {
                codeEditor->setSearchFlags(SCFIND_WHOLEWORD | SCFIND_MATCHCASE);
                long searchPos = 0;
                while (searchPos < len) {
                    codeEditor->setTargetRange(searchPos, len);
                    const long found = codeEditor->searchInTarget(word.size(), word.constData());
                    if (found < 0) break;
                    codeEditor->indicatorFillRange(found, word.size());
                    searchPos = found + word.size();
                }
            }
        }
    });
    codeEditor->setText(str.toUtf8().constData());
    codeEditor->colourise(0, -1);
    codeEditor->emptyUndoBuffer();
    updateLineNumberWidth();
}
