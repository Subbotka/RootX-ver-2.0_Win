#include "Models/Lib/sshcontroller.h"
#include <qdebug.h>
#include <algorithm>
#include <QFile>

namespace {
int g_sshControllerCount = 0;
}

SshController::SshController(QObject *parent) : QObject(parent)
{
    if (g_sshControllerCount++ == 0)
        ssh_init();
}

SshController::~SshController()
{
    disconnect();

    if (--g_sshControllerCount <= 0) {
        g_sshControllerCount = 0;
        ssh_finalize();
    }
}

bool SshController::connectToHost(const SshController::User &user)
{
    if (m_connected)
        disconnect();

    m_session = new ssh::Session();

    try {
        m_session->setOption(SSH_OPTIONS_HOST, user.host.toUtf8().constData());
        m_session->setOption(SSH_OPTIONS_PORT, user.port);
        m_session->setOption(SSH_OPTIONS_USER, user.name.toUtf8().constData());
        m_session->setOption(SSH_OPTIONS_TIMEOUT, 10L);

        const char *kex = "curve25519-sha256,curve25519-sha256@libssh.org,ecdh-sha2-nistp256,ecdh-sha2-nistp384,ecdh-sha2-nistp521,diffie-hellman-group16-sha512,diffie-hellman-group18-sha512,diffie-hellman-group14-sha256";
        const char *hostkeys = "ssh-ed25519,ecdsa-sha2-nistp256,ecdsa-sha2-nistp384,rsa-sha2-256,rsa-sha2-512,ssh-rsa";
        m_session->setOption(SSH_OPTIONS_KEY_EXCHANGE, kex);
        m_session->setOption(SSH_OPTIONS_HOSTKEYS, hostkeys);

        m_session->connect();

        int authResult = SSH_AUTH_DENIED;

        if (user.isUseSshKey && !user.privatekey.isEmpty()) {
            ssh_key privKey = nullptr;
            const char *passphrase = user.password.isEmpty() ? nullptr : user.password.toUtf8().constData();

            int rc = ssh_pki_import_privkey_file(
                user.privatekey.toUtf8().constData(),
                passphrase,
                nullptr,
                nullptr,
                &privKey
                );

            if (rc == SSH_OK && privKey) {
                authResult = m_session->userauthPublickey(privKey);
                ssh_key_free(privKey);
            }

            if (authResult != SSH_AUTH_SUCCESS) {
                qDebug() << "[SSH] Ошибка аутентификации по ключу";
            }
        } else {
            authResult = m_session->userauthPassword(user.password.toUtf8().constData());

            if (authResult != SSH_AUTH_SUCCESS) {
                qDebug() << "[SSH] Ошибка аутентификации по паролю";
            }
        }

        if (authResult != SSH_AUTH_SUCCESS) {
            emit connectionError("Ошибка аутентификации");
            disconnect();
            return false;
        }

        m_sftp = sftp_new(m_session->getCSession());
        if (!m_sftp) {
            qDebug() << "[SFTP] Не удалось создать sftp_session";
            emit connectionError("Не удалось создать SFTP сессию");
            disconnect();
            return false;
        }

        if (sftp_init(m_sftp) != SSH_OK) {
            qDebug() << "[SFTP] Ошибка инициализации sftp_init";
            emit connectionError("Ошибка инициализации SFTP");
            disconnect();
            return false;
        }

        m_connected = true;
        qDebug() << "[SSH/SFTP] Подключение успешно";
        emit connectionSuccess();
        m_userName = user.name;
        m_userHost = user.host;
        m_userPort = user.port;
        return true;
    } catch (ssh::SshException &e) {
        qDebug() << "[SSH] Исключение:" << e.getError();
        emit connectionError(QString::fromUtf8(e.getError()));
        disconnect();
        return false;
    }
}

void SshController::disconnect()
{
    if (m_sftp) {
        sftp_free(m_sftp);
        m_sftp = nullptr;
    }

    if (m_session) {
        try {
            if (ssh_is_connected(m_session->getCSession()))
                m_session->disconnect();
        } catch (...) {
        }
        delete m_session;
        m_session = nullptr;
    }

    m_connected = false;
}

bool SshController::isConnected() const
{
    if (!m_connected || !m_session)
        return false;
    return ssh_is_connected(m_session->getCSession()) == 1;
}

QList<SshController::RemoteFile> SshController::getFileList(const QString &path)
{
    QList<RemoteFile> list;
    if (!isConnected() || !m_sftp)
        return list;

    QString remotePath = path.isEmpty() ? "/" : path;
    sftp_dir dir = sftp_opendir(m_sftp, remotePath.toUtf8().constData());
    if (!dir) {
        qDebug() << "[SFTP] Не удалось открыть директорию:" << remotePath;
        return list;
    }

    sftp_attributes attr;
    while ((attr = sftp_readdir(m_sftp, dir))) {
        QString name = QString::fromUtf8(attr->name);
        if (name == "." || name == "..") {
            sftp_attributes_free(attr);
            continue;
        }

        RemoteFile f;
        f.name = name;
        f.size = attr->size;
        f.isDir = (attr->type == SSH_FILEXFER_TYPE_DIRECTORY);
        list.append(f);

        sftp_attributes_free(attr);
    }

    sftp_closedir(dir);

    std::sort(list.begin(), list.end(), [](const RemoteFile &a, const RemoteFile &b) {
        if (a.isDir != b.isDir)
            return a.isDir > b.isDir;
        return a.name.toLower() < b.name.toLower();
    });

    return list;
}




bool SshController::downloadFile(const QString &remotePath, const QString &localPath)
{
    if (!isConnected() || !m_sftp)
        return false;

    QString usePath = remotePath;

    char *canon = sftp_canonicalize_path(m_sftp, remotePath.toUtf8().constData());
    if (canon) {
        usePath = QString::fromUtf8(canon);
        free(canon);
        qDebug() << "[SFTP] Канонизированный путь:" << usePath;
    } else {
        qDebug() << "[SFTP] Не удалось канонизировать путь, использую исходный:" << remotePath << "| sftp_error:" << sftp_get_error(m_sftp);
    }

    sftp_file file = sftp_open(m_sftp, usePath.toUtf8().constData(), 0, 0);
    if (!file) {
        int err = sftp_get_error(m_sftp);
        qDebug() << "[SFTP] Не удалось открыть удалённый файл:" << usePath << "| sftp_error:" << err;
        return false;
    }

    QFile localFile(localPath);
    if (!localFile.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        qDebug() << "[SFTP] Не удалось создать локальный файл:" << localPath;
        sftp_close(file);
        return false;
    }

    const size_t bufSize = 32768;
    char buffer[32768];
    ssize_t n = 0;
    bool retried = false;

retry:
    while ((n = sftp_read(file, buffer, bufSize)) > 0) {
        qint64 written = localFile.write(buffer, (qint64)n);
        if (written != n) {
            qDebug() << "[SFTP] Ошибка записи в локальный файл";
            localFile.close();
            localFile.remove();
            sftp_close(file);
            return false;
        }
    }

    if (n < 0) {
        int err = sftp_get_error(m_sftp);
        qDebug() << "[SFTP] Ошибка чтения удалённого файла | sftp_error:" << err;
        if (err == 2 && !retried) {
            qDebug() << "[SFTP] Пробую переоткрыть файл...";
            sftp_close(file);
            localFile.close();
            if (!localFile.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
                return false;
            }
            file = sftp_open(m_sftp, usePath.toUtf8().constData(), 0, 0);
            if (!file) {
                qDebug() << "[SFTP] Повторное открытие не удалось | sftp_error:" << sftp_get_error(m_sftp);
                localFile.close();
                localFile.remove();
                return false;
            }
            retried = true;
            goto retry;
        }

        localFile.close();
        localFile.remove();
        sftp_close(file);
        return false;
    }

    localFile.close();
    sftp_close(file);
    qDebug() << "[SFTP] Файл успешно скачан:" << usePath << "->" << localPath;
    return true;
}