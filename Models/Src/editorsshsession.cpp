#include "Models/Head/editorsshsession.h"
#include "Models/Ui/ui_editorsshsession.h"
#include "Models/Head/mainwindow.h"
#include "Models/Head/workingarea.h"

#include <QApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QFileDialog>
#include <QFileInfo>
#include <QIntValidator>
#include <QTimer>
#include <QThread>
EditorSshSession::EditorSshSession(QWidget *parent, ListSshSession* list, bool isnewsession)
    : QWidget(parent)
    , ui(new Ui::EditorSshSession)
    , listsession(list)
    , isNewSession(isnewsession)
{
    ui->setupUi(this);

    ui->lineEdit_name->setPlaceholderText("Имя пользователя");
    ui->lineEdit_host->setPlaceholderText("Хост или IP-адрес");
    ui->lineEdit_port->setPlaceholderText("22");
    ui->lineEdit_port->setValidator(new QIntValidator(1, 65535, this));
    ui->lineEdit_port->setText("22");

    ui->tabWidget->setCurrentIndex(0);
    updateAuthFields();

    ui->checkBox->setChecked(isNewSession);
    updateSaveButtonState();

    connect(ui->connect_button, &QPushButton::clicked,
            this, &EditorSshSession::handleConnect);
    connect(ui->check_connection_button, &QPushButton::clicked,
            this, &EditorSshSession::handleCheckConnection);
    connect(ui->save_button, &QPushButton::clicked,
            this, &EditorSshSession::handleSave);
    connect(ui->cancel_buttion, &QPushButton::clicked,
            this, &EditorSshSession::handleCancel);
    connect(ui->browse_key_button, &QPushButton::clicked,
            this, &EditorSshSession::handleBrowseKey);
    connect(ui->tabWidget, &QTabWidget::currentChanged,
            this, &EditorSshSession::handleTabChanged);
    connect(ui->checkBox, &QCheckBox::toggled,
            this, &EditorSshSession::handleRememberToggled);

    showStatus(isNewSession ? "Новая SSH-сессия" : "Изменение сохранённой сессии");
}

EditorSshSession::~EditorSshSession()
{
    delete ui;
}

void EditorSshSession::setPageName(const QString &pageName)
{
    m_pageName = pageName;
}

void EditorSshSession::setSession(const QString &uid, const SshController::User &user)
{
    isNewSession = false;
    m_uid = uid;

    ui->lineEdit_name->setText(user.name);
    ui->lineEdit_host->setText(user.host);
    ui->lineEdit_port->setText(QString::number(user.port > 0 ? user.port : 22));

    if (user.isUseSshKey) {
        ui->tabWidget->setCurrentIndex(1);
        ui->lineEdit_privatekey->setText(user.privatekey);
        ui->lineEdit_password->clear();
    } else {
        ui->tabWidget->setCurrentIndex(0);
        ui->lineEdit_password->setText(user.password);
        ui->lineEdit_privatekey->clear();
    }

    ui->checkBox->setChecked(true);
    ui->checkBox->setEnabled(false);

    updateAuthFields();
    updateSaveButtonState();
    showStatus("Изменение сохранённой сессии");
}

bool EditorSshSession::readUser(SshController::User &user, QString &error) const
{
    const QString name = ui->lineEdit_name->text().trimmed();
    const QString host = ui->lineEdit_host->text().trimmed();

    bool portOk = false;
    const int port = ui->lineEdit_port->text().trimmed().toInt(&portOk);

    if (name.isEmpty()) {
        error = "Укажите имя пользователя.";
        return false;
    }

    if (host.isEmpty()) {
        error = "Укажите хост или IP-адрес.";
        return false;
    }

    for (const QChar &ch : host) {
        if (ch.isSpace()) {
            error = "Хост не должен содержать пробелов.";
            return false;
        }
    }

    if (!portOk || port < 1 || port > 65535) {
        error = "Порт должен быть числом от 1 до 65535.";
        return false;
    }

    user = SshController::User();
    user.name = name;
    user.host = host;
    user.port = port;

    if (ui->tabWidget->currentIndex() == 1) {
        const QString privateKey = ui->lineEdit_privatekey->text().trimmed();
        if (privateKey.isEmpty()) {
            error = "Укажите путь к приватному ключу.";
            return false;
        }
        if (!QFileInfo::exists(privateKey)) {
            error = "Файл приватного ключа не найден:\n" + privateKey;
            return false;
        }
        user.privatekey = privateKey;
        user.isUseSshKey = true;
    } else {
        user.password = ui->lineEdit_password->text();
        if (user.password.isEmpty()) {
            error = "Введите пароль.";
            return false;
        }
        user.isUseSshKey = false;
    }

    return true;
}

void EditorSshSession::updateAuthFields()
{
    const bool byKey = (ui->tabWidget->currentIndex() == 1);
    ui->lineEdit_password->setEnabled(!byKey);
    ui->lineEdit_privatekey->setEnabled(byKey);
    ui->browse_key_button->setEnabled(byKey);
}

void EditorSshSession::updateSaveButtonState()
{
    // Для новой сессии сохранение имеет смысл только при включённом флажке.
    // У редактируемой сессии флажок всегда включён.
    const bool canSave = !isNewSession || ui->checkBox->isChecked();
    ui->save_button->setEnabled(canSave);
    ui->save_button->setToolTip(
        canSave ? "Сохранить сессию в список"
                : "Отметьте «Сохранить сессию», чтобы добавить её в список");
}

void EditorSshSession::showStatus(const QString &text, bool isError)
{
    ui->status_label->setText(text);
    if (isError) {
        ui->status_label->setStyleSheet("background: transparent; font-size: 13px; color: #B00020;");
    } else {
        ui->status_label->setStyleSheet("background: transparent; font-size: 13px; color: #1D6F42;");
    }
}

void EditorSshSession::closeEditor()
{
    MainWindow *mw = MainWindow::core();
    if (mw && mw->m_workingArea && !m_pageName.isEmpty()) {
        mw->m_workingArea->ClosePage(m_pageName);
    } else {
        close();
    }
}

void EditorSshSession::handleCheckConnection()
{
    SshController::User user;
    QString error;
    if (!readUser(user, error)) {
        showStatus(error, true);
        return;
    }

    showStatus("Проверка соединения...");
    ui->status_label->repaint();
    ui->check_connection_button->setEnabled(false);
    QApplication::setOverrideCursor(Qt::WaitCursor);

    QThread* thread = QThread::create([this, user]() {
        QElapsedTimer timer;
        timer.start();

        SshController probe;
        QString probeError;

        connect(&probe, &SshController::connectionError, &probe,
                [&probeError](const QString &message) { probeError = message; },
                Qt::DirectConnection);

        const bool connected = probe.connectToHost(user);
        const qint64 elapsedMs = timer.elapsed();
        probe.disconnect();

        QMetaObject::invokeMethod(qApp, [this, connected, elapsedMs, probeError, user]() {
            QApplication::restoreOverrideCursor();
            ui->check_connection_button->setEnabled(true);

            if (connected) {
                const QString message = QString("Соединение установлено за %1 мс.").arg(elapsedMs);
                showStatus(message);
            } else {
                const QString message = probeError.isEmpty()
                ? QString("Не удалось подключиться к %1:%2.").arg(user.host).arg(user.port)
                : probeError;
                showStatus(message, true);
            }
        });
    });

    thread->start();

}

void EditorSshSession::handleSave()
{
    if (!listsession) {
        showStatus("Список сессий недоступен.", true);
        return;
    }

    SshController::User user;
    QString error;
    if (!readUser(user, error)) {
        showStatus(error, true);
        return;
    }

    if (isNewSession && !ui->checkBox->isChecked()) {
        showStatus("Отметьте «Сохранить сессию», чтобы добавить её в список.", true);
        return;
    }

    const QString uid = listsession->SaveHistorySession(
        user, isNewSession ? QString() : m_uid);

    if (uid.isEmpty()) {
        showStatus("Не удалось сохранить сессию.", true);
        return;
    }

    m_uid = uid;
    isNewSession = false;
    listsession->RefreshHistorySession();
    emit sessionSaved(uid);

    showStatus("Сессия сохранена.");
    closeEditor();
}

void EditorSshSession::handleConnect()
{
    if (!listsession) {
        showStatus("Список сессий недоступен.", true);
        return;
    }

    SshController::User user;
    QString error;
    if (!readUser(user, error)) {
        showStatus(error, true);
        return;
    }

    const bool remember = !isNewSession || ui->checkBox->isChecked();
    if (remember) {
        const QString uid = listsession->SaveHistorySession(
            user, isNewSession ? QString() : m_uid);
        if (uid.isEmpty()) {
            showStatus("Не удалось сохранить сессию.", true);
            return;
        }
        m_uid = uid;
        isNewSession = false;
        listsession->RefreshHistorySession();
        emit sessionSaved(uid);
    }

    showStatus(QString("Подключение к %1:%2...").arg(user.host).arg(user.port));
    ui->status_label->repaint();
    QApplication::setOverrideCursor(Qt::WaitCursor);

    const int id = listsession->OpenActiveSession(user);

    QApplication::restoreOverrideCursor();

    if (id < 0) {
        showStatus("Не удалось подключиться. Проверьте хост, порт и данные аутентификации.", true);
        return;
    }

    closeEditor();
}

void EditorSshSession::handleCancel()
{
    closeEditor();
}

void EditorSshSession::handleBrowseKey()
{
    const QString startDir = QDir::homePath() + "/.ssh";
    const QString fileName = QFileDialog::getOpenFileName(
        this, "Выберите приватный ключ", startDir, "Все файлы (*)");

    if (!fileName.isEmpty()) {
        ui->lineEdit_privatekey->setText(QDir::toNativeSeparators(fileName));
    }
}

void EditorSshSession::handleTabChanged(int)
{
    updateAuthFields();
}

void EditorSshSession::handleRememberToggled(bool)
{
    updateSaveButtonState();
}

