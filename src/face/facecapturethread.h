#ifndef FACECAPTURETHREAD_H
#define FACECAPTURETHREAD_H

#include <QThread>
#include <QMutex>
#include <QImage>
#include <opencv2/opencv.hpp>

class FaceCaptureThread : public QThread
{
    Q_OBJECT

public:
    void setStudentId(const QString &studentId);
    QString getStudentId() const;
    explicit FaceCaptureThread(QObject *parent = nullptr);
    ~FaceCaptureThread();
    
    bool openCamera(int deviceId = 0);
    void closeCamera();
    bool isOpened() const;
    
    void startCapture();
    void stopCapture();
    void pauseCapture();
    void resumeCapture();
    
    void enableFaceDetection(bool enable);
    void enableFaceRecognition(bool enable);
    
    void setTargetLabel(int label);
    int getTargetLabel() const;
    
    cv::Mat getCurrentFrame() const;
    QImage getCurrentImage() const;

signals:
    void frameReady(const QImage &image);
    void faceDetected(const QRect &rect, const QImage &face);
    void faceRecognized(int label, double confidence);
    void noFaceDetected();
    void cameraError(const QString &error);

protected:
    void run() override;

private:
    QString m_studentId;
    cv::VideoCapture m_camera;
    cv::Mat m_currentFrame;
    
    QMutex m_mutex;
    
    bool m_running;
    bool m_paused;
    bool m_detectFace;
    bool m_recognizeFace;
    
    int m_targetLabel;
    int m_frameInterval;
    int m_noFaceCount;
    int m_recognizeInterval;
    int m_frameCount;
    
    static const int NO_FACE_THRESHOLD = 15;
};

#endif
