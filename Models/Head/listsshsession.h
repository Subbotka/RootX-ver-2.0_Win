#ifndef LISTSSHSESSION_H
#define LISTSSHSESSION_H

#include <QWidget>
#include <QVector>
#include <QHash>
#include <QPoint>
#include <QTimer>
#include "Models/Lib/sshcontroller.h"
#include <QListWidgetItem>
namespace Ui {
class ListSshSession;
}

class ListSshSession : public QWidget
{
    Q_OBJECT

public:
    explicit ListSshSession(QWidget *parent = nullptr);
    ~ListSshSession();
    void OpenPageSessionFolder(SshController *ssh);
    int AddActiveSessionList(SshController::User user);
    void RemActiveSessionList(int id);

    /// Открывает (при необходимости — создаёт) активную сессию и вкладку с файловым менеджером.
    int OpenActiveSession(const SshController::User &user);

    void SetupSaveHistorySession();
    void RefreshHistorySession();
    void AddHistorySession(SshController::User user);

    /// Сохраняет сессию в историю. Если uid пустой — создаёт новую запись.
    /// Возвращает идентификатор сохранённой сессии.
    QString SaveHistorySession(const SshController::User &user, const QString &uid = QString());
    bool LoadHistorySession(const QString &uid, SshController::User &user) const;
    bool RemoveHistorySession(const QString &uid);
    void Updatelistsession(bool isRef);

    static QString SessionStorePath();

private slots:
    void on_listhystory_itemDoubleClicked(QListWidgetItem *item);
    void on_add_button_clicked();
    void on_edit_button_clicked();
    void on_del_button_clicked();
    void on_info_button_clicked();
    void onHistoryContextMenu(const QPoint &pos);

private:
    Ui::ListSshSession *ui;
    QTimer* updateTimer;
    int lastsshsession;
    int getUserId(SshController::User user) const;
    QWidget* createContent(const QString& name, const QString& host);
    void getPing(const QString &host, int port, int sessionIndex);
    void OpenEditor(const QString &uid, const SshController::User &user, bool isNew);
    QVector<SshController*> ActiveSessionlist;
    QHash<int, qint64> m_latency;

};

#endif // LISTSSHSESSION_H
