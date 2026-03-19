#ifndef LOGGER_H
#define LOGGER_H

#include <QObject>
#include <QFile>
#include <QMutex>
#include <QString>

class Logger : public QObject
{
    Q_OBJECT
public:
    enum Level {
        Debug,
        Info,
        Warning,
        Error,
        Fatal
    };

    static Logger* instance();
    void init(const QString& logDir = QString());
    void setLevel(Level level);
    void debug(const QString& message);
    void info(const QString& message);
    void warning(const QString& message);
    void error(const QString& message);
    void fatal(const QString& message);
    void log(Level level, const QString& message);
    QString logFilePath() const;

private:
    explicit Logger(QObject *parent = nullptr);
    ~Logger();
    static Logger* m_instance;
    QFile m_logFile;
    QMutex m_mutex;
    Level m_level;
    QString m_logDir;
    bool m_initialized;
    QString levelToString(Level level) const;
    void writeLog(const QString& formattedMessage);
    void rotateLogIfNeeded();

signals:
    void logMessage(int level, const QString& message);
};

#define LOG_DEBUG(msg) Logger::instance()->debug(msg)
#define LOG_INFO(msg) Logger::instance()->info(msg)
#define LOG_WARNING(msg) Logger::instance()->warning(msg)
#define LOG_ERROR(msg) Logger::instance()->error(msg)
#define LOG_FATAL(msg) Logger::instance()->fatal(msg)

#endif
