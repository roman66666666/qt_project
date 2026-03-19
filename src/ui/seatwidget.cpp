#include "seatwidget.h"
#include "database/databasemanager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QRandomGenerator>
#include <QScrollArea>

SeatWidget::SeatWidget(QWidget *parent)
    : QWidget(parent)
    , m_selectedSeat(-1)
{
    setupUI();
}

SeatWidget::~SeatWidget()
{
}

void SeatWidget::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    
    QHBoxLayout *topLayout = new QHBoxLayout();
    
    m_backBtn = new QPushButton(QString::fromUtf8("返回"));
    m_backBtn->setFixedWidth(100);
    m_backBtn->setStyleSheet("background-color: #9E9E9E;");
    
    m_examInfoLabel = new QLabel(QString::fromUtf8("当前考试: 未设置"));
    m_examInfoLabel->setStyleSheet("font-size: 16px; font-weight: bold;");
    
    m_studentInfoLabel = new QLabel(QString::fromUtf8("考生: 未登录"));
    m_studentInfoLabel->setStyleSheet("font-size: 14px;");
    
    topLayout->addWidget(m_backBtn);
    topLayout->addStretch();
    topLayout->addWidget(m_examInfoLabel);
    topLayout->addStretch();
    topLayout->addWidget(m_studentInfoLabel);
    
    mainLayout->addLayout(topLayout);
    
    QLabel *titleLabel = new QLabel(QString::fromUtf8("请选择座位"));
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("font-size: 20px; font-weight: bold; margin: 10px;");
    mainLayout->addWidget(titleLabel);
    
    QLabel *legendLabel = new QLabel(QString::fromUtf8("图例: 绿色=可用  红色=已占用  蓝色=已选择"));
    legendLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(legendLabel);
    
    QScrollArea *scrollArea = new QScrollArea();
    scrollArea->setWidgetResizable(true);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    
    QWidget *seatContainer = new QWidget();
    m_seatGrid = new QGridLayout(seatContainer);
    m_seatGrid->setSpacing(10);
    
    scrollArea->setWidget(seatContainer);
    mainLayout->addWidget(scrollArea, 1);
    
    QHBoxLayout *bottomLayout = new QHBoxLayout();
    
    m_randomBtn = new QPushButton(QString::fromUtf8("随机分配座位"));
    m_randomBtn->setStyleSheet("background-color: #FF9800;");
    
    bottomLayout->addStretch();
    bottomLayout->addWidget(m_randomBtn);
    bottomLayout->addStretch();
    
    mainLayout->addLayout(bottomLayout);
    
    connect(m_backBtn, &QPushButton::clicked, this, &SeatWidget::onBackClicked);
    connect(m_randomBtn, &QPushButton::clicked, this, &SeatWidget::onRandomSeatClicked);
}

void SeatWidget::loadCurrentExam()
{
    Exam exam = DatabaseManager::instance().getCurrentExam();
    if (exam.isValid()) {
        setExam(exam);
    } else {
        m_examInfoLabel->setText(QString::fromUtf8("当前考试: 无进行中的考试"));
    }
    m_selectedSeat = -1;
}

void SeatWidget::setExam(const Exam &exam)
{
    m_currentExam = exam;
    m_examInfoLabel->setText(QString::fromUtf8("当前考试: %1 - %2").arg(exam.name).arg(exam.subject));
    createSeatGrid(exam.rows, exam.cols);
    updateSeatStatus();
}

void SeatWidget::setStudentId(const QString &studentId)
{
    m_studentId = studentId;
    
    Student student = DatabaseManager::instance().getStudent(studentId);
    if (student.isValid()) {
        m_studentInfoLabel->setText(QString::fromUtf8("考生: %1 (%2)").arg(student.name).arg(studentId));
    } else {
        m_studentInfoLabel->setText(QString::fromUtf8("考生: %1").arg(studentId));
    }
}

void SeatWidget::refreshSeats()
{
    updateSeatStatus();
}

void SeatWidget::createSeatGrid(int rows, int cols)
{
    for (QPushButton *btn : m_seatButtons) {
        m_seatGrid->removeWidget(btn);
        delete btn;
    }
    m_seatButtons.clear();
    
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            int seatId = i * cols + j + 1;
            
            QPushButton *btn = new QPushButton(QString::number(seatId));
            btn->setFixedSize(60, 60);
            btn->setProperty("seatId", seatId);
            btn->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; "
                               "font-size: 16px; font-weight: bold; border-radius: 5px; }"
                               "QPushButton:hover { background-color: #45a049; }");
            
            connect(btn, &QPushButton::clicked, this, &SeatWidget::onSeatClicked);
            
            m_seatGrid->addWidget(btn, i, j);
            m_seatButtons.append(btn);
        }
    }
}

void SeatWidget::updateSeatStatus()
{
    if (!m_currentExam.isValid()) return;

    QVector<int> occupiedSeats = DatabaseManager::instance().getOccupiedSeats(m_currentExam.id);
    
    for (QPushButton *btn : m_seatButtons) {
        int seatId = btn->property("seatId").toInt();
        
        if (occupiedSeats.contains(seatId)) {
            btn->setStyleSheet("QPushButton { background-color: #f44336; color: white; "
                               "font-size: 16px; font-weight: bold; border-radius: 5px; }");
            btn->setEnabled(false);
        } else if (seatId == m_selectedSeat) {
            btn->setStyleSheet("QPushButton { background-color: #2196F3; color: white; "
                               "font-size: 16px; font-weight: bold; border-radius: 5px; }");
        } else {
            btn->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; "
                               "font-size: 16px; font-weight: bold; border-radius: 5px; }"
                               "QPushButton:hover { background-color: #45a049; }");
            btn->setEnabled(true);
        }
    }
}

void SeatWidget::onSeatClicked()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;
    
    int seatId = btn->property("seatId").toInt();
    
    if (m_studentId.isEmpty()) {
        QMessageBox::warning(this, QString::fromUtf8("提示"), QString::fromUtf8("请先登录"));
        return;
    }

    if (!m_currentExam.isValid()) {
        QMessageBox::warning(this, QString::fromUtf8("提示"), QString::fromUtf8("当前没有进行中的考试"));
        return;
    }
    
    int ret = QMessageBox::question(this, QString::fromUtf8("确认"), 
        QString::fromUtf8("确定选择座位 %1 吗？").arg(seatId),
        QMessageBox::Yes | QMessageBox::No);
    
    if (ret == QMessageBox::Yes) {
        m_selectedSeat = seatId;
        DatabaseManager::instance().bindSeat(m_studentId, m_currentExam.id, seatId);
        updateSeatStatus();
        emit seatSelected(seatId, m_studentId);
    }
}

void SeatWidget::onBackClicked()
{
    emit backRequested();
}

void SeatWidget::onRandomSeatClicked()
{
    if (m_studentId.isEmpty()) {
        QMessageBox::warning(this, QString::fromUtf8("提示"), QString::fromUtf8("请先登录"));
        return;
    }

    if (!m_currentExam.isValid()) {
        QMessageBox::warning(this, QString::fromUtf8("提示"), QString::fromUtf8("当前没有进行中的考试"));
        return;
    }
    
    QVector<int> occupiedSeats = DatabaseManager::instance().getOccupiedSeats(m_currentExam.id);
    QVector<int> availableSeats;
    
    for (int i = 1; i <= m_currentExam.totalSeats; ++i) {
        if (!occupiedSeats.contains(i)) {
            availableSeats.append(i);
        }
    }
    
    if (availableSeats.isEmpty()) {
        QMessageBox::warning(this, QString::fromUtf8("提示"), QString::fromUtf8("没有可用座位"));
        return;
    }
    
    int randomIndex = QRandomGenerator::global()->bounded(availableSeats.size());
    int seatId = availableSeats[randomIndex];
    
    m_selectedSeat = seatId;
    DatabaseManager::instance().bindSeat(m_studentId, m_currentExam.id, seatId);
    updateSeatStatus();
    
    QMessageBox::information(this, QString::fromUtf8("提示"), 
        QString::fromUtf8("已为您分配座位: %1").arg(seatId));
    
    emit seatSelected(seatId, m_studentId);
}
