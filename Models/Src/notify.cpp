#include "Models/Head/notify.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGraphicsDropShadowEffect>
#include <QGuiApplication>
#include <QClipboard>
#include <QScreen>
#include <QPainter>
#include <QPainterPath>
#include <QPen>
#include <QColor>
#include <QEasingCurve>
#include <algorithm>

QList<Notify*> Notify::s_activeNotifications;

void Notify::Show(const QString &title, const QString &text, Type type, int lifetimeMs) {
    auto *notify = new Notify(title, text, type, lifetimeMs);
    s_activeNotifications.append(notify);
    notify->startShowAnimation();
    updatePositions();
}

Notify::Notify(const QString &title,
               const QString &text,
               Type type,
               int lifetimeMs)
    : QWidget(nullptr),
    m_titleText(title),
    m_mainText(text),
    m_type(type),
    m_lifetimeMs(lifetimeMs),
    m_remainingMs(lifetimeMs) {

    setAttribute(Qt::WA_DeleteOnClose);

    initUi();
    applyStyles();

    m_fadeAnim = new QPropertyAnimation(this, "windowOpacity", this);
    m_fadeAnim->setDuration(200);
    m_fadeAnim->setEasingCurve(QEasingCurve::OutCubic);

    m_moveAnim = new QPropertyAnimation(this, "pos", this);
    m_moveAnim->setDuration(200);
    m_moveAnim->setEasingCurve(QEasingCurve::OutCubic);


    m_lifeTimer = new QTimer(this);
    m_lifeTimer->setSingleShot(true);
    connect(m_lifeTimer, &QTimer::timeout, this, &Notify::startCloseAnimation);
}

Notify::~Notify() {
    s_activeNotifications.removeAll(this);
    updatePositions();
}

void Notify::initUi() {
    setWindowFlags(Qt::FramelessWindowHint | Qt::Tool | Qt::WindowStaysOnTopHint);
    setAttribute(Qt::WA_TranslucentBackground);

    const int cardWidth = 360;
    const int shadowMargin = 10;
    setFixedWidth(cardWidth + shadowMargin * 2);

    m_container = new QFrame(this);
    m_container->setObjectName("Container");
    m_container->setFixedWidth(cardWidth);
    m_container->installEventFilter(this);

    auto *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(14);
    shadow->setXOffset(0);
    shadow->setYOffset(3);
    shadow->setColor(QColor(0, 0, 0, 35));
    m_container->setGraphicsEffect(shadow);

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(shadowMargin, shadowMargin, shadowMargin, shadowMargin);
    mainLayout->setSizeConstraint(QLayout::SetFixedSize);
    mainLayout->addWidget(m_container);

    auto *cardLayout = new QHBoxLayout(m_container);
    cardLayout->setContentsMargins(14, 12, 10, 12);
    cardLayout->setSpacing(10);


    m_iconLabel = new QLabel(this);
    m_iconLabel->setFixedSize(20, 20);
    m_iconLabel->setPixmap(renderBadgeIcon().pixmap(32, 32));
    cardLayout->addWidget(m_iconLabel, 0, Qt::AlignTop);

    auto *textLayout = new QVBoxLayout();
    textLayout->setSpacing(4);
    textLayout->setContentsMargins(0, 0, 0, 0);

    const int textWidth = 250;
    const int maxBodyHeight = 120;
    auto insertSoftBreaks = [](const QString &str) -> QString {
        QString result;
        result.reserve(str.size() + str.size() / 15);
        int runLength = 0;
        for (QChar ch : str) {
            result.append(ch);
            if (ch.isSpace()) {
                runLength = 0;
            } else if (++runLength >= 20) {
                result.append(QChar(0x200B));
                runLength = 0;
            }
        }
        return result;
    };

    m_titleLabel = new QLabel(this);
    m_titleLabel->setObjectName("TitleLabel");
    m_titleLabel->setFixedWidth(textWidth);
    m_titleLabel->setWordWrap(true);
    m_titleLabel->setTextFormat(Qt::PlainText);
    m_titleLabel->setText(insertSoftBreaks(m_titleText));

    m_bodyScroll = new QScrollArea(this);
    m_bodyScroll->setObjectName("BodyScroll");
    m_bodyScroll->setFrameShape(QFrame::NoFrame);
    m_bodyScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_bodyScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    m_bodyScroll->setFixedWidth(textWidth);

    m_bodyLabel = new QLabel(m_bodyScroll);
    m_bodyLabel->setObjectName("BodyLabel");
    m_bodyLabel->setWordWrap(true);
    m_bodyLabel->setTextFormat(Qt::RichText);
    m_bodyLabel->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    m_bodyLabel->setText(insertSoftBreaks(m_mainText));


    int contentHeight = m_bodyLabel->heightForWidth(textWidth);
    if (contentHeight > maxBodyHeight) {
        m_bodyLabel->setFixedWidth(textWidth - 8);
        contentHeight = m_bodyLabel->heightForWidth(textWidth - 8);
    } else {
        m_bodyLabel->setFixedWidth(textWidth);
    }
    m_bodyLabel->setFixedHeight(contentHeight);

    m_bodyScroll->setWidget(m_bodyLabel);
    m_bodyScroll->setFixedHeight(std::min(contentHeight, maxBodyHeight));

    textLayout->addWidget(m_titleLabel);
    textLayout->addWidget(m_bodyScroll);
    cardLayout->addLayout(textLayout, 1);

    auto *actionsRow = new QHBoxLayout();
    actionsRow->setSpacing(2);
    actionsRow->setContentsMargins(0, 0, 0, 0);

    m_copyBtn = new QPushButton(this);
    m_copyBtn->setObjectName("ActionBtn");
    m_copyBtn->setFixedSize(22, 22);
    m_copyBtn->setCursor(Qt::PointingHandCursor);
    m_copyBtn->setToolTip("Копировать");
    m_copyBtn->setIcon(renderActionIcon(true, false));
    m_copyBtn->setIconSize(QSize(13, 13));
    connect(m_copyBtn, &QPushButton::clicked, this, &Notify::copyToClipboard);

    m_closeBtn = new QPushButton(this);
    m_closeBtn->setObjectName("ActionBtn");
    m_closeBtn->setFixedSize(22, 22);
    m_closeBtn->setCursor(Qt::PointingHandCursor);
    m_closeBtn->setToolTip("Закрыть");
    m_closeBtn->setIcon(renderActionIcon(false));
    m_closeBtn->setIconSize(QSize(13, 13));
    connect(m_closeBtn, &QPushButton::clicked, this, &Notify::startCloseAnimation);

    actionsRow->addWidget(m_copyBtn);
    actionsRow->addWidget(m_closeBtn);

    auto *actionsWrapper = new QVBoxLayout();
    actionsWrapper->setContentsMargins(0, 0, 0, 0);
    actionsWrapper->setSpacing(0);
    actionsWrapper->addLayout(actionsRow);
    actionsWrapper->addStretch(1);

    cardLayout->addLayout(actionsWrapper, 0);
}

void Notify::copyToClipboard() {
    QClipboard *clipboard = QGuiApplication::clipboard();
    if (clipboard) {
        QString fullText = m_titleText.isEmpty()
        ? m_mainText
        : QString("%1: %2").arg(m_titleText, m_mainText);
        clipboard->setText(fullText);
    }

    m_copyBtn->setIcon(renderActionIcon(true, true));
    QTimer::singleShot(1500, this, [this]() {
        if (m_copyBtn) {
            m_copyBtn->setIcon(renderActionIcon(true, false));
        }
    });
}

QIcon Notify::renderBadgeIcon() const {
    switch (m_type) {
    case Type::Ok:      return QIcon(":/source/img/accept.png");
    case Type::Warning: return QIcon(":/source/img/error.png");
    case Type::Error:   return QIcon(":/source/img/exclamation.png");
    }
}

QIcon Notify::renderActionIcon(bool isCopyIcon, bool copiedState) const {
    const int size = 13;
    const qreal dpr = qApp->devicePixelRatio();
    QPixmap pixmap(size * dpr, size * dpr);
    pixmap.setDevicePixelRatio(dpr);
    pixmap.fill(Qt::transparent);

    QPainter p(&pixmap);
    p.setRenderHint(QPainter::Antialiasing, true);

    if (isCopyIcon) {
        if (copiedState) {
            QPen pen(QColor("#2E7D32"), 1.7, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
            p.setPen(pen);
            QPainterPath check;
            check.moveTo(2.5, 7.0);
            check.lineTo(5.2, 9.8);
            check.lineTo(10.5, 3.5);
            p.drawPath(check);
        } else {
            QPen pen(QColor("#7A7260"), 1.2, Qt::SolidLine, Qt::SquareCap, Qt::MiterJoin);
            p.setPen(pen);
            p.setBrush(Qt::NoBrush);
            p.drawRect(QRectF(2.0, 1.5, 6.0, 7.0));
            p.setBrush(QColor("#FFFAED"));
            p.drawRect(QRectF(4.5, 4.0, 6.0, 7.0));
        }
    } else {
        QPen pen(QColor("#7A7260"), 1.4, Qt::SolidLine, Qt::RoundCap);
        p.setPen(pen);
        p.drawLine(QPointF(3.0, 3.0), QPointF(10.0, 10.0));
        p.drawLine(QPointF(10.0, 3.0), QPointF(3.0, 10.0));
    }

    return QIcon(pixmap);
}

void Notify::applyStyles() {
    setStyleSheet(R"(
        QFrame#Container {
            background-color: #FFFAED;
            border: 1px solid #FFF1B4;

        }
        QScrollArea#BodyScroll, QScrollArea#BodyScroll > QWidget > QWidget {
            background: transparent;
        }
        QScrollBar:vertical {
            background: transparent;
            width: 5px;
            margin: 0px;
        }
        QScrollBar::handle:vertical {
            background: #E5D38A;
            border-radius: 2px;
        min-height: 20px;
        }
        QScrollBar::handle:vertical:hover {
        background: #D4BE6A;
        }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical,
        QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical {
        height: 0px;
        background: none;
        }
        QLabel#TitleLabel {
        color: #22201B;
        font-size: 13px;
        font-weight: 600;
        }
        QLabel#BodyLabel {
        color: #575246;
        font-size: 12px;
        }
        QPushButton#ActionBtn {
        background-color: transparent;
        border: none;
        border-radius: 3px;
        }
        QPushButton#ActionBtn:hover {
        background-color: #FFF1B4;
        }
        )");
}
void Notify::startShowAnimation() {
    m_titleLabel->adjustSize();
    m_container->adjustSize();
    adjustSize();
    setWindowOpacity(0.0);
    QWidget::show();
    m_fadeAnim->stop();
    m_fadeAnim->setStartValue(0.0);
    m_fadeAnim->setEndValue(1.0);
    m_fadeAnim->start();
    if (m_lifetimeMs > 0) {
        m_lifeTimer->start(m_lifetimeMs);
    }
}
void Notify::startCloseAnimation() {
    if (m_isClosing) return;
    m_isClosing = true;
    s_activeNotifications.removeAll(this);
    updatePositions();
    m_lifeTimer->stop();
    m_fadeAnim->stop();
    m_fadeAnim->setStartValue(windowOpacity());
    m_fadeAnim->setEndValue(0.0);
    connect(m_fadeAnim, &QPropertyAnimation::finished, this, &QWidget::close);
    m_fadeAnim->start();
}
bool Notify::eventFilter(QObject *watched, QEvent *event) {
    if (watched == m_container && !m_isClosing) {
        if (event->type() == QEvent::Enter && m_lifeTimer->isActive()) {
            m_remainingMs = m_lifeTimer->remainingTime();
            m_lifeTimer->stop();
        } else if (event->type() == QEvent::Leave && m_lifetimeMs > 0 && m_remainingMs > 0) {
            m_lifeTimer->start(m_remainingMs);
        }
    }
    return QWidget::eventFilter(watched, event);
}
void Notify::updatePositions() {
    QScreen *screen = QGuiApplication::primaryScreen();
    if (!screen) return;

    QRect screenRect = screen->availableGeometry();
    const int marginLeft = 14;
    const int marginBottom = 14;
    const int spacing = -2;

    int currentBottomY = screenRect.bottom() - marginBottom;

    for (int i = s_activeNotifications.size() - 1; i >= 0; --i) {
        Notify *item = s_activeNotifications[i];
        item->adjustSize();

        int targetX = screenRect.left() + marginLeft;
        int targetY = currentBottomY - item->height();

        if (item->pos().isNull()) {
            item->move(targetX, targetY);
        } else if (item->pos() != QPoint(targetX, targetY)) {
            item->m_moveAnim->stop();
            item->m_moveAnim->setStartValue(item->pos());
            item->m_moveAnim->setEndValue(QPoint(targetX, targetY));
            item->m_moveAnim->start();
        }

        currentBottomY = targetY - spacing;
    }
}
