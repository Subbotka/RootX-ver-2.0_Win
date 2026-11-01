
#include <QWidget>
#include <QEvent>
#include <QHelpEvent>
#include <QWebEngineSettings>
#include <QVBoxLayout>
#include <QString>
#include <QUrl>
#include <QPoint>
#include <QSize>
#include <QGuiApplication>
#include <QDir>
#include <QTimer>
#include <QScreen>
#include <QPointer>


class HtmlToolTip : public QWebEngineView {

public:
    HtmlToolTip(QWidget* widget, const QString& htmlFilePath);
protected:
    bool eventFilter(QObject* watched, QEvent* event) override;
private:
    QPointer<QWidget> m_target;
};