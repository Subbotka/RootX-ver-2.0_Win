#ifndef EDITORSSHSESSION_H
#define EDITORSSHSESSION_H

#include <QWidget>
#include "Models/Head/listsshsession.h"
namespace Ui {
class EditorSshSession;
}

class EditorSshSession : public QWidget
{
    Q_OBJECT

public:
    explicit EditorSshSession(QWidget *parent = nullptr, ListSshSession* list = nullptr, bool isnewsession = true);
    ~EditorSshSession();

    /// Имя страницы в WorkingArea. Нужно, чтобы редактор мог закрыть свою вкладку.
    void setPageName(const QString &pageName);

    /// Переключает редактор в режим изменения уже сохранённой сессии.
    void setSession(const QString &uid, const SshController::User &user);

    QString sessionUid() const { return m_uid; }

signals:
    void sessionSaved(const QString &uid);

private slots:
    void handleCheckConnection();
    void handleSave();
    void handleConnect();
    void handleCancel();
    void handleBrowseKey();
    void handleTabChanged(int index);
    void handleRememberToggled(bool checked);

private:
    bool readUser(SshController::User &user, QString &error) const;
    void updateAuthFields();
    void updateSaveButtonState();
    void closeEditor();
    void showStatus(const QString &text, bool isError = false);

    Ui::EditorSshSession *ui;
    ListSshSession *listsession;
    bool isNewSession;
    QString m_uid;
    QString m_pageName;
};

#endif // EDITORSSHSESSION_H
