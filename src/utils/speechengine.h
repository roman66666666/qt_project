#ifndef SPEECHENGINE_H
#define SPEECHENGINE_H

#include <QObject>
#include <QString>
#include <QProcess>

class SpeechEngine : public QObject
{
    Q_OBJECT
public:
    static SpeechEngine* instance();
    void speak(const QString& text);
    void speakAsync(const QString& text);
    void stop();
    void setVolume(int volume);
    void setRate(int rate);
    bool isAvailable() const;

private:
    explicit SpeechEngine(QObject *parent = nullptr);
    ~SpeechEngine();
    static SpeechEngine* m_instance;
    int m_volume;
    int m_rate;
    QProcess *m_currentProcess;

signals:
    void speakStarted(const QString& text);
    void speakFinished(const QString& text);
};

#endif
