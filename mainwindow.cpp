#include "mainwindow.h"

#include "patientpage.h"

#include <QAction>
#include <QFont>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QStackedWidget>
#include <QStatusBar>
#include <QToolBar>
#include <QVBoxLayout>

MainWindow::MainWindow(const QString &fullName, QWidget *parent)
    : QMainWindow(parent),
      m_fullName(fullName)
{
    setWindowTitle(QStringLiteral("医院诊疗系统 - 用户信息管理"));
    resize(900, 600);

    m_stack = new QStackedWidget(this);
    m_stack->addWidget(createWelcomePage());
    m_patientPage = new PatientPage(this);
    m_stack->addWidget(m_patientPage);
    setCentralWidget(m_stack);

    m_toolBar = new QToolBar(QStringLiteral("导航"), this);
    m_toolBar->setMovable(false);
    m_backAction = m_toolBar->addAction(QStringLiteral("返回"));
    m_toolBar->addSeparator();
    m_patientAction = m_toolBar->addAction(QStringLiteral("患者管理"));
    addToolBar(Qt::TopToolBarArea, m_toolBar);

    auto *developerLabel = new QLabel(QStringLiteral("开发者：林秀堂    学号：2024414300216"), this);
    developerLabel->setContentsMargins(8, 0, 8, 0);
    statusBar()->addPermanentWidget(developerLabel);
    statusBar()->showMessage(QStringLiteral("当前用户：%1").arg(m_fullName));

    connect(m_backAction, &QAction::triggered, this, &MainWindow::showWelcomePage);
    connect(m_patientAction, &QAction::triggered, this, &MainWindow::showPatientPage);

    showWelcomePage();
}

QWidget *MainWindow::createWelcomePage()
{
    auto *page = new QWidget(this);

    auto *titleLabel = new QLabel(QStringLiteral("欢迎使用诊疗测试系统"), page);
    titleLabel->setAlignment(Qt::AlignCenter);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(20);
    titleLabel->setFont(titleFont);

    auto *patientButton = new QPushButton(QStringLiteral("患者管理"), page);
    patientButton->setMinimumSize(220, 120);

    auto *buttonLayout = new QHBoxLayout;
    buttonLayout->addStretch();
    buttonLayout->addWidget(patientButton);
    buttonLayout->addStretch();

    auto *mainLayout = new QVBoxLayout(page);
    mainLayout->setContentsMargins(40, 40, 40, 40);
    mainLayout->addWidget(titleLabel);
    mainLayout->addStretch(1);
    mainLayout->addLayout(buttonLayout);
    mainLayout->addStretch(2);

    connect(patientButton, &QPushButton::clicked, this, &MainWindow::showPatientPage);
    return page;
}

void MainWindow::showWelcomePage()
{
    m_stack->setCurrentIndex(0);
    m_backAction->setEnabled(false);
    statusBar()->showMessage(QStringLiteral("当前用户：%1").arg(m_fullName));
}

void MainWindow::showPatientPage()
{
    m_stack->setCurrentIndex(1);
    m_backAction->setEnabled(true);
    m_patientPage->refresh();
    statusBar()->showMessage(QStringLiteral("患者信息管理"));
}

