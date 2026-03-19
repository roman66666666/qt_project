#ifndef FACERECOGNIZER_H
#define FACERECOGNIZER_H

#include <QObject>
#include <QString>
#include <QMap>
#include <QVector>
#include <opencv2/opencv.hpp>

class FaceRecognizer : public QObject
{
    Q_OBJECT
public:
    static QImage matToQImage(const cv::Mat &mat);
    static FaceRecognizer& instance();
    bool init(const QString &cascadePath = "");
    bool isInitialized() const;
    std::vector<cv::Rect> detectFaces(const cv::Mat &frame);
    cv::Mat extractFace(const cv::Mat &frame, const cv::Rect &faceRect);
    void addTrainingSample(const QString &studentId, const cv::Mat &face);
    void clearTrainingSamples(const QString &studentId);
    int getTrainingSampleCount(const QString &studentId) const;
    bool trainModel();
    QString recognize(const cv::Mat &face, double &confidence);
    bool saveModel(const QString &path);
    bool loadModel(const QString &path);
    void setThreshold(double threshold);
    double getThreshold() const;
    int getRegisteredCount() const;

private:
    explicit FaceRecognizer(QObject *parent = nullptr);
    ~FaceRecognizer();
    FaceRecognizer(const FaceRecognizer&) = delete;
    FaceRecognizer& operator=(const FaceRecognizer&) = delete;

    cv::CascadeClassifier m_faceCascade;
    bool m_initialized;
    double m_threshold;
    QMap<QString, QVector<cv::Mat>> m_trainingSamples;
    QMap<QString, cv::Mat> m_faceTemplates;

    double compareFaces(const cv::Mat &face1, const cv::Mat &face2);
    cv::Mat averageFace(const QVector<cv::Mat> &faces);
};

#endif
