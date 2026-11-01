#include "Models/Head/Object/macros.h"
#include "Models/Head/ConsoleArea.h"
#include "Models/Head/htmltooltip.h"
#include "ui_macros.h"
#include <QSet>
#include <QStringList>
#include <QDebug>
#include <QByteArray>
#include <algorithm>
#include <cctype>
#include <cstring>


#define COLREF(r,g,b) ((r) | ((g) << 8) | ((b) << 16))

namespace {
enum StyleId {
    STY_DEFAULT = 0, STY_KEYWORD, STY_TYPE, STY_COMMENT,
    STY_COMMENTLINE, STY_STRING, STY_CHAR, STY_NUMBER, STY_PREPROC, STY_OPERATOR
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
        "uint8_t", "uint16_t", "uint32_t", "uint64_t", "std", "string", "wstring", "u8string", "vector",
        "array", "deque", "list", "map", "multimap", "set", "multiset", "unordered_map", "unordered_set",
        "pair", "tuple", "shared_ptr", "unique_ptr", "weak_ptr", "optional", "variant", "function",
        "iostream", "istream", "ostream", "sstream", "stringstream", "ifstream", "ofstream", "fstream",
        "thread", "mutex"
    };
    return tp;
}

const QSet<QString> &rootKeywords() {
    static const QSet<QString> kw = {
        "TH1F", "TH1D", "TH2F", "TGraph", "TCanvas", "TFile", "TTree", "TF1", "gROOT", "gPad",
        "SetBinContent", "SetEntries", "SetLineColor", "SetLineWidth", "SetMarkerStyle", "Draw",
        "GetXaxis", "GetYaxis", "GetZaxis", "SetLabelFont", "SetLabelSize", "SetTitleSize",
        "SetTitleOffset", "SetTitleFont", "Open", "Get", "Close", "SavePrimitive"
    };
    return kw;
}

QByteArray CppCompletionList() {
    QStringList words;
    for (const QString &w : cppKeywords())  words << w;
    for (const QString &w : cppTypes())     words << w;
    for (const QString &w : rootKeywords()) words << w;
    words.sort();
    words.removeDuplicates();
    return words.join('?').toLatin1();
}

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
        if (c == '#') {
            int k = i - 1; bool lineStart = true;
            while (k >= 0 && p[k] != '\n' && p[k] != '\r') {
                if (p[k] != ' ' && p[k] != '\t') { lineStart = false; break; }
                k--;
            }
            if (lineStart) {
                int j = i; while (j < n && p[j] != '\n' && p[j] != '\r') j++;
                std::fill(styles.begin() + i, styles.begin() + j, STY_PREPROC);
                i = j; continue;
            }
        }
        if (isIdentStart(c)) {
            int j = i; while (j < n && isIdentChar(static_cast<unsigned char>(p[j]))) j++;
            const QString word = QString::fromLatin1(p + i, j - i);
            char st = STY_DEFAULT;
            if (cppKeywords().contains(word) || rootKeywords().contains(word)) st = STY_KEYWORD;
            else if (cppTypes().contains(word)) st = STY_TYPE;
            std::fill(styles.begin() + i, styles.begin() + j, st);
            i = j; continue;
        }
        if (std::isdigit(c)) {
            int j = i;
            while (j < n && (isIdentChar(static_cast<unsigned char>(p[j])) || p[j] == '.' || p[j] == '\'')) j++;
            std::fill(styles.begin() + i, styles.begin() + j, STY_NUMBER);
            i = j; continue;
        }
        if (isOperatorChar(c)) { styles[i] = STY_OPERATOR; i++; continue; }
        i++;
    }
    return styles;
}
} // namespace


Macros::Macros(FileManager::RootObj obj, QWidget *parent, MainWindow *mainwindow ) :
    QWidget(parent),
    ui(new Ui::Macros),
    RObject(obj, false),
    m_mainwindow(mainwindow),
    file(nullptr)
{
    ui->setupUi(this);
    new HtmlToolTip(ui->button_info, "qrc:/source/webside/tooltips/macros.html");
    file = new QFile(obj.filePath);
    QString content = "";
    if (file->open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(file);
        in.setEncoding(QStringConverter::Utf8);
        content = in.readAll();
        file->close();
        file = nullptr;
    } else {
        qWarning() << "Не удалось открыть файл:" << obj.filePath;
        content = "// Ошибка: Не удалось загрузить файл\n" + obj.filePath;
    }

    codeEditor = new ScintillaEdit(this);
    codeEditor->setCodePage(65001);
    codeEditor->setTabWidth(4);
    codeEditor->setUseTabs(false);
    codeEditor->setCaretLineVisible(true);
    codeEditor->setCaretLineBack(0xF0F0F0);

    ui->verticalLayout_2->addWidget(codeEditor);


    codeEditor->setText(content.toUtf8().constData());
    codeEditor->colourise(0, -1);
    codeEditor->styleSetFont(kDefaultStyle, "Consolas");
    codeEditor->styleSetSize(kDefaultStyle, 11);
    codeEditor->styleClearAll();

    auto setStyle = [this](int style, long fore, bool bold, bool italic) {
        codeEditor->styleSetFore(style, fore);
        codeEditor->styleSetBold(style, bold);
        codeEditor->styleSetItalic(style, italic);
    };
    setStyle(STY_DEFAULT,     COLREF(0x00, 0x00, 0x00), false, false);
    setStyle(STY_KEYWORD,     COLREF(0x00, 0x00, 0xFF), true,  false);
    setStyle(STY_TYPE,        COLREF(0x2B, 0x91, 0xAF), false, false);
    setStyle(STY_COMMENT,     COLREF(0x00, 0x80, 0x00), false, true);
    setStyle(STY_COMMENTLINE, COLREF(0x00, 0x80, 0x00), false, true);
    setStyle(STY_STRING,      COLREF(0xA3, 0x15, 0x15), false, false);
    setStyle(STY_CHAR,        COLREF(0xA3, 0x15, 0x15), false, false);
    setStyle(STY_NUMBER,      COLREF(0x09, 0x86, 0x58), false, false);
    setStyle(STY_PREPROC,     COLREF(0x80, 0x00, 0x80), false, false);
    setStyle(STY_OPERATOR,    COLREF(0x00, 0x00, 0x00), false, false);


    auto updateLineNumberWidth = [this]() {
        const long lines = codeEditor->lineCount();
        int digits = 1; long n = lines - 1;
        while (n >= 10) { digits++; n /= 10; }
        const long width = qBound(24L, 8L * digits + 8L, 70L);
        codeEditor->setMarginWidthN(0, width);
    };

    codeEditor->setMarginTypeN(0, 1);
    updateLineNumberWidth();
    codeEditor->setMarginTypeN(1, 0);
    codeEditor->setMarginWidthN(1, 16);


    codeEditor->autoCSetSeparator('?');
    codeEditor->autoCSetIgnoreCase(true);
    codeEditor->autoCSetAutoHide(true);

    struct EditorState { bool inEditAction = false; };
    auto state = std::make_shared<EditorState>();


    connect(codeEditor, &ScintillaEditBase::linesAdded, this, [updateLineNumberWidth](Scintilla::Position) {
        updateLineNumberWidth();
    });


    connect(codeEditor, &ScintillaEditBase::styleNeeded, this, [this](Scintilla::Position position) {
        long upTo = static_cast<long>(position);
        const long length = codeEditor->textLength();
        if (upTo > length) upTo = length;
        if (upTo <= 0) return;

        const QByteArray text = codeEditor->get_text_range(0, upTo);
        const QByteArray styles = styleCpp(text);
        const int n = styles.size();

        codeEditor->startStyling(0, 0);
        int i = 0;
        while (i < n) {
            const char st = styles.at(i); int j = i + 1;
            while (j < n && styles.at(j) == st) j++;
            codeEditor->setStyling(j - i, static_cast<unsigned char>(st));
            i = j;
        }
    });
    connect(codeEditor, &ScintillaEditBase::charAdded, this, [this, state](int ch) {
        const char c = static_cast<char>(ch);
        const long pos = codeEditor->currentPos();

        if (c == '\r' || c == '\n') {
            long line = codeEditor->lineFromPosition(pos);
            if (line > 0) {
                long prevLine = line - 1;
                long indent = codeEditor->lineIndentation(prevLine);
                long prevLineEnd = codeEditor->lineEndPosition(prevLine);
                char lastChar = 0;

                while (prevLineEnd > codeEditor->positionFromLine(prevLine)) {
                    char checkChar = static_cast<char>(codeEditor->charAt(prevLineEnd - 1));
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
                codeEditor->setLineIndentation(line, indent);
                codeEditor->gotoPos(codeEditor->positionFromLine(line) + indent);
                state->inEditAction = false;
            }
            return;
        }

        if (pos > 1) {
            const int style = static_cast<int>(codeEditor->styleAt(pos - 2));
            if (style == STY_STRING || style == STY_CHAR || style == STY_COMMENT || style == STY_COMMENTLINE)
                return;
        }

        auto handleOpen = [this](char closeChar, long currentPos) {
            if (static_cast<char>(codeEditor->charAt(currentPos)) != closeChar) {
                codeEditor->insertText(currentPos, QByteArray(1, closeChar));
                codeEditor->setSel(currentPos, currentPos);
            }
        };
        auto handleClose = [this](char closeChar, long currentPos) {
            if (static_cast<char>(codeEditor->charAt(currentPos)) == closeChar) {
                codeEditor->deleteRange(currentPos, 1);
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
                if (static_cast<char>(codeEditor->charAt(pos)) == c) codeEditor->deleteRange(pos, 1);
                break;
            }
            if (static_cast<char>(codeEditor->charAt(pos)) != c) {
                codeEditor->insertText(pos, QByteArray(1, c));
                codeEditor->setSel(pos, pos);
            }
            break;
        }

        if (std::isalpha(static_cast<unsigned char>(c)) || c == '_') {
            long currentPos = codeEditor->currentPos();
            long startPos = currentPos;
            while (startPos > 0 && isIdentChar(static_cast<unsigned char>(codeEditor->charAt(startPos - 1)))) {
                startPos--;
            }
            if (currentPos - startPos >= 2) {
                codeEditor->autoCShow(currentPos - startPos, CppCompletionList());
            }
        }
    });

}
Macros::~Macros() {
    delete ui;
}
void Macros::on_pushButton_clicked()
{
    if (!m_mainwindow || !m_mainwindow->m_consoleArea)
        return;
    if (file) file = nullptr;

    file = new QFile(obj.filePath);
    if (file->open(QIODevice::WriteOnly | QIODevice::Text)) {
        int length = codeEditor->textLength() + 1;
        QByteArray contentBytes = codeEditor->getText(length);
        file->write(contentBytes);
        file->close();
    } else {
        qWarning() << "Не удалось открыть файл:" << obj.filePath;
    }

    // Панель-цель убрана: CreatePost сам выберет нижнюю зону манагера.
    m_mainwindow->m_consoleArea->CreatePost(obj.filePath, m_mainwindow->m_consoleDock);
}

