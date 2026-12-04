#ifndef NOTIFY_H
#define NOTIFY_H

#include <QWidget>
#include <QString>
#include <QLabel>
#include <QPushButton>
#include <QFrame>
#include <QScrollArea>
#include <QTimer>
#include <QPropertyAnimation>
#include <QList>
#include <QEvent>
#include <QPixmap>
#include <QIcon>

class Notify : public QWidget {
    Q_OBJECT

public:
    enum  Type {
        Ok,
        Error,
        Warning
    };

    static void Show(const QString &title,
                     const QString &text,
                     Type type = Type::Ok,
                     int lifetimeMs = 4000);

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    explicit Notify(const QString &title,
                    const QString &text,
                    Type type,
                    int lifetimeMs);
    ~Notify() override;

    void initUi();
    void applyStyles();
    void copyToClipboard();

    QIcon renderBadgeIcon() const;
    QIcon renderActionIcon(bool isCopyIcon, bool copiedState = false) const;

    void startShowAnimation();
    void startCloseAnimation();

    static void updatePositions();
    static QList<Notify*> s_activeNotifications;

    QString m_titleText;
    QString m_mainText;
    Type m_type;
    int m_lifetimeMs;
    int m_remainingMs;
    bool m_isClosing = false;

    QFrame *m_container;
    QLabel *m_iconLabel;
    QLabel *m_titleLabel;
    QScrollArea *m_bodyScroll;
    QLabel *m_bodyLabel;
    QPushButton *m_copyBtn;
    QPushButton *m_closeBtn;

    QTimer *m_lifeTimer;
    QPropertyAnimation *m_fadeAnim;
    QPropertyAnimation *m_moveAnim;
};

#endif // NOTIFY_H
