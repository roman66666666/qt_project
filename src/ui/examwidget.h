#ifndef EXAMWIDGET_H
#define EXAMWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include <QProgressBar>
#include <QElapsedTimer>
#include "face/facecapturethread.h"

class ExamWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ExamWidget(QWidget *parent = nullptr);
    ~ExamWidget();
    
    void setSeatInfo(int seatId, const QString &studentId);
    void startExam();
    void stopExam();

signals:
    void examFinished();

private slots:
    void onFrameReady(const QImage &image);
    void onFaceDetected(const QRect &rect, const QImage &face);
    void onFaceRecognized(int label, double confidence);
    void onNoFaceDetected();
    void onTimerTick();
    void onStartExamClicked();
    void onSubmitClicked();
    void onCaptureFaceClicked();

private:
    void setupUI();
    void updateTimeDisplay();
    void addWarning(const QString &type, const QString &description);
    void checkWarningLimit();
    void resetState();
    
    QLabel *m_cameraLabel;
    QLabel *m_faceLabel;
    QLabel *m_timeLabel;
    QLabel *m_warningLabel;
    QLabel *m_seatLabel;
    QLabel *m_studentLabel;
    QLabel *m_statusLabel;
    
    QPushButton *m_startBtn;
    QPushButton *m_submitBtn;
    QPushButton *m_captureBtn;
    
    QProgressBar *m_timeProgress;
    
    FaceCaptureThread *m_captureThread;
    QTimer *m_examTimer;
    QElapsedTimer m_warningCooldown;
    QElapsedTimer m_noFaceTimer;
    
    QString m_studentId;
    int m_seatId;
    int m_examId;
    int m_remainingTime;
    int m_totalTime;
    int m_warningCount;
    int m_faceLabel_id;
    bool m_examStarted;
    bool m_faceRegistered;
    bool m_faceVisible;
    bool m_examFinishedFlag;
    
    static const int MAX_WARNINGS = 3;
    static const int FACE_SAMPLES = 10;
    static const int WARNING_COOLDOWN_MS = 5000;
    static const int NO_FACE_THRESHOLD_MS = 3000;
    int m_capturedSamples;
};

#endif
