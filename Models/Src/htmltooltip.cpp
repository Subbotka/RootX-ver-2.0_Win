#include "Models/Head/htmltooltip.h"
#include <QVBoxLayout>
#include <QWebEngineSettings>
#include <QUrl>

HtmlToolTip::HtmlToolTip(QWidget* widget, const QString& htmlFilePath)
    : QWebEngineView(widget), m_target(widget)
{
    if (!widget) return;
    setWindowFlags(Qt::Window | Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    setAttribute(Qt::WA_TranslucentBackground);
    setFixedSize(460, 500);

    if (this->page()) {
        this->page()->setBackgroundColor(Qt::transparent);
    }

    QWebEngineSettings* s = settings();
    s->setAttribute(QWebEngineSettings::JavascriptEnabled, true);
    s->setAttribute(QWebEngineSettings::PluginsEnabled, false);
    s->setAttribute(QWebEngineSettings::LocalStorageEnabled, false);
    s->setAttribute(QWebEngineSettings::ShowScrollBars, false);

    load(QUrl(htmlFilePath));
    hide();

    m_target->installEventFilter(this);
    this->installEventFilter(this);
}


bool HtmlToolTip::eventFilter(QObject* watched, QEvent* event) {

    if (m_target.isNull()) {
        return QWebEngineView::eventFilter(watched, event);
    }

    if (watched == m_target && event->type() == QEvent::ToolTip) {
        QHelpEvent* helpEvent = static_cast<QHelpEvent*>(event);
        QPoint mousePos = helpEvent->globalPos();
        QScreen* screen = QGuiApplication::screenAt(mousePos);
        if (!screen) screen = QGuiApplication::primaryScreen();

        if (screen) {
            QRect screenGeom = screen->availableGeometry();
            QSize tooltipSize = size();
            int tarX = mousePos.x() + 15;
            int tarY = mousePos.y() + 15;


            if (tarX + tooltipSize.width() > screenGeom.right()) {
                tarX = mousePos.x() - tooltipSize.width() - 15;
            }

            if (tarY + tooltipSize.height() > screenGeom.bottom()) {
                tarY = mousePos.y() - tooltipSize.height() - 15;
            }

            if (tarX < screenGeom.left()) tarX = screenGeom.left();
            if (tarY < screenGeom.top()) tarY = screenGeom.top();

            move(tarX, tarY);
        }

        show();
        return true;
    }

    if (event->type() == QEvent::Leave) {
        QPointer<HtmlToolTip> weakThis(this);

        QTimer::singleShot(50, this, [weakThis]() {
            if (!weakThis || weakThis->m_target.isNull()) return;

            QPoint cursorSub = QCursor::pos();
            bool isCtrlPressed = (QGuiApplication::keyboardModifiers() & Qt::ControlModifier);

            if (isCtrlPressed && weakThis->geometry().contains(cursorSub)) {
                return;
            }

            QRect targetGeom = weakThis->m_target->geometry();
            QPoint localCursor = weakThis->m_target->mapFromGlobal(cursorSub);

            if (!targetGeom.contains(localCursor) && !weakThis->geometry().contains(cursorSub)) {
                weakThis->hide();
            }

            if (weakThis->geometry().contains(cursorSub) && !isCtrlPressed) {
                weakThis->hide();
            }
        });
    }

    return QWebEngineView::eventFilter(watched, event);
}