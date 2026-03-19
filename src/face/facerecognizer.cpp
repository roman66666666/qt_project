#include "facerecognizer.h"
#include <QFile>
#include <QDir>
#include <QDataStream>
#include <QDebug>
#include <QImage>

FaceRecognizer& FaceRecognizer::instance()
{
    static FaceRecognizer instance;
    return instance;
}

FaceRecognizer::FaceRecognizer(QObject *parent)
    : QObject(parent), m_initialized(false), m_threshold(0.4)
{
}

FaceRecognizer::~FaceRecognizer()
{
}

bool FaceRecognizer::init(const QString &cascadePath)
{
    QString path = cascadePath;
    if (path.isEmpty()) {
        path = ":/resources/haarcascade_frontalface_default.xml";
    }

    if (path.startsWith(":/")) {
        QFile file(path);
        if (file.open(QIODevice::ReadOnly)) {
            QByteArray data = file.readAll();
            file.close();
            QString tempPath = QDir::tempPath() + "/haarcascade.xml";
            QFile tempFile(tempPath);
            if (tempFile.open(QIODevice::WriteOnly)) {
                tempFile.write(data);
                tempFile.close();
                path = tempPath;
            }
        }
    }

    if (m_faceCascade.load(path.toStdString())) {
        m_initialized = true;
        return true;
    }

    std::vector<std::string> defaultPaths = {
        "haarcascade_frontalface_default.xml",
        "resources/haarcascade_frontalface_default.xml",
        "../resources/haarcascade_frontalface_default.xml",
        "C:/opencv/build/etc/haarcascades/haarcascade_frontalface_default.xml"
    };

    for (const auto &p : defaultPaths) {
        if (m_faceCascade.load(p)) {
            m_initialized = true;
            return true;
        }
    }

    return false;
}

bool FaceRecognizer::isInitialized() const
{
    return m_initialized;
}

std::vector<cv::Rect> FaceRecognizer::detectFaces(const cv::Mat &frame)
{
    std::vector<cv::Rect> faces;
    if (!m_initialized || frame.empty()) {
        return faces;
    }

    cv::Mat gray;
    if (frame.channels() == 3) {
        cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
    } else {
        gray = frame.clone();
    }

    cv::equalizeHist(gray, gray);
    m_faceCascade.detectMultiScale(gray, faces, 1.1, 3, 0, cv::Size(80, 80));

    return faces;
}

cv::Mat FaceRecognizer::extractFace(const cv::Mat &frame, const cv::Rect &faceRect)
{
    if (frame.empty()) {
        return cv::Mat();
    }

    cv::Rect safeRect = faceRect & cv::Rect(0, 0, frame.cols, frame.rows);
    if (safeRect.width <= 0 || safeRect.height <= 0) {
        return cv::Mat();
    }

    cv::Mat face = frame(safeRect).clone();
    cv::Mat gray;

    if (face.channels() == 3) {
        cv::cvtColor(face, gray, cv::COLOR_BGR2GRAY);
    } else {
        gray = face;
    }

    cv::Mat resized;
    cv::resize(gray, resized, cv::Size(100, 100));
    cv::equalizeHist(resized, resized);

    return resized;
}

void FaceRecognizer::addTrainingSample(const QString &studentId, const cv::Mat &face)
{
    if (face.empty()) return;

    cv::Mat normalized;
    if (face.size() != cv::Size(100, 100)) {
        cv::resize(face, normalized, cv::Size(100, 100));
    } else {
        normalized = face.clone();
    }

    if (normalized.channels() == 3) {
        cv::cvtColor(normalized, normalized, cv::COLOR_BGR2GRAY);
    }

    m_trainingSamples[studentId].append(normalized);
}

void FaceRecognizer::clearTrainingSamples(const QString &studentId)
{
    m_trainingSamples.remove(studentId);
    m_faceTemplates.remove(studentId);
}

int FaceRecognizer::getTrainingSampleCount(const QString &studentId) const
{
    return m_trainingSamples.value(studentId).size();
}

double FaceRecognizer::compareFaces(const cv::Mat &face1, const cv::Mat &face2)
{
    if (face1.empty() || face2.empty()) return 0.0;
    if (face1.size() != face2.size()) return 0.0;

    cv::Mat result;
    cv::matchTemplate(face1, face2, result, cv::TM_CCOEFF_NORMED);
    return result.at<float>(0, 0);
}

cv::Mat FaceRecognizer::averageFace(const QVector<cv::Mat> &faces)
{
    if (faces.isEmpty()) return cv::Mat();

    cv::Mat sum = cv::Mat::zeros(100, 100, CV_64F);
    for (const cv::Mat &face : faces) {
        cv::Mat temp;
        face.convertTo(temp, CV_64F);
        sum += temp;
    }
    sum /= faces.size();

    cv::Mat avg;
    sum.convertTo(avg, CV_8U);
    return avg;
}

bool FaceRecognizer::trainModel()
{
    m_faceTemplates.clear();

    for (auto it = m_trainingSamples.begin(); it != m_trainingSamples.end(); ++it) {
        if (!it.value().isEmpty()) {
            m_faceTemplates[it.key()] = averageFace(it.value());
        }
    }

    return !m_faceTemplates.isEmpty();
}

QString FaceRecognizer::recognize(const cv::Mat &face, double &confidence)
{
    confidence = 0;
    if (face.empty()) {
        return QString();
    }

    if (m_faceTemplates.isEmpty() && m_trainingSamples.isEmpty()) {
        return QString();
    }

    cv::Mat normalized;
    if (face.size() != cv::Size(100, 100)) {
        cv::resize(face, normalized, cv::Size(100, 100));
    } else {
        normalized = face.clone();
    }

    if (normalized.channels() == 3) {
        cv::cvtColor(normalized, normalized, cv::COLOR_BGR2GRAY);
    }

    QString bestMatch;
    double bestScore = -1;

    for (auto it = m_trainingSamples.begin(); it != m_trainingSamples.end(); ++it) {
        double maxScore = -1;
        for (const cv::Mat &sample : it.value()) {
            double score = compareFaces(normalized, sample);
            if (score > maxScore) {
                maxScore = score;
            }
        }
        if (maxScore > bestScore) {
            bestScore = maxScore;
            bestMatch = it.key();
        }
    }

    for (auto it = m_faceTemplates.begin(); it != m_faceTemplates.end(); ++it) {
        double score = compareFaces(normalized, it.value());
        if (score > bestScore) {
            bestScore = score;
            bestMatch = it.key();
        }
    }

    confidence = bestScore;

    if (bestScore >= m_threshold) {
        return bestMatch;
    }

    return QString();
}

bool FaceRecognizer::saveModel(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly)) {
        return false;
    }

    QDataStream stream(&file);

    qint32 templateCount = m_faceTemplates.size();
    stream << templateCount;

    for (auto it = m_faceTemplates.begin(); it != m_faceTemplates.end(); ++it) {
        stream << it.key();
        const cv::Mat &mat = it.value();
        stream << (qint32)mat.rows << (qint32)mat.cols << (qint32)mat.type();
        QByteArray data((const char*)mat.data, mat.rows * mat.cols * mat.elemSize());
        stream << data;
    }

    qint32 sampleCount = m_trainingSamples.size();
    stream << sampleCount;

    for (auto it = m_trainingSamples.begin(); it != m_trainingSamples.end(); ++it) {
        stream << it.key();
        stream << (qint32)it.value().size();
        for (const cv::Mat &mat : it.value()) {
            stream << (qint32)mat.rows << (qint32)mat.cols << (qint32)mat.type();
            QByteArray data((const char*)mat.data, mat.rows * mat.cols * mat.elemSize());
            stream << data;
        }
    }

    file.close();
    return true;
}

bool FaceRecognizer::loadModel(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        return false;
    }

    m_faceTemplates.clear();
    m_trainingSamples.clear();

    QDataStream stream(&file);
    qint32 templateCount;
    stream >> templateCount;

    for (int i = 0; i < templateCount; ++i) {
        QString studentId;
        qint32 rows, cols, type;
        QByteArray data;

        stream >> studentId >> rows >> cols >> type >> data;

        cv::Mat mat(rows, cols, type);
        memcpy(mat.data, data.constData(), data.size());

        m_faceTemplates[studentId] = mat;
    }

    if (!stream.atEnd()) {
        qint32 sampleCount;
        stream >> sampleCount;

        for (int i = 0; i < sampleCount; ++i) {
            QString studentId;
            qint32 numSamples;
            stream >> studentId >> numSamples;

            for (int j = 0; j < numSamples; ++j) {
                qint32 rows, cols, type;
                QByteArray data;
                stream >> rows >> cols >> type >> data;

                cv::Mat mat(rows, cols, type);
                memcpy(mat.data, data.constData(), data.size());

                m_trainingSamples[studentId].append(mat);
            }
        }
    }

    file.close();
    return true;
}

void FaceRecognizer::setThreshold(double threshold)
{
    m_threshold = threshold;
}

double FaceRecognizer::getThreshold() const
{
    return m_threshold;
}

int FaceRecognizer::getRegisteredCount() const
{
    return m_faceTemplates.size();
}

QImage FaceRecognizer::matToQImage(const cv::Mat &mat)
{
    if (mat.empty()) {
        return QImage();
    }

    if (mat.type() == CV_8UC3) {
        cv::Mat rgb;
        cv::cvtColor(mat, rgb, cv::COLOR_BGR2RGB);
        return QImage(rgb.data, rgb.cols, rgb.rows, rgb.step, QImage::Format_RGB888).copy();
    } else if (mat.type() == CV_8UC1) {
        return QImage(mat.data, mat.cols, mat.rows, mat.step, QImage::Format_Grayscale8).copy();
    }

    return QImage();
}
