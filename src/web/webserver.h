#ifndef WEBSERVER_H
#define WEBSERVER_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QMap>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include "httprequest.h"
#include "httpresponse.h"

class WebServer : public QObject
{
    Q_OBJECT
public:
    static WebServer* instance();
    bool start(quint16 port = 8080);
    void stop();
    bool isRunning() const;
    quint16 port() const;

private:
    explicit WebServer(QObject *parent = nullptr);
    ~WebServer();
    static WebServer* m_instance;
    QTcpServer* m_server;
    quint16 m_port;

    void handleRequest(QTcpSocket* socket, const HttpRequest& request);
    HttpResponse routeRequest(const HttpRequest& request);

    // Students
    HttpResponse handleGetStudents();
    HttpResponse handleGetStudent(const QString& studentId);
    HttpResponse handleAddStudent(const QJsonObject& data);
    HttpResponse handleUpdateStudent(const QString& studentId, const QJsonObject& data);
    HttpResponse handleDeleteStudent(const QString& studentId);

    // Exams
    HttpResponse handleGetExams();
    HttpResponse handleGetExam(int examId);
    HttpResponse handleCreateExam(const QJsonObject& data);
    HttpResponse handleDeleteExam(int examId);           // NEW
    HttpResponse handleStartExam(int examId);
    HttpResponse handleEndExam(int examId);
    HttpResponse handleGetCurrentExam();                  // NEW

    // Seats
    HttpResponse handleGetSeatStatus(int examId);
    HttpResponse handleBindSeat(int examId, const QJsonObject& data);  // NEW
    HttpResponse handleGetExamStudents(int examId);       // NEW

    // Warnings
    HttpResponse handleGetWarnings(int examId);
    HttpResponse handleAddWarning(const QJsonObject& data);  // NEW

    // Auth & Stats
    HttpResponse handleLogin(const QJsonObject& data);
    HttpResponse handleGetStatistics();

    // Utils
    QString extractPathParam(const QString& path, const QString& pattern);
    QMap<QString, QString> parseQueryParams(const QString& query);

private slots:
    void onNewConnection();
    void onReadyRead();
    void onDisconnected();

signals:
    void serverStarted(quint16 port);
    void serverStopped();
    void requestReceived(const QString& method, const QString& path);
};

#endif
