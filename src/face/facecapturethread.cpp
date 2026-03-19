#include "facecapturethread.h"
#include "facerecognizer.h"

FaceCaptureThread::FaceCaptureThread(QObject *parent)
    : QThread(parent)
    , m_running(false)
    , m_paused(false)
    , m_detectFace(true)
    , m_recognizeFace(false)
    , m_targetLabel(-1)
    , m_frameInterval(33)
    , m_noFaceCount(0)
    , m_recognizeInterval(5)
    , m_frameCount(0)
{
}

FaceCaptureThread::~FaceCaptureThread()
{
    stopCapture();
    closeCamera();
}

bool FaceCaptureThread::openCamera(int deviceId)
{
    QMutexLocker locker(&m_mutex);

    if (m_camera.isOpened()) {
        m_camera.release();
    }

    m_camera.open(deviceId);

    if (!m_camera.isOpened()) {
        emit cameraError(QString::fromUtf8("无法打开摄像头"));
        return false;
    }

    m_camera.set(cv::CAP_PROP_FRAME_WIDTH, 640);
    m_camera.set(cv::CAP_PROP_FRAME_HEIGHT, 480);
    m_camera.set(cv::CAP_PROP_FPS, 30);

    return true;
}

void FaceCaptureThread::closeCamera()
{
    QMutexLocker locker(&m_mutex);

    if (m_camera.isOpened()) {
        m_camera.release();
    }
}

bool FaceCaptureThread::isOpened() const
{
    return m_camera.isOpened();
}

void FaceCaptureThread::startCapture()
{
    m_running = true;
    m_paused = false;
    m_frameCount = 0;
    m_noFaceCount = 0;

    if (!isRunning()) {
        start();
    }
}

void FaceCaptureThread::stopCapture()
{
    m_running = false;
    m_paused = false;

    if (isRunning()) {
        quit();
        wait(3000);
    }
}

void FaceCaptureThread::pauseCapture()
{
    m_paused = true;
}

void FaceCaptureThread::resumeCapture()
{
    m_paused = false;
}

void FaceCaptureThread::enableFaceDetection(bool enable)
{
    m_detectFace = enable;
}

void FaceCaptureThread::enableFaceRecognition(bool enable)
{
    m_recognizeFace = enable;
}

void FaceCaptureThread::setTargetLabel(int label)
{
    m_targetLabel = label;
}

int FaceCaptureThread::getTargetLabel() const
{
    return m_targetLabel;
}

void FaceCaptureThread::setStudentId(const QString &studentId)
{
    m_studentId = studentId;
}

QString FaceCaptureThread::getStudentId() const
{
    return m_studentId;
}

cv::Mat FaceCaptureThread::getCurrentFrame() const
{
    QMutexLocker locker(const_cast<QMutex*>(&m_mutex));
    return m_currentFrame.clone();
}

QImage FaceCaptureThread::getCurrentImage() const
{
    QMutexLocker locker(const_cast<QMutex*>(&m_mutex));
    return FaceRecognizer::matToQImage(m_currentFrame);
}

void FaceCaptureThread::run()
{
    while (m_running) {
        if (m_paused) {
            msleep(100);
            continue;
        }

        cv::Mat frame;
        {
            QMutexLocker locker(&m_mutex);

            if (!m_camera.isOpened()) {
                emit cameraError(QString::fromUtf8("摄像头未打开"));
                break;
            }

            m_camera >> frame;

            if (frame.empty()) {
                emit cameraError(QString::fromUtf8("无法读取画面"));
                continue;
            }

            cv::flip(frame, frame, 1);
            m_currentFrame = frame.clone();
        }

        cv::Mat displayFrame = frame.clone();
        m_frameCount++;

        if (m_detectFace) {
            std::vector<cv::Rect> faces = FaceRecognizer::instance().detectFaces(frame);
            bool faceFound = !faces.empty();

            if (faceFound) {
                cv::Rect faceRect = faces[0];
                m_noFaceCount = 0;

                cv::rectangle(displayFrame, faceRect, cv::Scalar(0, 255, 0), 2);

                cv::Mat faceImg = FaceRecognizer::instance().extractFace(frame, faceRect);
                QImage faceQImg = FaceRecognizer::matToQImage(faceImg);
                QRect qRect(faceRect.x, faceRect.y, faceRect.width, faceRect.height);

                emit faceDetected(qRect, faceQImg);

                if (m_recognizeFace && (m_frameCount % m_recognizeInterval == 0)) {
                    double confidence;
                    QString matchedId = FaceRecognizer::instance().recognize(faceImg, confidence);

                    bool verified = (!matchedId.isEmpty() && matchedId == m_studentId);
                    int label = verified ? m_targetLabel : -1;
                    emit faceRecognized(label, confidence);

                    QString text;
                    cv::Scalar color;

                    if (verified) {
                        text = "Verified";
                        color = cv::Scalar(0, 255, 0);
                    } else {
                        text = "Unknown";
                        color = cv::Scalar(0, 0, 255);
                    }

                    cv::putText(displayFrame, text.toStdString(), cv::Point(faceRect.x, faceRect.y - 10),
                                cv::FONT_HERSHEY_SIMPLEX, 0.8, color, 2);
                }
            } else {
                m_noFaceCount++;

                if (m_noFaceCount >= NO_FACE_THRESHOLD) {
                    emit noFaceDetected();
                }
            }
        }

        QImage qImage = FaceRecognizer::matToQImage(displayFrame);
        emit frameReady(qImage);

        msleep(m_frameInterval);
    }
}
