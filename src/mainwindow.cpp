#include "mainwindow.h"
#include "ui/loginwidget.h"
#include "ui/seatwidget.h"
#include "ui/examwidget.h"
#include "ui/adminwidget.h"
#include "ui/monitorwidget.h"
#include <QStackedWidget>
#include <QLabel>
#include <QStatusBar>
#include <QMenuBar>
#include <QMessageBox>
#include <QApplication>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_userType(0)
{
    setupUI();
    setupMenuBar();
    setupStatusBar();

    setWindowTitle(QString::fromUtf8("智能考场人脸识别系统"));
    resize(1280, 800);
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    m_stackedWidget = new QStackedWidget(this);
    setCentralWidget(m_stackedWidget);

    m_loginWidget = new LoginWidget(this);
    m_seatWidget = new SeatWidget(this);
    m_examWidget = new ExamWidget(this);
    m_adminWidget = new AdminWidget(this);
    m_monitorWidget = new MonitorWidget(this);

    m_stackedWidget->addWidget(m_loginWidget);
    m_stackedWidget->addWidget(m_seatWidget);
    m_stackedWidget->addWidget(m_examWidget);
    m_stackedWidget->addWidget(m_adminWidget);
    m_stackedWidget->addWidget(m_monitorWidget);

    connect(m_loginWidget, &LoginWidget::loginSuccess, this, &MainWindow::onLoginSuccess);
    connect(m_seatWidget, &SeatWidget::seatSelected, this, &MainWindow::onSeatSelected);
    connect(m_seatWidget, &SeatWidget::backRequested, this, [this]() {
        m_seatWidget->setStudentId("");
        switchToPage(0);
    });
    connect(m_examWidget, &ExamWidget::examFinished, this, &MainWindow::onExamFinished);
    connect(m_adminWidget, &AdminWidget::logoutRequested, this, &MainWindow::onLogout);
    connect(m_monitorWidget, &MonitorWidget::logoutRequested, this, &MainWindow::onLogout);

    switchToPage(0);
}

void MainWindow::setupMenuBar()
{
    QMenu *fileMenu = menuBar()->addMenu(QString::fromUtf8("文件(&F)"));
    QAction *exitAction = fileMenu->addAction(QString::fromUtf8("退出(&X)"));
    connect(exitAction, &QAction::triggered, qApp, &QApplication::quit);

    QMenu *helpMenu = menuBar()->addMenu(QString::fromUtf8("帮助(&H)"));
    QAction *aboutAction = helpMenu->addAction(QString::fromUtf8("关于(&A)"));
    connect(aboutAction, &QAction::triggered, this, &MainWindow::showAbout);
}

void MainWindow::setupStatusBar()
{
    m_statusLabel = new QLabel(QString::fromUtf8("就绪"));
    m_userLabel = new QLabel(QString::fromUtf8("未登录"));

    statusBar()->addWidget(m_statusLabel, 1);
    statusBar()->addPermanentWidget(m_userLabel);
}

void MainWindow::switchToPage(int index)
{
    m_stackedWidget->setCurrentIndex(index);
}

void MainWindow::onLoginSuccess(int userType, const QString &username)
{
    m_userType = userType;
    m_currentUser = username;
    m_userLabel->setText(QString::fromUtf8("当前用户: ") + username);

    if (userType == 0) {
        m_seatWidget->setStudentId(username);
        m_seatWidget->loadCurrentExam();
        switchToPage(1);
        m_statusLabel->setText(QString::fromUtf8("请选择座位"));
    } else if (userType == 1) {
        switchToPage(4);
        m_monitorWidget->startMonitoring();
        m_statusLabel->setText(QString::fromUtf8("监考模式"));
    } else {
        switchToPage(3);
        m_statusLabel->setText(QString::fromUtf8("管理员模式"));
    }
}

void MainWindow::onLogout()
{
    m_currentUser.clear();
    m_userType = 0;
    m_seatWidget->setStudentId("");
    m_userLabel->setText(QString::fromUtf8("未登录"));
    m_statusLabel->setText(QString::fromUtf8("就绪"));
    switchToPage(0);
}

void MainWindow::onSeatSelected(int seatId, const QString &studentId)
{
    m_examWidget->setSeatInfo(seatId, studentId);
    switchToPage(2);
    m_statusLabel->setText(QString::fromUtf8("考试进行中 - 座位: ") + QString::number(seatId));
}

void MainWindow::onExamStarted()
{
    m_statusLabel->setText(QString::fromUtf8("考试进行中"));
}

void MainWindow::onExamFinished()
{
    m_statusLabel->setText(QString::fromUtf8("考试已结束"));
    m_seatWidget->setStudentId("");
    m_currentUser.clear();
    m_userType = 0;
    m_userLabel->setText(QString::fromUtf8("未登录"));
    QMessageBox::information(this, QString::fromUtf8("提示"), QString::fromUtf8("考试已结束，感谢您的参与！"));
    switchToPage(0);
}

void MainWindow::showAbout()
{
    QMessageBox::about(this, QString::fromUtf8("关于"),
        QString::fromUtf8("智能考场人脸识别系统\n\n版本：v1.0"));
}
