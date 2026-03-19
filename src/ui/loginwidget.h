#ifndef LOGINWIDGET_H
#define LOGINWIDGET_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QComboBox>
#include <QStackedWidget>

class LoginWidget : public QWidget
{
    Q_OBJECT

public:
    explicit LoginWidget(QWidget *parent = nullptr);
    ~LoginWidget();

signals:
    void loginSuccess(int userType, const QString &username);

private slots:
    void onLoginClicked();
    void onStudentLoginClicked();
    void switchToStudentLogin();
    void switchToStaffLogin();

private:
    void setupUI();
    void setupStudentLoginPage();
    void setupStaffLoginPage();
    
    QStackedWidget *m_stackedWidget;
    
    QLineEdit *m_studentIdEdit;
    QPushButton *m_studentLoginBtn;
    
    QLineEdit *m_usernameEdit;
    QLineEdit *m_passwordEdit;
    QPushButton *m_staffLoginBtn;
    
    QPushButton *m_switchToStudentBtn;
    QPushButton *m_switchToStaffBtn;
};

#endif
