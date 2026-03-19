#include "speechengine.h"
#include <QDir>
#include <QFile>
#include <QTextStream>
#include <QTextCodec>
#include <QDebug>

SpeechEngine* SpeechEngine::m_instance = nullptr;

SpeechEngine* SpeechEngine::instance()
{
    if (!m_instance) {
        m_instance = new SpeechEngine();
    }
    return m_instance;
}

SpeechEngine::SpeechEngine(QObject *parent) : QObject(parent),
    m_volume(100), m_rate(0), m_currentProcess(nullptr)
{
}

SpeechEngine::~SpeechEngine()
{
    stop();
}

void SpeechEngine::speak(const QString& text)
{
    speakAsync(text);
}

void SpeechEngine::speakAsync(const QString& text)
{
    if (text.isEmpty()) {
        return;
    }

    stop();

    emit speakStarted(text);
    qDebug() << "[Speech]" << text;

#ifdef Q_OS_WIN
    QString vbsPath = QDir::tempPath() + "/tts_speak.vbs";
    QFile vbsFile(vbsPath);
    if (vbsFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&vbsFile);
        QTextCodec *codec = QTextCodec::codecForName("GBK");
        if (codec) {
            out.setCodec(codec);
        }
        QString escaped = text;
        escaped.replace("\"", "\"\"");
        out << "Set voice = CreateObject(\"SAPI.SpVoice\")" << "\r\n";
        out << "voice.Volume = " << m_volume << "\r\n";
        out << "voice.Rate = " << m_rate << "\r\n";
        out << "voice.Speak \"" << escaped << "\"" << "\r\n";
        vbsFile.close();

        m_currentProcess = new QProcess(this);
        connect(m_currentProcess, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
                [this, text](int, QProcess::ExitStatus) {
            if (m_currentProcess) {
                m_currentProcess->deleteLater();
                m_currentProcess = nullptr;
            }
            emit speakFinished(text);
        });
        m_currentProcess->start("cscript", QStringList() << "//nologo" << vbsPath);
    }
#else
    emit speakFinished(text);
#endif
}

void SpeechEngine::stop()
{
    if (m_currentProcess) {
        m_currentProcess->kill();
        m_currentProcess->waitForFinished(1000);
        m_currentProcess->deleteLater();
        m_currentProcess = nullptr;
    }
}

void SpeechEngine::setVolume(int volume)
{
    m_volume = qBound(0, volume, 100);
}

void SpeechEngine::setRate(int rate)
{
    m_rate = qBound(-10, rate, 10);
}

bool SpeechEngine::isAvailable() const
{
#ifdef Q_OS_WIN
    return true;
#else
    return false;
#endif
}
