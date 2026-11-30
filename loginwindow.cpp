#include "loginwindow.h"

#include "dbmanager.h"

#include <QDateTime>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFont>
#include <QFormLayout>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSqlError>
#include <QSqlQuery>
#include <QVBoxLayout>
#include <QVariant>

LoginWindow::LoginWindow(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle(QStringLiteral("登录"));
    setFixedSize(660, 400);

    auto *titleLabel = new QLabel(QStringLiteral("欢迎使用诊疗测试系统"), this);
    titleLabel->setAlignment(Qt::AlignCenter);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(18);
    titleLabel->setFont(titleFont);

    m_userEdit = new QLineEdit(QStringLiteral("admin"), this);
    m_userEdit->setObjectName(QStringLiteral("userEdit"));
    m_userEdit->setMinimumWidth(220);
    m_userEdit->setMinimumHeight(28);
    m_passwordEdit = new QLineEdit(QStringLiteral("123456"), this);
    m_passwordEdit->setObjectName(QStringLiteral("passwordEdit"));
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    m_passwordEdit->setMinimumHeight(28);

    auto *formLayout = new QGridLayout;
    formLayout->setHorizontalSpacing(12);
    formLayout->setVerticalSpacing(10);
    formLayout->addWidget(new QLabel(QStringLiteral("用户名："), this), 0, 0, Qt::AlignRight);
    formLayout->addWidget(m_userEdit, 0, 1);
    formLayout->addWidget(new QLabel(QStringLiteral("密码："), this), 1, 0, Qt::AlignRight);
    formLayout->addWidget(m_passwordEdit, 1, 1);
    formLayout->setColumnStretch(0, 1);
    formLayout->setColumnStretch(1, 2);

    auto *registerButton = new QPushButton(QStringLiteral("注册"), this);
    auto *loginButton = new QPushButton(QStringLiteral("登录"), this);
    registerButton->setMinimumSize(90, 30);
    loginButton->setMinimumSize(90, 30);

    auto *buttonLayout = new QHBoxLayout;
    buttonLayout->addStretch();
    buttonLayout->addWidget(registerButton);
    buttonLayout->addSpacing(20);
    buttonLayout->addWidget(loginButton);

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(60, 50, 60, 40);
    mainLayout->addWidget(titleLabel);
    mainLayout->addStretch(2);
    mainLayout->addLayout(formLayout);
    mainLayout->addSpacing(20);
    mainLayout->addLayout(buttonLayout);
    mainLayout->addStretch(1);

    connect(loginButton, &QPushButton::clicked, this, &LoginWindow::doLogin);
    connect(m_passwordEdit, &QLineEdit::returnPressed, this, &LoginWindow::doLogin);
    connect(registerButton, &QPushButton::clicked, this, &LoginWindow::doRegister);
}

void LoginWindow::doLogin()
{
    const QString username = m_userEdit->text().trimmed();
    const QString password = m_passwordEdit->text();

    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("登录失败"), QStringLiteral("用户名和密码不能为空！"));
        return;
    }

    QSqlQuery query(DbManager::instance().database());
    query.prepare(QStringLiteral("SELECT FULLNAME FROM User WHERE USERNAME = ? AND PASSWORD = ?"));
    query.addBindValue(username);
    query.addBindValue(password);

    if (!query.exec()) {
        QMessageBox::critical(this, QStringLiteral("数据库错误"), query.lastError().text());
        return;
    }

    if (!query.next()) {
        QMessageBox::warning(this, QStringLiteral("登录失败"),
                             QStringLiteral("用户名或密码错误，请重新输入。"));
        m_passwordEdit->clear();
        m_passwordEdit->setFocus();
        return;
    }

    emit loginSucceeded(query.value(0).toString());
}

void LoginWindow::doRegister()
{
    QDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("注册新用户"));

    auto *fullNameEdit = new QLineEdit(&dialog);
    auto *userNameEdit = new QLineEdit(&dialog);
    auto *passwordEdit = new QLineEdit(&dialog);
    passwordEdit->setEchoMode(QLineEdit::Password);

    auto *formLayout = new QFormLayout;
    formLayout->addRow(QStringLiteral("姓名："), fullNameEdit);
    formLayout->addRow(QStringLiteral("用户名："), userNameEdit);
    formLayout->addRow(QStringLiteral("密码："), passwordEdit);

    auto *buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    buttonBox->button(QDialogButtonBox::Ok)->setText(QStringLiteral("注册"));
    buttonBox->button(QDialogButtonBox::Cancel)->setText(QStringLiteral("取消"));

    auto *layout = new QVBoxLayout(&dialog);
    layout->addLayout(formLayout);
    layout->addWidget(buttonBox);

    connect(buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    connect(buttonBox, &QDialogButtonBox::accepted, [&]() {
        if (fullNameEdit->text().trimmed().isEmpty() || userNameEdit->text().trimmed().isEmpty()
            || passwordEdit->text().isEmpty()) {
            QMessageBox::warning(&dialog, QStringLiteral("注册失败"), QStringLiteral("姓名、用户名和密码不能为空！"));
            return;
        }

        QSqlQuery query(DbManager::instance().database());
        query.prepare(QStringLiteral("INSERT INTO User (ID, FULLNAME, USERNAME, PASSWORD) VALUES (?, ?, ?, ?)"));
        query.addBindValue(QStringLiteral("U%1").arg(QDateTime::currentMSecsSinceEpoch()));
        query.addBindValue(fullNameEdit->text().trimmed());
        query.addBindValue(userNameEdit->text().trimmed());
        query.addBindValue(passwordEdit->text());

        if (!query.exec()) {
            QMessageBox::critical(&dialog, QStringLiteral("注册失败"), query.lastError().text());
            return;
        }
        QMessageBox::information(&dialog, QStringLiteral("注册成功"), QStringLiteral("新用户已创建，请使用新账号登录。"));
        dialog.accept();
    });

    dialog.exec();
}

