#ifndef SHHCONTROLLER_H
#define SHHCONTROLLER_H
#pragma once

#include <Models/Lib/NetManager/include/libssh/libsshpp.hpp>
#include <Models/Lib/NetManager/include/libssh/sftp.h>
#include <Models/Lib/NetManager/include/libssh/libssh.h>
#include <cstdlib>
#include <QObject>
#include <QList>
#include <QString>

class SshController : public QObject
{
    Q_OBJECT
public:
    struct RemoteFile {
        QString name;
        bool isDir;
        qint64 size;
    };
    struct User {
        QString host;
        QString name;
        int port = 22;

        QString password;

        QString privatekey;
        bool isUseSshKey = false;
        User(QString n, QString h, int p, QString pas = "", QString prk = "") :
            host(h),
            name(n),
            port(p),
            password(pas),
            privatekey(prk),
            isUseSshKey(!prk.isEmpty())
        {
        }
        User() = default;
    };


    explicit SshController(QObject *parent = nullptr);
    ~SshController();

    bool connectToHost(const SshController::User &user);
    void disconnect();

    bool isConnected() const;
    bool downloadFile(const QString &remotePath, const QString &localPath);
    QList<RemoteFile> getFileList(const QString &path);

    QString getUserNameSession() {return m_userName;}
    QString getHostNameSession() {return m_userHost;}
    int getHostPortSession() {return m_userPort;}
signals:
    void connectionSuccess();
    void connectionError(QString errorText);

private:
    ssh::Session   *m_session = nullptr;
    sftp_session   m_sftp    = nullptr;
    bool           m_connected = false;
    QString        m_userName;
    QString        m_userHost;
    int            m_userPort;
};

#endif // SHHCONTROLLER_H
