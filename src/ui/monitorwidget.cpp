#include "monitorwidget.h"
#include "database/databasemanager.h"
#include "face/facerecognizer.h"
#include "utils/excelexporter.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QScrollArea>
#include <QMessageBox>
#include <QFileDialog>
#include <QDateTime>
#include <QHeaderView>

StudentMonitorView::StudentMonitorView(const QString &studentId, int seatId, QWidget *parent)
    : QWidget(parent)
    , m_studentId(studentId)
    , m_seatId(seatId)
    , m_warningCount(0)
    , m_status(0)
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setSpacing(2);
    layout->setContentsMargins(5, 5, 5, 5);

    m_videoLabel = new QLabel();
    m_videoLabel->setFixedSize(160, 120);
    m_videoLabel->setStyleSheet("background-color: #333; border: 2px solid #4CAF50;");
    m_videoLabel->setAlignment(Qt::AlignCenter);
    m_videoLabel->setText(QString::fromUtf8("等待连接"));

    m_infoLabel = new QLabel(QString::fromUtf8("座位%1: %2").arg(seatId).arg(studentId));
    m_infoLabel->setStyleSheet("font-size: 10px;");
    m_infoLabel->setAlignment(Qt::AlignCenter);

    m_statusLabel = new QLabel(QString::fromUtf8("正常"));
    m_statusLabel->setStyleSheet("font-size: 10px; color: #4CAF50;");
    m_statusLabel->setAlignment(Qt::AlignCenter);

    m_kickBtn = new QPushButton(QString::fromUtf8("强制离场"));
    m_kickBtn->setStyleSheet("background-color: #f44336; font-size: 10px; padding: 2px;");
    m_kickBtn->setFixedHeight(20);

    layout->addWidget(m_videoLabel);
    layout->addWidget(m_infoLabel);
    layout->addWidget(m_statusLabel);
    layout->addWidget(m_kickBtn);

    setFixedSize(180, 200);
    setStyleSheet("QWidget { background-color: #f5f5f5; border: 1px solid #ddd; border-radius: 5px; }");

    connect(m_kickBtn, &QPushButton::clicked, [this]() {
        emit kickRequested(m_studentId);
    });
}

StudentMonitorView::~StudentMonitorView()
{
}

void StudentMonitorView::setFrame(const QImage &frame)
{
    if (!frame.isNull()) {
        QImage scaled = frame.scaled(m_videoLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
        m_videoLabel->setPixmap(QPixmap::fromImage(scaled));
    }
}

void StudentMonitorView::setStatus(int status)
{
    m_status = status;

    switch (status) {
    case 0:
        m_statusLabel->setText(QString::fromUtf8("正常"));
        m_statusLabel->setStyleSheet("font-size: 10px; color: #4CAF50;");
        m_videoLabel->setStyleSheet("background-color: #333; border: 2px solid #4CAF50;");
        break;
    case 1:
        m_statusLabel->setText(QString::fromUtf8("警告"));
        m_statusLabel->setStyleSheet("font-size: 10px; color: #FF9800;");
        m_videoLabel->setStyleSheet("background-color: #333; border: 2px solid #FF9800;");
        break;
    case 2:
        m_statusLabel->setText(QString::fromUtf8("异常"));
        m_statusLabel->setStyleSheet("font-size: 10px; color: #f44336;");
        m_videoLabel->setStyleSheet("background-color: #333; border: 2px solid #f44336;");
        break;
    case 3:
        m_statusLabel->setText(QString::fromUtf8("离线"));
        m_statusLabel->setStyleSheet("font-size: 10px; color: #9E9E9E;");
        m_videoLabel->setStyleSheet("background-color: #333; border: 2px solid #9E9E9E;");
        break;
    }
}

void StudentMonitorView::setWarningCount(int count)
{
    if (count > m_warningCount) {
        m_warningCount = count;
        if (m_warningCount >= 3) {
            setStatus(2);
        } else if (m_warningCount >= 1) {
            setStatus(1);
        }
    }
}

void StudentMonitorView::addWarning()
{
    m_warningCount++;

    if (m_warningCount >= 3) {
        setStatus(2);
    } else if (m_warningCount >= 1) {
        setStatus(1);
    }

    emit warningTriggered(m_studentId);
}

MonitorWidget::MonitorWidget(QWidget *parent)
    : QWidget(parent)
    , m_totalStudents(0)
    , m_onlineStudents(0)
    , m_warningStudents(0)
    , m_lastWarningCount(0)
{
    setupUI();

    m_updateTimer = new QTimer(this);
    connect(m_updateTimer, &QTimer::timeout, this, &MonitorWidget::onTimerTick);
}

MonitorWidget::~MonitorWidget()
{
    stopMonitoring();
}

void MonitorWidget::setupUI()
{
    QHBoxLayout *mainLayout = new QHBoxLayout(this);

    QVBoxLayout *leftLayout = new QVBoxLayout();

    QHBoxLayout *topLayout = new QHBoxLayout();

    QLabel *titleLabel = new QLabel(QString::fromUtf8("监考控制台"));
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold;");

    m_timeLabel = new QLabel();
    m_timeLabel->setStyleSheet("font-size: 18px;");

    m_logoutBtn = new QPushButton(QString::fromUtf8("退出登录"));
    m_logoutBtn->setStyleSheet("background-color: #9E9E9E;");
    m_logoutBtn->setFixedWidth(100);

    topLayout->addWidget(titleLabel);
    topLayout->addStretch();
    topLayout->addWidget(m_timeLabel);
    topLayout->addWidget(m_logoutBtn);

    leftLayout->addLayout(topLayout);

    m_statsLabel = new QLabel();
    m_statsLabel->setStyleSheet("font-size: 14px; padding: 10px; background-color: #e3f2fd; border-radius: 5px;");
    updateStatistics();

    leftLayout->addWidget(m_statsLabel);

    QScrollArea *scrollArea = new QScrollArea();
    scrollArea->setWidgetResizable(true);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    QWidget *gridContainer = new QWidget();
    m_monitorGrid = new QGridLayout(gridContainer);
    m_monitorGrid->setSpacing(10);

    scrollArea->setWidget(gridContainer);

    leftLayout->addWidget(scrollArea, 1);

    QHBoxLayout *btnLayout = new QHBoxLayout();

    m_refreshBtn = new QPushButton(QString::fromUtf8("刷新状态"));
    m_exportBtn = new QPushButton(QString::fromUtf8("导出报告"));
    m_exportBtn->setStyleSheet("background-color: #FF9800;");

    btnLayout->addWidget(m_refreshBtn);
    btnLayout->addWidget(m_exportBtn);
    btnLayout->addStretch();

    leftLayout->addLayout(btnLayout);

    mainLayout->addLayout(leftLayout, 3);

    QVBoxLayout *rightLayout = new QVBoxLayout();

    QGroupBox *warningGroup = new QGroupBox(QString::fromUtf8("实时警告"));
    QVBoxLayout *warningLayout = new QVBoxLayout(warningGroup);

    m_warningTable = new QTableWidget();
    m_warningTable->setColumnCount(4);
    m_warningTable->setHorizontalHeaderLabels({
        QString::fromUtf8("时间"),
        QString::fromUtf8("座位"),
        QString::fromUtf8("学号"),
        QString::fromUtf8("类型")
    });
    m_warningTable->horizontalHeader()->setStretchLastSection(true);
    m_warningTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    warningLayout->addWidget(m_warningTable);

    rightLayout->addWidget(warningGroup);

    mainLayout->addLayout(rightLayout, 1);

    connect(m_refreshBtn, &QPushButton::clicked, this, &MonitorWidget::onRefreshClicked);
    connect(m_exportBtn, &QPushButton::clicked, this, &MonitorWidget::onExportClicked);
    connect(m_logoutBtn, &QPushButton::clicked, this, &MonitorWidget::onLogoutClicked);
}

void MonitorWidget::startMonitoring()
{
    m_lastWarningCount = 0;
    m_warningStudents = 0;
    m_warningTable->setRowCount(0);
    createMonitorGrid();
    m_updateTimer->start(2000);
    onTimerTick();
}

void MonitorWidget::stopMonitoring()
{
    m_updateTimer->stop();

    for (auto view : m_monitorViews) {
        delete view;
    }
    m_monitorViews.clear();
}

void MonitorWidget::createMonitorGrid()
{
    for (auto view : m_monitorViews) {
        m_monitorGrid->removeWidget(view);
        delete view;
    }
    m_monitorViews.clear();

    Exam exam = DatabaseManager::instance().getCurrentExam();
    if (!exam.isValid()) {
        m_totalStudents = 0;
        m_onlineStudents = 0;
        updateStatistics();
        return;
    }

    QVector<int> occupiedSeats = DatabaseManager::instance().getOccupiedSeats(exam.id);

    m_totalStudents = occupiedSeats.size();
    m_onlineStudents = 0;

    int cols = 5;
    int row = 0, col = 0;

    for (int seatId : occupiedSeats) {
        QString studentId = DatabaseManager::instance().getStudentBySeat(seatId, exam.id);

        if (studentId.isEmpty()) continue;

        StudentMonitorView *view = new StudentMonitorView(studentId, seatId, this);

        connect(view, &StudentMonitorView::warningTriggered, this, &MonitorWidget::onWarningTriggered);
        connect(view, &StudentMonitorView::kickRequested, this, &MonitorWidget::onKickStudent);

        m_monitorGrid->addWidget(view, row, col);
        m_monitorViews[studentId] = view;

        col++;
        if (col >= cols) {
            col = 0;
            row++;
        }

        m_onlineStudents++;
    }

    updateStatistics();
}

void MonitorWidget::updateStatistics()
{
    int registeredFaces = DatabaseManager::instance().getFaceRegisteredCount();

    m_statsLabel->setText(QString::fromUtf8(
        "总考生: %1  |  在线: %2  |  已注册人脸: %3  |  警告: %4")
        .arg(m_totalStudents)
        .arg(m_onlineStudents)
        .arg(registeredFaces)
        .arg(m_warningStudents));
}

void MonitorWidget::pollWarnings()
{
    Exam exam = DatabaseManager::instance().getCurrentExam();
    if (!exam.isValid()) return;

    QVector<QVariantMap> warnings = DatabaseManager::instance().getWarningRecords(exam.id);

    if (warnings.size() <= m_lastWarningCount) return;

    for (int i = m_lastWarningCount; i < warnings.size(); ++i) {
        const QVariantMap &w = warnings[i];
        QString studentId = w["student_id"].toString();
        QString warningType = w["warning_type"].toString();
        QString warningTime = w["created_at"].toDateTime().toString("hh:mm:ss");
        if (warningTime.isEmpty()) {
            warningTime = w["warning_time"].toString();
            if (warningTime.length() > 8) {
                warningTime = warningTime.right(8);
            }
        }

        int row = m_warningTable->rowCount();
        m_warningTable->insertRow(row);

        StudentMonitorView *view = m_monitorViews.value(studentId);
        int seatId = view ? view->seatId() : 0;

        m_warningTable->setItem(row, 0, new QTableWidgetItem(warningTime));
        m_warningTable->setItem(row, 1, new QTableWidgetItem(QString::number(seatId)));
        m_warningTable->setItem(row, 2, new QTableWidgetItem(studentId));
        m_warningTable->setItem(row, 3, new QTableWidgetItem(warningType));

        m_warningTable->scrollToBottom();

        if (view) {
            QVector<QVariantMap> studentWarnings;
            for (const QVariantMap &ww : warnings) {
                if (ww["student_id"].toString() == studentId) {
                    studentWarnings.append(ww);
                }
            }
            view->setWarningCount(studentWarnings.size());
        }

        m_warningStudents++;
    }

    m_lastWarningCount = warnings.size();
    updateStatistics();
}

void MonitorWidget::onRefreshClicked()
{
    createMonitorGrid();
    m_lastWarningCount = 0;
    m_warningStudents = 0;
    m_warningTable->setRowCount(0);
    pollWarnings();
}

void MonitorWidget::onExportClicked()
{
    QString fileName = QFileDialog::getSaveFileName(this,
        QString::fromUtf8("保存监考报告"), "monitor_report.csv", "CSV Files (*.csv)");

    if (fileName.isEmpty()) return;

    Exam exam = DatabaseManager::instance().getCurrentExam();
    QVector<QVariantMap> warnings = DatabaseManager::instance().getWarningRecords(exam.id);

    if (ExcelExporter::exportWarnings(fileName, warnings)) {
        QMessageBox::information(this, QString::fromUtf8("成功"), QString::fromUtf8("报告导出成功"));
    } else {
        QMessageBox::warning(this, QString::fromUtf8("错误"), QString::fromUtf8("报告导出失败"));
    }
}

void MonitorWidget::onLogoutClicked()
{
    stopMonitoring();
    emit logoutRequested();
}

void MonitorWidget::onWarningTriggered(const QString &studentId)
{
    Q_UNUSED(studentId)
    updateStatistics();
}

void MonitorWidget::onKickStudent(const QString &studentId)
{
    int ret = QMessageBox::question(this, QString::fromUtf8("确认"),
        QString::fromUtf8("确定强制考生 %1 离场吗？").arg(studentId),
        QMessageBox::Yes | QMessageBox::No);

    if (ret == QMessageBox::Yes) {
        StudentMonitorView *view = m_monitorViews.value(studentId);
        if (view) {
            view->setStatus(3);
        }

        Exam exam = DatabaseManager::instance().getCurrentExam();
        if (exam.isValid()) {
            DatabaseManager::instance().addWarningRecord(studentId, exam.id,
                QString::fromUtf8("强制离场"), QString::fromUtf8("监考端强制离场"));
            DatabaseManager::instance().updateExamStatus(studentId, exam.id, 3);
        }

        QMessageBox::information(this, QString::fromUtf8("提示"),
            QString::fromUtf8("考生 %1 已被强制离场").arg(studentId));
    }
}

void MonitorWidget::onTimerTick()
{
    m_timeLabel->setText(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));
    pollWarnings();
}
