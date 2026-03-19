#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>

// 前向声明，防止循环包含
class QStackedWidget;
class QLabel;
class LoginWidget;
class SeatWidget;
class ExamWidget;
class AdminWidget;
class MonitorWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onLoginSuccess(int userType, const QString &username);
    void onLogout();
    void onSeatSelected(int seatId, const QString &studentId);
    void onExamStarted();
    void onExamFinished();
    void showAbout();

private:
    void setupUI();
    void setupMenuBar();
    void setupStatusBar();
    void switchToPage(int index);

    QStackedWidget *m_stackedWidget;
    LoginWidget *m_loginWidget;
    SeatWidget *m_seatWidget;
    ExamWidget *m_examWidget;
    AdminWidget *m_adminWidget;
    MonitorWidget *m_monitorWidget;

    QLabel *m_statusLabel;
    QLabel *m_userLabel;

    QString m_currentUser;
    int m_userType;
};

#endif
