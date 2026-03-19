#include "logger.h"
#include <QDir>
#include <QDateTime>
#include <QTextStream>
#include <QCoreApplication>
#include <QDebug>

Logger* Logger::m_instance = nullptr;

Logger* Logger::instance()
{
    if (!m_instance) {
        m_instance = new Logger();
    }
    return m_instance;
}

Logger::Logger(QObject *parent) : QObject(parent),
    m_level(Info), m_initialized(false)
{
}

Logger::~Logger()
{
    if (m_logFile.isOpen()) {
        m_logFile.close();
    }
}

void Logger::init(const QString& logDir)
{
    QMutexLocker locker(&m_mutex);
    if (m_initialized) {
        return;
    }
    if (logDir.isEmpty()) {
        m_logDir = QCoreApplication::applicationDirPath() + "/logs";
    } else {
        m_logDir = logDir;
    }
    QDir dir(m_logDir);
    if (!dir.exists()) {
        dir.mkpath(".");
    }
    QString logFileName = QString("exam_%1.log").arg(QDate::currentDate().toString("yyyy-MM-dd"));
    QString logFilePath = m_logDir + "/" + logFileName;
    m_logFile.setFileName(logFilePath);
    if (m_logFile.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
        m_initialized = true;
        info(QString::fromUtf8("日志系统初始化完成"));
    }
}

void Logger::setLevel(Level level)
{
    m_level = level;
}

void Logger::debug(const QString& message)
{
    log(Debug, message);
}

void Logger::info(const QString& message)
{
    log(Info, message);
}

void Logger::warning(const QString& message)
{
    log(Warning, message);
}

void Logger::error(const QString& message)
{
    log(Error, message);
}

void Logger::fatal(const QString& message)
{
    log(Fatal, message);
}

void Logger::log(Level level, const QString& message)
{
    if (level < m_level) {
        return;
    }
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz");
    QString levelStr = levelToString(level);
    QString formattedMessage = QString("[%1] [%2] %3").arg(timestamp).arg(levelStr).arg(message);
    qDebug().noquote() << formattedMessage;
    if (m_initialized) {
        writeLog(formattedMessage);
    }
    emit logMessage(level, message);
}

QString Logger::levelToString(Level level) const
{
    switch (level) {
        case Debug: return "DEBUG";
        case Info: return "INFO";
        case Warning: return "WARNING";
        case Error: return "ERROR";
        case Fatal: return "FATAL";
        default: return "UNKNOWN";
    }
}

void Logger::writeLog(const QString& formattedMessage)
{
    QMutexLocker locker(&m_mutex);
    rotateLogIfNeeded();
    if (m_logFile.isOpen()) {
        QTextStream stream(&m_logFile);
        stream.setCodec("UTF-8");
        stream << formattedMessage << "\n";
        stream.flush();
    }
}

void Logger::rotateLogIfNeeded()
{
    if (!m_logFile.isOpen()) {
        return;
    }
    if (m_logFile.size() > 10 * 1024 * 1024) {
        m_logFile.close();
        QString oldPath = m_logFile.fileName();
        QString newPath = oldPath + "." + QDateTime::currentDateTime().toString("hhmmss");
        QFile::rename(oldPath, newPath);
        m_logFile.setFileName(oldPath);
        m_logFile.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text);
    }
    QString expectedFileName = QString("exam_%1.log").arg(QDate::currentDate().toString("yyyy-MM-dd"));
    QString expectedPath = m_logDir + "/" + expectedFileName;
    if (m_logFile.fileName() != expectedPath) {
        m_logFile.close();
        m_logFile.setFileName(expectedPath);
        m_logFile.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text);
    }
}

QString Logger::logFilePath() const
{
    return m_logFile.fileName();
}
