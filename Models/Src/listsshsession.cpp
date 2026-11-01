#include "Models/Head/listsshsession.h"
#include "Models/Head/editorsshsession.h"
#include "Models/Head/mainwindow.h"
#include "Models/Lib/sshmanager.h"
#include "ui_listsshsession.h"
#include <QTcpSocket>
#include <QElapsedTimer>
#include <QDebug>
#include <QSettings>
#include <QCoreApplication>
#include <QUuid>
#include <QDateTime>
#include <QDir>
#include <QFileInfo>
#include <QMessageBox>

namespace {

QString sessionStorePath()
{
    return QCoreApplication::applicationDirPath() + "/I_m_a_lazy_coder.ini";
}

QString activeSessionPageKey(SshController *ssh)
{
    if (!ssh) return QString();
    return QString("ssh_%1_%2_%3")
        .arg(ssh->getUserNameSession(), ssh->getHostNameSession())
        .arg(ssh->getHostPortSession());
}

} // namespace

ListSshSession::ListSshSession(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ListSshSession)
    , lastsshsession(0)
{
    ui->setupUi(this);
    ui->listhystory->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->listhystory->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->listhystory->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(ui->listhystory, &QWidget::customContextMenuRequested,
            this, &ListSshSession::onHistoryContextMenu);

    ActiveSessionlist.clear();
    SetupSaveHistorySession();

    updateTimer = new QTimer(this);
    connect(updateTimer, &QTimer::timeout, this, [this]() {
        Updatelistsession(false);

        for (int i = 0; i < ActiveSessionlist.size(); ++i) {
            SshController *ssh = ActiveSessionlist[i];
            if (!ssh) continue;
            getPing(ssh->getHostNameSession(), ssh->getHostPortSession(), i);
        }
    });
    updateTimer->start(5000);
}

ListSshSession::~ListSshSession()
{
    if (updateTimer)
        updateTimer->stop();

    for (SshController *ssh : ActiveSessionlist) {
        if (!ssh)
            continue;
        if (ssh->isConnected())
            ssh->disconnect();
        delete ssh;
    }
    ActiveSessionlist.clear();

    delete ui;
}

void ListSshSession::OpenPageSessionFolder(SshController *ssh)
{
    if (!ssh) return;
    if (!MainWindow::core() || !MainWindow::core()->m_workingArea) return;

    SshManager *sshmanager = new SshManager(nullptr, ssh);
    const QString title = ssh->getUserNameSession() + "@" + ssh->getHostNameSession();
    const QString pageKey = activeSessionPageKey(ssh);

    MainWindow::core()->m_workingArea->AddWidget(
        sshmanager, title, ":/source/img/server.png", pageKey, true);
}

int ListSshSession::AddActiveSessionList(SshController::User user)
{
    const int existing = getUserId(user);
    if (existing >= 0) {
        SshController *ssh = ActiveSessionlist[existing];
        if (ssh && ssh->isConnected())
            return existing;

        // Соединение потеряно — ну и нахуй его.
        RemActiveSessionList(existing);
    }

    SshController* ssh = new SshController();
    connect(ssh, &SshController::connectionError, this, [](const QString &msg){
        qWarning() << "[SSH] error:" << msg;
    });

    const bool ok = ssh->connectToHost(user);
    qDebug() << "[SSH] AddActiveSessionList:"
             << "user =" << user.name << user.host << user.port
             << "isUseSshKey =" << user.isUseSshKey
             << "password.len =" << user.password.size()
             << "privatekey =" << user.privatekey
             << "ok =" << ok
             << "isConnected =" << ssh->isConnected();

    if (ok && ssh->isConnected()) {
        ActiveSessionlist.append(ssh);
        qDebug() << "[SSH] added, size =" << ActiveSessionlist.size();
        Updatelistsession(false);
        return ActiveSessionlist.size() - 1;
    }

    delete ssh;
    return -1;
}

int ListSshSession::OpenActiveSession(const SshController::User &user)
{
    const int id = AddActiveSessionList(user);
    if (id < 0 || id >= ActiveSessionlist.size() || !ActiveSessionlist[id])
        return -1;

    OpenPageSessionFolder(ActiveSessionlist[id]);
    return id;
}

void ListSshSession::RemActiveSessionList(int id)
{
    if (id < 0 || id >= ActiveSessionlist.size()) return;

    if (ActiveSessionlist[id]) {
        if (MainWindow::core() && MainWindow::core()->m_workingArea)
            MainWindow::core()->m_workingArea->ClosePage(activeSessionPageKey(ActiveSessionlist[id]));

        if (ActiveSessionlist[id]->isConnected())
            ActiveSessionlist[id]->disconnect();
        delete ActiveSessionlist[id];
    }
    ActiveSessionlist.removeAt(id);

    QHash<int, qint64> shifted;
    for (auto it = m_latency.begin(); it != m_latency.end(); ++it) {
        int k = it.key();
        if (k > id)      shifted[k - 1] = it.value();
        else if (k < id) shifted[k]     = it.value();
    }
    m_latency = shifted;

    Updatelistsession(true);
}

int ListSshSession::getUserId(SshController::User user) const
{
    for (int i = 0; i < ActiveSessionlist.size(); ++i) {
        if (ActiveSessionlist[i] &&
            ActiveSessionlist[i]->getUserNameSession() == user.name &&
            ActiveSessionlist[i]->getHostNameSession() == user.host &&
            ActiveSessionlist[i]->getHostPortSession() == user.port) {
            return i;
        }
    }
    return -1;
}

QWidget* ListSshSession::createContent(const QString& name, const QString& host)
{
    QWidget *rowWidget = new QWidget();
    rowWidget->setObjectName("widget_2");
    rowWidget->setAttribute(Qt::WA_StyledBackground, true);

    rowWidget->setStyleSheet(
        "#widget_2 {"
        "  background-color: #868789;"
        "  border: 1px solid #757678;"
        "}"
        );

    QHBoxLayout *mainLayout = new QHBoxLayout(rowWidget);
    mainLayout->setContentsMargins(10, 8, 10, 8);
    mainLayout->setSpacing(12);

    QLabel *iconLabel = new QLabel(rowWidget);
    iconLabel->setFixedSize(40, 40);
    iconLabel->setPixmap(QPixmap(":/source/img/server.png"));
    iconLabel->setAlignment(Qt::AlignCenter);
    iconLabel->setStyleSheet(
        "QLabel {"
        "  background: transparent;"
        "  border: 1px solid #757678;"
        "  border-radius: 4px;"
        "  color: #ffffff;"
        "  font-size: 16px;"
        "  font-weight: bold;"
        "}"
        );

    QVBoxLayout *textLayout = new QVBoxLayout();
    textLayout->setSpacing(2);
    textLayout->setContentsMargins(0, 0, 0, 0);

    QHBoxLayout *titleLayout = new QHBoxLayout();
    titleLayout->setSpacing(8);
    titleLayout->setContentsMargins(0, 0, 0, 0);

    QLabel *titleLabel = new QLabel(name, rowWidget);
    titleLabel->setStyleSheet(
        "font-size: 14px;"
        "font-weight: 500;"
        "color: white;"
        "background: transparent;"
        );

    QLabel *subtitleLabel = new QLabel(name + "@" + host, rowWidget);
    subtitleLabel->setStyleSheet(
        "font-size: 12px;"
        "color: white;"
        "background: transparent;"
        );

    titleLayout->addWidget(titleLabel);
    titleLayout->addStretch();

    textLayout->addLayout(titleLayout);
    textLayout->addWidget(subtitleLabel);

    mainLayout->addWidget(iconLabel);
    mainLayout->addLayout(textLayout);
    mainLayout->addStretch();

    return rowWidget;
}

void ListSshSession::SetupSaveHistorySession()
{
    QSettings settings(SessionStorePath(), QSettings::IniFormat);

    QStringList itemsList = settings.childGroups();
    std::reverse(itemsList.begin(), itemsList.end());

    for (const QString &uid : itemsList) {
        settings.beginGroup(uid);
        QString name = settings.value("name").toString();
        QString host = settings.value("host").toString();
        int port = settings.value("port", 22).toInt();
        bool isPrivateKey = settings.value("isPrivateKey").toBool();
        QString verefy = settings.value("verefy").toString();
        settings.endGroup();

        if (name.isEmpty() || host.isEmpty())
            continue;

        QWidget *rowWidget = createContent(name, host);
        QListWidgetItem *item = new QListWidgetItem(ui->listhystory);

        item->setData(Qt::UserRole,     name);
        item->setData(Qt::UserRole + 1, host);
        item->setData(Qt::UserRole + 2, port);
        item->setData(Qt::UserRole + 3, isPrivateKey);
        item->setData(Qt::UserRole + 4, verefy);
        item->setData(Qt::UserRole + 5, uid);
        item->setToolTip(QString("%1@%2:%3\nДвойной щелчок — подключиться")
                             .arg(name, host)
                             .arg(port));

        item->setSizeHint(rowWidget->sizeHint());
        ui->listhystory->setItemWidget(item, rowWidget);
    }
}

void ListSshSession::RefreshHistorySession()
{
    ui->listhystory->clear();
    SetupSaveHistorySession();
}

QString ListSshSession::SaveHistorySession(const SshController::User &user, const QString &uid)
{

    // Когда я буду трезвым и у меня будет желание (этого не будет) может быть сделаю криптор пароля
    // Я считаю если у пользователя нету грамонтности и к примеру он поймал вирус и уж не дай бог он перехватит
    // I_m_a_lazy_coder (Я ленивый кодер)
    if (user.name.isEmpty() || user.host.isEmpty() || user.port <= 0)
        return QString();

    QSettings settings(SessionStorePath(), QSettings::IniFormat);

    QString id = uid.trimmed();
    if (id.isEmpty() || !settings.childGroups().contains(id))
        id = QUuid::createUuid().toString(QUuid::WithoutBraces);

    settings.beginGroup(id);
    settings.setValue("name", user.name);
    settings.setValue("host", user.host);
    settings.setValue("port", user.port);
    settings.setValue("isPrivateKey", user.isUseSshKey);
    settings.setValue("verefy", user.isUseSshKey ? user.privatekey : user.password);
    if (!settings.contains("created"))
        settings.setValue("created", QDateTime::currentDateTimeUtc().toString(Qt::ISODate));
    settings.setValue("lastUsed", QDateTime::currentDateTimeUtc().toString(Qt::ISODate));
    settings.endGroup();
    settings.sync();

    if (settings.status() != QSettings::NoError)
        return QString();

    return id;
}

bool ListSshSession::LoadHistorySession(const QString &uid, SshController::User &user) const
{
    const QString id = uid.trimmed();
    if (id.isEmpty())
        return false;

    QSettings settings(SessionStorePath(), QSettings::IniFormat);
    if (!settings.childGroups().contains(id))
        return false;

    settings.beginGroup(id);
    const QString name = settings.value("name").toString();
    const QString host = settings.value("host").toString();
    const int port = settings.value("port", 22).toInt();
    const bool isPrivateKey = settings.value("isPrivateKey").toBool();
    const QString verefy = settings.value("verefy").toString();
    settings.endGroup();

    if (name.isEmpty() || host.isEmpty())
        return false;

    user = SshController::User();
    user.name = name;
    user.host = host;
    user.port = (port > 0 && port <= 65535) ? port : 22;
    user.isUseSshKey = isPrivateKey;
    if (isPrivateKey)
        user.privatekey = verefy;
    else
        user.password = verefy;

    return true;
}

bool ListSshSession::RemoveHistorySession(const QString &uid)
{
    const QString id = uid.trimmed();
    if (id.isEmpty())
        return false;

    QSettings settings(SessionStorePath(), QSettings::IniFormat);
    if (!settings.childGroups().contains(id))
        return false;

    settings.remove(id);
    settings.sync();

    return settings.status() == QSettings::NoError && !settings.childGroups().contains(id);
}

QString ListSshSession::SessionStorePath()
{
    return sessionStorePath();
}

void ListSshSession::Updatelistsession(bool isRef)
{
    if (isRef) {
        lastsshsession = 0;

        for (int i = ui->verticalLayout_3->count() - 1; i >= 0; --i) {
            QLayoutItem *li = ui->verticalLayout_3->itemAt(i);
            QWidget *w = li ? li->widget() : nullptr;
            if (w && w->property("isSessionButton").toBool()) {
                ui->verticalLayout_3->takeAt(i);
                w->deleteLater();
            }
        }
    }

    QString buttonStyle =
        "QPushButton {"
        "  background-color: #868789;"
        "  border: 1px solid #757678;"
        "  border-radius: 4px;"
        "  text-align: left;"
        "  padding: 6px 12px;"
        "  font-size: 14px;"
        "  font-weight: bold;"
        "  color: #FFFFFF;"
        "}"
        "QPushButton:hover {"
        "  background-color: #757678;"
        "}"
        "QPushButton:pressed {"
        "  background-color: #636466;"
        "}";

    if (ActiveSessionlist.size() > lastsshsession) {
        for (int i = lastsshsession; i < ActiveSessionlist.size(); ++i) {
            QString name = ActiveSessionlist[i]->getUserNameSession()
            + "@\n"
                + ActiveSessionlist[i]->getHostNameSession();

            QPushButton* btn = new QPushButton(name);
            btn->setFixedHeight(60);
            btn->setStyleSheet(buttonStyle);
            btn->setContextMenuPolicy(Qt::CustomContextMenu);
            btn->setIcon(QIcon(":/source/img/server.png"));
            btn->setProperty("sessionIndex", i);
            btn->setProperty("isSessionButton", true);

            qint64 ms = m_latency.value(i, -1);
            if (ms < 0) {
                btn->setToolTip("Состояние соединения: нет ответа");
            } else {
                QString state = (ms < 200) ? "Хорошо" : (ms < 800 ? "Средне" : "Плохо");
                btn->setToolTip(QString("Состояние соединения: %1 — %2ms ").arg(state).arg(ms));
            }

            QMenu* menu = new QMenu(btn);
            QAction* delAction = menu->addAction("Закрыть");

            connect(delAction, &QAction::triggered, this, [this, btn]() {
                int idx = btn->property("sessionIndex").toInt();
                RemActiveSessionList(idx);
            });

            connect(btn, &QPushButton::clicked, this, [this, btn]() {
                const int idx = btn->property("sessionIndex").toInt();
                if (idx < 0 || idx >= ActiveSessionlist.size())
                    return;
                OpenPageSessionFolder(ActiveSessionlist[idx]);
            });

            connect(btn, &QPushButton::customContextMenuRequested, [menu](const QPoint&) {
                menu->exec(QCursor::pos());
            });

            ui->verticalLayout_3->addWidget(btn);
        }
        lastsshsession = ActiveSessionlist.size();
    }
}

void ListSshSession::on_listhystory_itemDoubleClicked(QListWidgetItem *item)
{
    if (!item) return;

    QString name         = item->data(Qt::UserRole).toString();
    QString host         = item->data(Qt::UserRole + 1).toString();
    int     port         = item->data(Qt::UserRole + 2).toInt();
    bool    isPrivateKey = item->data(Qt::UserRole + 3).toBool();
    QString verefy       = item->data(Qt::UserRole + 4).toString();

    SshController::User u;
    u.name = name;
    u.host = host;
    u.port = port;
    if (isPrivateKey) {
        u.privatekey  = verefy;
        u.isUseSshKey = true;
    } else {
        u.password    = verefy;
        u.isUseSshKey = false;
    }

    if (OpenActiveSession(u) < 0) {
        qWarning() << "session not found after AddActiveSessionList for" << name << host << port;
        QMessageBox::critical(
            this, "Подключение",
            QString("Не удалось подключиться к %1@%2:%3.").arg(name, host).arg(port));
    }
}

void ListSshSession::getPing(const QString &host, int port, int sessionIndex)
{
    QTcpSocket *socket = new QTcpSocket(this);
    QElapsedTimer timer;
    timer.start();

    connect(socket, &QTcpSocket::connected, this,
            [this, socket, timer, sessionIndex]() mutable {
                qint64 ms = timer.elapsed();
                m_latency[sessionIndex] = ms;

                for (int i = 0; i < ui->verticalLayout_3->count(); ++i) {
                    QWidget *w = ui->verticalLayout_3->itemAt(i)->widget();
                    if (!w || !w->property("isSessionButton").toBool()) continue;
                    if (w->property("sessionIndex").toInt() != sessionIndex) continue;

                    QPushButton *btn = qobject_cast<QPushButton*>(w);
                    if (btn) {
                        QString state = (ms < 200) ? "Хорошо" : (ms < 800 ? "Средне" : "Плохо");
                        btn->setToolTip(QString("Состояние соединения: %1 — %2ms").arg(state).arg(ms));
                    }
                    break;
                }

                socket->deleteLater();
            });

    connect(socket, &QTcpSocket::errorOccurred, this,
            [this, socket, sessionIndex](QAbstractSocket::SocketError) {
                m_latency[sessionIndex] = -1;

                for (int i = 0; i < ui->verticalLayout_3->count(); ++i) {
                    QWidget *w = ui->verticalLayout_3->itemAt(i)->widget();
                    if (!w || !w->property("isSessionButton").toBool()) continue;
                    if (w->property("sessionIndex").toInt() != sessionIndex) continue;

                    QPushButton *btn = qobject_cast<QPushButton*>(w);
                    if (btn) btn->setToolTip("Состояние соединения: нет ответа");
                    break;
                }

                socket->deleteLater();
            });

    socket->connectToHost(host, port);
}

void ListSshSession::OpenEditor(const QString &uid, const SshController::User &user, bool isNew)
{
    if (!MainWindow::core() || !MainWindow::core()->m_workingArea)
        return;

    EditorSshSession *editor = new EditorSshSession(nullptr, this, isNew);
    if (!isNew)
        editor->setSession(uid, user);

    const QString pageKey = isNew
                              ? QString("ssh_editor_new_%1").arg(QUuid::createUuid().toString(QUuid::WithoutBraces))
                              : QString("ssh_editor_%1").arg(uid);
    editor->setPageName(pageKey);

    connect(editor, &EditorSshSession::sessionSaved, this, [this](const QString &savedUid) {
        for (int i = 0; i < ui->listhystory->count(); ++i) {
            QListWidgetItem *item = ui->listhystory->item(i);
            if (item && item->data(Qt::UserRole + 5).toString() == savedUid) {
                ui->listhystory->setCurrentItem(item);
                break;
            }
        }
    });

    const QString title = isNew
                              ? QString("Новая SSH-сессия")
                              : QString("Изменить: %1@%2").arg(user.name, user.host);

    MainWindow::core()->m_workingArea->AddWidget(
        editor, title, ":/source/img/server.png", pageKey, true);
}

void ListSshSession::on_add_button_clicked()
{
    SshController::User user;
    user.port = 22;
    OpenEditor(QString(), user, true);
}

void ListSshSession::on_edit_button_clicked()
{
    QListWidgetItem *item = ui->listhystory->currentItem();
    if (!item) {
        QMessageBox::information(this, "Изменить сессию",
                                 "Выберите сохранённую сессию в списке.");
        return;
    }

    const QString uid = item->data(Qt::UserRole + 5).toString();
    SshController::User user;
    if (!LoadHistorySession(uid, user)) {
        QMessageBox::warning(this, "Изменить сессию",
                             "Не удалось прочитать сохранённую сессию.");
        RefreshHistorySession();
        return;
    }

    OpenEditor(uid, user, false);
}

void ListSshSession::on_del_button_clicked()
{
    QListWidgetItem *item = ui->listhystory->currentItem();
    if (!item) {
        QMessageBox::information(this, "Удалить сессию",
                                 "Выберите сохранённую сессию в списке.");
        return;
    }

    const QString uid = item->data(Qt::UserRole + 5).toString();
    const QString name = item->data(Qt::UserRole).toString();
    const QString host = item->data(Qt::UserRole + 1).toString();

    const auto answer = QMessageBox::question(
        this, "Удалить сессию",
        QString("Удалить сохранённую сессию %1@%2?").arg(name, host),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);

    if (answer != QMessageBox::Yes)
        return;

    if (!RemoveHistorySession(uid)) {
        QMessageBox::warning(this, "Удалить сессию",
                             "Не удалось удалить сохранённую сессию.");
        return;
    }

    RefreshHistorySession();
}

void ListSshSession::on_info_button_clicked()
{
    QListWidgetItem *item = ui->listhystory->currentItem();
    if (!item) {
        QMessageBox::information(
            this, "SSH-сессии",
            "Выберите сохранённую сессию, чтобы посмотреть информацию о ней.");
        return;
    }

    const QString name = item->data(Qt::UserRole).toString();
    const QString host = item->data(Qt::UserRole + 1).toString();
    const int port = item->data(Qt::UserRole + 2).toInt();
    const bool isPrivateKey = item->data(Qt::UserRole + 3).toBool();
    const QString verefy = item->data(Qt::UserRole + 4).toString();

    QStringList lines;
    lines << QString("Пользователь: %1").arg(name);
    lines << QString("Хост: %1").arg(host);
    lines << QString("Порт: %1").arg(port);
    lines << QString("Аутентификация: %1")
                 .arg(isPrivateKey ? "приватный ключ" : "пароль");
    if (isPrivateKey && !verefy.isEmpty())
        lines << QString("Приватный ключ: %1").arg(verefy);

    QMessageBox::information(this, "Информация о сессии", lines.join('\n'));
}

void ListSshSession::onHistoryContextMenu(const QPoint &pos)
{
    QListWidgetItem *item = ui->listhystory->itemAt(pos);
    if (!item)
        return;

    ui->listhystory->setCurrentItem(item);

    QMenu menu(this);
    QAction *openAction = menu.addAction(QIcon(":/source/img/connect.png"), "Подключиться");
    QAction *editAction = menu.addAction(QIcon(":/source/img/brick_edit.png"), "Изменить");
    QAction *infoAction = menu.addAction(QIcon(":/source/img/information.png"), "Информация");
    menu.addSeparator();
    QAction *deleteAction = menu.addAction(QIcon(":/source/img/delete.png"), "Удалить");

    QAction *selected = menu.exec(ui->listhystory->viewport()->mapToGlobal(pos));
    if (selected == openAction)
        on_listhystory_itemDoubleClicked(item);
    else if (selected == editAction)
        on_edit_button_clicked();
    else if (selected == infoAction)
        on_info_button_clicked();
    else if (selected == deleteAction)
        on_del_button_clicked();
}