#ifndef MONITORWIDGET_H
#define MONITORWIDGET_H

#include <QWidget>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QTimer>
#include <QMap>
#include "face/facecapturethread.h"

class StudentMonitorView : public QWidget
{
    Q_OBJECT

public:
    explicit StudentMonitorView(const QString &studentId, int seatId, QWidget *parent = nullptr);
    ~StudentMonitorView();

    void setFrame(const QImage &frame);
    void setStatus(int status);
    void addWarning();

    QString studentId() const { return m_studentId; }
    int seatId() const { return m_seatId; }
    int warningCount() const { return m_warningCount; }
    void setWarningCount(int count);

signals:
    void warningTriggered(const QString &studentId);
    void kickRequested(const QString &studentId);

private:
    QLabel *m_videoLabel;
    QLabel *m_infoLabel;
    QLabel *m_statusLabel;
    QPushButton *m_kickBtn;

    QString m_studentId;
    int m_seatId;
    int m_warningCount;
    int m_status;
};

class MonitorWidget : public QWidget
{
    Q_OBJECT

public:
    explicit MonitorWidget(QWidget *parent = nullptr);
    ~MonitorWidget();

    void startMonitoring();
    void stopMonitoring();

signals:
    void logoutRequested();

private slots:
    void onRefreshClicked();
    void onExportClicked();
    void onLogoutClicked();
    void onWarningTriggered(const QString &studentId);
    void onKickStudent(const QString &studentId);
    void onTimerTick();

private:
    void setupUI();
    void createMonitorGrid();
    void updateStatistics();
    void pollWarnings();

    QGridLayout *m_monitorGrid;
    QMap<QString, StudentMonitorView*> m_monitorViews;

    QTableWidget *m_warningTable;
    QLabel *m_statsLabel;
    QLabel *m_timeLabel;

    QPushButton *m_refreshBtn;
    QPushButton *m_exportBtn;
    QPushButton *m_logoutBtn;

    QTimer *m_updateTimer;

    int m_totalStudents;
    int m_onlineStudents;
    int m_warningStudents;
    int m_lastWarningCount;
};

#endif
