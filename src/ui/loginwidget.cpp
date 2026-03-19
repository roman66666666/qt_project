#include "loginwidget.h"
#include "database/databasemanager.h"
#include "models/exam.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QMessageBox>

LoginWidget::LoginWidget(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
}

LoginWidget::~LoginWidget()
{
}

void LoginWidget::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setAlignment(Qt::AlignCenter);
    
    QLabel *titleLabel = new QLabel(QString::fromUtf8("智能考场人脸识别系统"));
    titleLabel->setObjectName("titleLabel");
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titleLabel);
    
    mainLayout->addSpacing(30);
    
    m_stackedWidget = new QStackedWidget(this);
    m_stackedWidget->setFixedSize(400, 300);
    
    QWidget *studentPage = new QWidget();
    setupStudentLoginPage();
    studentPage->setLayout(new QVBoxLayout());
    
    QWidget *staffPage = new QWidget();
    setupStaffLoginPage();
    staffPage->setLayout(new QVBoxLayout());
    
    QVBoxLayout *studentLayout = qobject_cast<QVBoxLayout*>(studentPage->layout());
    QVBoxLayout *staffLayout = qobject_cast<QVBoxLayout*>(staffPage->layout());
    
    QGroupBox *studentGroup = new QGroupBox(QString::fromUtf8("考生登录"));
    QVBoxLayout *sgLayout = new QVBoxLayout(studentGroup);
    
    QLabel *sidLabel = new QLabel(QString::fromUtf8("学号:"));
    m_studentIdEdit = new QLineEdit();
    m_studentIdEdit->setPlaceholderText(QString::fromUtf8("请输入学号"));
    m_studentLoginBtn = new QPushButton(QString::fromUtf8("登录"));
    m_switchToStaffBtn = new QPushButton(QString::fromUtf8("监考/管理员登录"));
    m_switchToStaffBtn->setStyleSheet("background-color: #2196F3;");
    
    sgLayout->addWidget(sidLabel);
    sgLayout->addWidget(m_studentIdEdit);
    sgLayout->addSpacing(20);
    sgLayout->addWidget(m_studentLoginBtn);
    sgLayout->addWidget(m_switchToStaffBtn);
    
    studentLayout->addWidget(studentGroup);
    
    QGroupBox *staffGroup = new QGroupBox(QString::fromUtf8("监考/管理员登录"));
    QVBoxLayout *stfLayout = new QVBoxLayout(staffGroup);
    
    QLabel *userLabel = new QLabel(QString::fromUtf8("用户名:"));
    m_usernameEdit = new QLineEdit();
    m_usernameEdit->setPlaceholderText(QString::fromUtf8("请输入用户名"));
    
    QLabel *pwdLabel = new QLabel(QString::fromUtf8("密码:"));
    m_passwordEdit = new QLineEdit();
    m_passwordEdit->setPlaceholderText(QString::fromUtf8("请输入密码"));
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    
    m_staffLoginBtn = new QPushButton(QString::fromUtf8("登录"));
    m_switchToStudentBtn = new QPushButton(QString::fromUtf8("考生登录"));
    m_switchToStudentBtn->setStyleSheet("background-color: #2196F3;");
    
    stfLayout->addWidget(userLabel);
    stfLayout->addWidget(m_usernameEdit);
    stfLayout->addWidget(pwdLabel);
    stfLayout->addWidget(m_passwordEdit);
    stfLayout->addSpacing(10);
    stfLayout->addWidget(m_staffLoginBtn);
    stfLayout->addWidget(m_switchToStudentBtn);
    
    staffLayout->addWidget(staffGroup);
    
    m_stackedWidget->addWidget(studentPage);
    m_stackedWidget->addWidget(staffPage);
    
    mainLayout->addWidget(m_stackedWidget, 0, Qt::AlignCenter);
    
    connect(m_studentLoginBtn, &QPushButton::clicked, this, &LoginWidget::onStudentLoginClicked);
    connect(m_staffLoginBtn, &QPushButton::clicked, this, &LoginWidget::onLoginClicked);
    connect(m_switchToStaffBtn, &QPushButton::clicked, this, &LoginWidget::switchToStaffLogin);
    connect(m_switchToStudentBtn, &QPushButton::clicked, this, &LoginWidget::switchToStudentLogin);
    
    connect(m_studentIdEdit, &QLineEdit::returnPressed, this, &LoginWidget::onStudentLoginClicked);
    connect(m_passwordEdit, &QLineEdit::returnPressed, this, &LoginWidget::onLoginClicked);
}

void LoginWidget::setupStudentLoginPage()
{
}

void LoginWidget::setupStaffLoginPage()
{
}

void LoginWidget::onStudentLoginClicked()
{
    QString studentId = m_studentIdEdit->text().trimmed();
    
    if (studentId.isEmpty()) {
        QMessageBox::warning(this, QString::fromUtf8("提示"), QString::fromUtf8("请输入学号"));
        return;
    }
    
    Student student = DatabaseManager::instance().getStudent(studentId);
    
    if (!student.isValid()) {
        QMessageBox::warning(this, QString::fromUtf8("错误"),
            QString::fromUtf8("学号 %1 不存在，请联系管理员添加考生信息").arg(studentId));
        return;
    }
    
    Exam exam = DatabaseManager::instance().getCurrentExam();
    if (!exam.isValid()) {
        QMessageBox::warning(this, QString::fromUtf8("提示"),
            QString::fromUtf8("当前没有进行中的考试，请等待管理员开启考试"));
        return;
    }
    
    m_studentIdEdit->clear();
    emit loginSuccess(0, studentId);
}

void LoginWidget::onLoginClicked()
{
    QString username = m_usernameEdit->text().trimmed();
    QString password = m_passwordEdit->text();
    
    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, QString::fromUtf8("提示"), QString::fromUtf8("请输入用户名和密码"));
        return;
    }
    
    int userType = 0;
    if (DatabaseManager::instance().validateUser(username, password, userType)) {
        m_usernameEdit->clear();
        m_passwordEdit->clear();
        emit loginSuccess(userType, username);
    } else {
        QMessageBox::warning(this, QString::fromUtf8("错误"), QString::fromUtf8("用户名或密码错误"));
    }
}

void LoginWidget::switchToStudentLogin()
{
    m_stackedWidget->setCurrentIndex(0);
}

void LoginWidget::switchToStaffLogin()
{
    m_stackedWidget->setCurrentIndex(1);
}
