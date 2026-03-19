#include "examwidget.h"
#include "face/facerecognizer.h"
#include "database/databasemanager.h"
#include "utils/speechengine.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QMessageBox>

ExamWidget::ExamWidget(QWidget *parent)
    : QWidget(parent)
    , m_seatId(-1)
    , m_examId(-1)
    , m_remainingTime(7200)
    , m_totalTime(7200)
    , m_warningCount(0)
    , m_faceLabel_id(0)
    , m_examStarted(false)
    , m_faceRegistered(false)
    , m_faceVisible(true)
    , m_capturedSamples(0)
    , m_examFinishedFlag(false)
{
    setupUI();

    m_captureThread = new FaceCaptureThread(this);
    m_examTimer = new QTimer(this);

    connect(m_captureThread, &FaceCaptureThread::frameReady, this, &ExamWidget::onFrameReady);
    connect(m_captureThread, &FaceCaptureThread::faceDetected, this, &ExamWidget::onFaceDetected);
    connect(m_captureThread, &FaceCaptureThread::faceRecognized, this, &ExamWidget::onFaceRecognized);
    connect(m_captureThread, &FaceCaptureThread::noFaceDetected, this, &ExamWidget::onNoFaceDetected);
    connect(m_examTimer, &QTimer::timeout, this, &ExamWidget::onTimerTick);

    FaceRecognizer::instance().init(":/resources/haarcascade_frontalface_default.xml");
}

ExamWidget::~ExamWidget()
{
    stopExam();
}

void ExamWidget::setupUI()
{
    QHBoxLayout *mainLayout = new QHBoxLayout(this);

    QVBoxLayout *leftLayout = new QVBoxLayout();

    QGroupBox *cameraGroup = new QGroupBox(QString::fromUtf8("实时监控"));
    QVBoxLayout *cameraLayout = new QVBoxLayout(cameraGroup);

    m_cameraLabel = new QLabel();
    m_cameraLabel->setFixedSize(640, 480);
    m_cameraLabel->setStyleSheet("background-color: #333; border: 2px solid #4CAF50;");
    m_cameraLabel->setAlignment(Qt::AlignCenter);
    m_cameraLabel->setText(QString::fromUtf8("摄像头未启动"));

    cameraLayout->addWidget(m_cameraLabel);

    leftLayout->addWidget(cameraGroup);

    QHBoxLayout *btnLayout = new QHBoxLayout();

    m_captureBtn = new QPushButton(QString::fromUtf8("采集人脸"));
    m_captureBtn->setStyleSheet("background-color: #FF9800;");

    m_startBtn = new QPushButton(QString::fromUtf8("开始考试"));
    m_startBtn->setEnabled(false);

    m_submitBtn = new QPushButton(QString::fromUtf8("提交试卷"));
    m_submitBtn->setStyleSheet("background-color: #f44336;");
    m_submitBtn->setEnabled(false);

    btnLayout->addWidget(m_captureBtn);
    btnLayout->addWidget(m_startBtn);
    btnLayout->addWidget(m_submitBtn);

    leftLayout->addLayout(btnLayout);

    mainLayout->addLayout(leftLayout, 2);

    QVBoxLayout *rightLayout = new QVBoxLayout();

    QGroupBox *infoGroup = new QGroupBox(QString::fromUtf8("考试信息"));
    QVBoxLayout *infoLayout = new QVBoxLayout(infoGroup);

    m_seatLabel = new QLabel(QString::fromUtf8("座位号: --"));
    m_seatLabel->setStyleSheet("font-size: 16px;");

    m_studentLabel = new QLabel(QString::fromUtf8("考生: --"));
    m_studentLabel->setStyleSheet("font-size: 16px;");

    m_statusLabel = new QLabel(QString::fromUtf8("状态: 等待开始"));
    m_statusLabel->setStyleSheet("font-size: 16px; color: #FF9800;");

    infoLayout->addWidget(m_seatLabel);
    infoLayout->addWidget(m_studentLabel);
    infoLayout->addWidget(m_statusLabel);

    rightLayout->addWidget(infoGroup);

    QGroupBox *timeGroup = new QGroupBox(QString::fromUtf8("考试时间"));
    QVBoxLayout *timeLayout = new QVBoxLayout(timeGroup);

    m_timeLabel = new QLabel(QString::fromUtf8("02:00:00"));
    m_timeLabel->setStyleSheet("font-size: 36px; font-weight: bold; color: #4CAF50;");
    m_timeLabel->setAlignment(Qt::AlignCenter);

    m_timeProgress = new QProgressBar();
    m_timeProgress->setRange(0, 100);
    m_timeProgress->setValue(100);

    timeLayout->addWidget(m_timeLabel);
    timeLayout->addWidget(m_timeProgress);

    rightLayout->addWidget(timeGroup);

    QGroupBox *faceGroup = new QGroupBox(QString::fromUtf8("人脸状态"));
    QVBoxLayout *faceLayout = new QVBoxLayout(faceGroup);

    m_faceLabel = new QLabel();
    m_faceLabel->setFixedSize(150, 150);
    m_faceLabel->setStyleSheet("background-color: #333; border: 2px solid #ddd;");
    m_faceLabel->setAlignment(Qt::AlignCenter);
    m_faceLabel->setText(QString::fromUtf8("未检测"));

    faceLayout->addWidget(m_faceLabel, 0, Qt::AlignCenter);

    rightLayout->addWidget(faceGroup);

    QGroupBox *warningGroup = new QGroupBox(QString::fromUtf8("警告信息"));
    QVBoxLayout *warningLayout = new QVBoxLayout(warningGroup);

    m_warningLabel = new QLabel(QString::fromUtf8("警告次数: 0 / 3"));
    m_warningLabel->setStyleSheet("font-size: 18px; color: #4CAF50;");
    m_warningLabel->setAlignment(Qt::AlignCenter);

    warningLayout->addWidget(m_warningLabel);

    rightLayout->addWidget(warningGroup);

    rightLayout->addStretch();

    mainLayout->addLayout(rightLayout, 1);

    connect(m_captureBtn, &QPushButton::clicked, this, &ExamWidget::onCaptureFaceClicked);
    connect(m_startBtn, &QPushButton::clicked, this, &ExamWidget::onStartExamClicked);
    connect(m_submitBtn, &QPushButton::clicked, this, &ExamWidget::onSubmitClicked);
}

void ExamWidget::resetState()
{
    m_examStarted = false;
    m_faceRegistered = false;
    m_faceVisible = true;
    m_capturedSamples = 0;
    m_warningCount = 0;
    m_examFinishedFlag = false;
    m_warningCooldown.invalidate();
    m_noFaceTimer.invalidate();

    m_startBtn->setEnabled(false);
    m_submitBtn->setEnabled(false);
    m_captureBtn->setEnabled(true);

    m_warningLabel->setText(QString::fromUtf8("警告次数: 0 / 3"));
    m_warningLabel->setStyleSheet("font-size: 18px; color: #4CAF50;");

    m_faceLabel->clear();
    m_faceLabel->setText(QString::fromUtf8("未检测"));
    m_faceLabel->setStyleSheet("background-color: #333; border: 2px solid #ddd;");

    m_cameraLabel->clear();
    m_cameraLabel->setText(QString::fromUtf8("摄像头未启动"));

    m_timeLabel->setStyleSheet("font-size: 36px; font-weight: bold; color: #4CAF50;");
}

void ExamWidget::setSeatInfo(int seatId, const QString &studentId)
{
    m_captureThread->stopCapture();
    m_captureThread->closeCamera();
    m_examTimer->stop();

    resetState();

    m_seatId = seatId;
    m_studentId = studentId;
    m_faceLabel_id = qHash(studentId) % 10000;

    Exam exam = DatabaseManager::instance().getCurrentExam();
    if (exam.isValid()) {
        m_examId = exam.id;
        m_totalTime = exam.duration * 60;
        m_remainingTime = m_totalTime;
    } else {
        m_examId = 1;
        m_totalTime = 7200;
        m_remainingTime = 7200;
    }

    int hours = m_remainingTime / 3600;
    int minutes = (m_remainingTime % 3600) / 60;
    int seconds = m_remainingTime % 60;
    m_timeLabel->setText(QString("%1:%2:%3")
        .arg(hours, 2, 10, QChar('0'))
        .arg(minutes, 2, 10, QChar('0'))
        .arg(seconds, 2, 10, QChar('0')));
    m_timeProgress->setValue(100);

    m_seatLabel->setText(QString::fromUtf8("座位号: %1").arg(seatId));

    Student student = DatabaseManager::instance().getStudent(studentId);
    if (student.isValid()) {
        m_studentLabel->setText(QString::fromUtf8("考生: %1 (%2)").arg(student.name).arg(studentId));
    } else {
        m_studentLabel->setText(QString::fromUtf8("考生: %1").arg(studentId));
    }

    m_statusLabel->setText(QString::fromUtf8("状态: 请采集人脸"));
    m_statusLabel->setStyleSheet("font-size: 16px; color: #FF9800;");

    FaceRecognizer::instance().clearTrainingSamples(m_studentId);

    m_captureThread->setStudentId(studentId);

    if (m_captureThread->openCamera(0)) {
        m_captureThread->enableFaceDetection(true);
        m_captureThread->enableFaceRecognition(false);
        m_captureThread->startCapture();
    }

    SpeechEngine::instance()->speakAsync(QString::fromUtf8("欢迎考生%1，请先采集人脸信息").arg(studentId));
}

void ExamWidget::startExam()
{
    if (m_examFinishedFlag) {
        QMessageBox::warning(this, QString::fromUtf8("提示"), QString::fromUtf8("本次考试已结束，无法重新开始"));
        return;
    }

    m_examStarted = true;
    m_remainingTime = m_totalTime;
    m_warningCooldown.invalidate();
    m_noFaceTimer.invalidate();
    m_faceVisible = true;

    m_captureThread->enableFaceRecognition(true);
    m_captureThread->setTargetLabel(m_faceLabel_id);

    m_examTimer->start(1000);

    m_startBtn->setEnabled(false);
    m_submitBtn->setEnabled(true);
    m_captureBtn->setEnabled(false);

    m_statusLabel->setText(QString::fromUtf8("状态: 考试进行中"));
    m_statusLabel->setStyleSheet("font-size: 16px; color: #4CAF50;");

    DatabaseManager::instance().updateExamStatus(m_studentId, m_examId, 1);

    SpeechEngine::instance()->speakAsync(QString::fromUtf8("考试开始，请保持人脸在摄像头范围内"));
}

void ExamWidget::stopExam()
{
    m_examStarted = false;
    m_examTimer->stop();

    m_captureThread->stopCapture();
    m_captureThread->closeCamera();

    int duration = m_totalTime - m_remainingTime;
    if (m_examId > 0 && !m_studentId.isEmpty()) {
        DatabaseManager::instance().recordExamTime(m_studentId, m_examId, duration);
        DatabaseManager::instance().updateExamStatus(m_studentId, m_examId, 2);
    }

    m_examFinishedFlag = true;
    m_captureBtn->setEnabled(false);
    m_startBtn->setEnabled(false);
    m_submitBtn->setEnabled(false);
}

void ExamWidget::onFrameReady(const QImage &image)
{
    if (!image.isNull()) {
        QImage scaled = image.scaled(m_cameraLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
        m_cameraLabel->setPixmap(QPixmap::fromImage(scaled));
    }
}

void ExamWidget::onFaceDetected(const QRect &rect, const QImage &face)
{
    Q_UNUSED(rect)

    m_faceVisible = true;
    m_noFaceTimer.invalidate();

    if (!face.isNull()) {
        QImage scaled = face.scaled(m_faceLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
        m_faceLabel->setPixmap(QPixmap::fromImage(scaled));
        m_faceLabel->setStyleSheet("background-color: #333; border: 2px solid #4CAF50;");
    }
}

void ExamWidget::onFaceRecognized(int label, double confidence)
{
    if (!m_examStarted) return;

    m_faceVisible = true;
    m_noFaceTimer.invalidate();

    if (label != m_faceLabel_id) {
        addWarning(QString::fromUtf8("身份异常"), QString::fromUtf8("检测到非本人人脸"));
    }
}

void ExamWidget::onNoFaceDetected()
{
    m_faceLabel->setStyleSheet("background-color: #333; border: 2px solid #f44336;");
    m_faceLabel->clear();
    m_faceLabel->setText(QString::fromUtf8("未检测"));

    if (m_examStarted) {
        if (m_faceVisible) {
            m_faceVisible = false;
            m_noFaceTimer.start();
        } else if (m_noFaceTimer.isValid()) {
            qint64 elapsed = m_noFaceTimer.elapsed();
            if (elapsed >= NO_FACE_THRESHOLD_MS) {
                if (!m_warningCooldown.isValid() || m_warningCooldown.elapsed() >= WARNING_COOLDOWN_MS) {
                    addWarning(QString::fromUtf8("离席警告"), QString::fromUtf8("未检测到人脸，请保持正对摄像头"));
                }
                m_noFaceTimer.start();
            }
        }
    }
}

void ExamWidget::onTimerTick()
{
    m_remainingTime--;

    if (m_remainingTime <= 0) {
        m_examTimer->stop();
        SpeechEngine::instance()->speakAsync(QString::fromUtf8("考试时间到，系统将自动提交试卷"));
        stopExam();
        emit examFinished();
        return;
    }

    updateTimeDisplay();

    if (m_remainingTime == 600) {
        SpeechEngine::instance()->speakAsync(QString::fromUtf8("距离考试结束还有10分钟"));
    } else if (m_remainingTime == 300) {
        SpeechEngine::instance()->speakAsync(QString::fromUtf8("距离考试结束还有5分钟"));
    }
}

void ExamWidget::updateTimeDisplay()
{
    int hours = m_remainingTime / 3600;
    int minutes = (m_remainingTime % 3600) / 60;
    int seconds = m_remainingTime % 60;

    m_timeLabel->setText(QString("%1:%2:%3")
        .arg(hours, 2, 10, QChar('0'))
        .arg(minutes, 2, 10, QChar('0'))
        .arg(seconds, 2, 10, QChar('0')));

    int progress = (m_remainingTime * 100) / m_totalTime;
    m_timeProgress->setValue(progress);

    if (m_remainingTime < 600) {
        m_timeLabel->setStyleSheet("font-size: 36px; font-weight: bold; color: #f44336;");
    } else if (m_remainingTime < 1800) {
        m_timeLabel->setStyleSheet("font-size: 36px; font-weight: bold; color: #FF9800;");
    }
}

void ExamWidget::addWarning(const QString &type, const QString &description)
{
    if (m_warningCooldown.isValid() && m_warningCooldown.elapsed() < WARNING_COOLDOWN_MS) {
        return;
    }
    m_warningCooldown.start();

    m_warningCount++;

    DatabaseManager::instance().addWarningRecord(m_studentId, m_examId, type, description);

    m_warningLabel->setText(QString::fromUtf8("警告次数: %1 / 3").arg(m_warningCount));

    if (m_warningCount >= 2) {
        m_warningLabel->setStyleSheet("font-size: 18px; color: #f44336;");
    } else {
        m_warningLabel->setStyleSheet("font-size: 18px; color: #FF9800;");
    }

    SpeechEngine::instance()->speakAsync(QString::fromUtf8("警告：%1").arg(description));

    checkWarningLimit();
}

void ExamWidget::checkWarningLimit()
{
    if (m_warningCount >= MAX_WARNINGS) {
        QMessageBox::critical(this, QString::fromUtf8("警告"),
            QString::fromUtf8("您已累计3次警告，考试将被强制终止！"));

        SpeechEngine::instance()->speakAsync(QString::fromUtf8("警告次数已达上限，考试终止"));

        stopExam();
        emit examFinished();
    }
}

void ExamWidget::onStartExamClicked()
{
    if (m_examFinishedFlag) {
        QMessageBox::warning(this, QString::fromUtf8("提示"), QString::fromUtf8("本次考试已结束，无法重新开始"));
        return;
    }

    if (!m_faceRegistered) {
        QMessageBox::warning(this, QString::fromUtf8("提示"), QString::fromUtf8("请先完成人脸采集"));
        return;
    }

    int ret = QMessageBox::question(this, QString::fromUtf8("确认"),
        QString::fromUtf8("确定开始考试吗？开始后将进行人脸监控。"),
        QMessageBox::Yes | QMessageBox::No);

    if (ret == QMessageBox::Yes) {
        startExam();
    }
}

void ExamWidget::onSubmitClicked()
{
    int ret = QMessageBox::question(this, QString::fromUtf8("确认"),
        QString::fromUtf8("确定提交试卷吗？提交后无法修改。"),
        QMessageBox::Yes | QMessageBox::No);

    if (ret == QMessageBox::Yes) {
        SpeechEngine::instance()->speakAsync(QString::fromUtf8("试卷已提交，感谢您的参与"));
        stopExam();
        emit examFinished();
    }
}

void ExamWidget::onCaptureFaceClicked()
{
    if (m_examFinishedFlag) {
        QMessageBox::warning(this, QString::fromUtf8("提示"), QString::fromUtf8("本次考试已结束"));
        return;
    }

    if (m_faceRegistered) {
        return;
    }

    if (m_capturedSamples >= FACE_SAMPLES) {
        return;
    }

    cv::Mat frame = m_captureThread->getCurrentFrame();
    if (frame.empty()) {
        QMessageBox::warning(this, QString::fromUtf8("提示"), QString::fromUtf8("无法获取摄像头画面"));
        return;
    }

    std::vector<cv::Rect> faces = FaceRecognizer::instance().detectFaces(frame);
    if (faces.empty()) {
        QMessageBox::warning(this, QString::fromUtf8("提示"), QString::fromUtf8("未检测到人脸，请正对摄像头"));
        return;
    }

    cv::Rect faceRect = faces[0];
    cv::Mat face = FaceRecognizer::instance().extractFace(frame, faceRect);

    if (face.empty()) {
        QMessageBox::warning(this, QString::fromUtf8("提示"), QString::fromUtf8("人脸提取失败，请重试"));
        return;
    }

    FaceRecognizer::instance().addTrainingSample(m_studentId, face);

    m_capturedSamples++;

    m_statusLabel->setText(QString::fromUtf8("状态: 采集中 %1/%2").arg(m_capturedSamples).arg(FACE_SAMPLES));

    if (m_capturedSamples >= FACE_SAMPLES) {
        FaceRecognizer::instance().trainModel();
        FaceRecognizer::instance().saveModel("face_model.xml");

        m_faceRegistered = true;
        m_startBtn->setEnabled(true);
        m_captureBtn->setEnabled(false);

        m_statusLabel->setText(QString::fromUtf8("状态: 人脸采集完成，可以开始考试"));
        m_statusLabel->setStyleSheet("font-size: 16px; color: #4CAF50;");

        DatabaseManager::instance().updateFaceRegistered(m_studentId, true);

        SpeechEngine::instance()->speakAsync(QString::fromUtf8("人脸采集完成，请点击开始考试"));

        QMessageBox::information(this, QString::fromUtf8("提示"), QString::fromUtf8("人脸采集完成，请点击开始考试"));
    }
}
