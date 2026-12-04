#ifndef CODEAREA_H
#define CODEAREA_H

#include <QWidget>
#include "Models/Lib/Scintilla/ScintillaEdit.h"
#include <QVBoxLayout>
class CodeArea : public QWidget
{
private:
    ScintillaEdit *codeEditor;
    QVBoxLayout *vericalLay;
public:
    CodeArea(QWidget *parent = nullptr);
    ScintillaEdit* getCodeEditor()
                    {return codeEditor? codeEditor : nullptr;}

    void setupContent(const QString &str);
    void setText(const QString &str)
        {if (codeEditor) codeEditor->setText(str.toUtf8().constData());}
};

#endif // CODEAREA_H
