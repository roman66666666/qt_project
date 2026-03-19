#include "webserver.h"
#include "../database/databasemanager.h"
#include <QRegularExpression>
#include <QDateTime>
#include <QCryptographicHash>

WebServer* WebServer::m_instance = nullptr;

WebServer* WebServer::instance()
{
    if (!m_instance) {
        m_instance = new WebServer();
    }
    return m_instance;
}

WebServer::WebServer(QObject *parent) : QObject(parent), m_server(nullptr), m_port(0)
{
}

WebServer::~WebServer()
{
    stop();
}

bool WebServer::start(quint16 port)
{
    if (m_server) {
        return false;
    }
    m_server = new QTcpServer(this);
    connect(m_server, &QTcpServer::newConnection, this, &WebServer::onNewConnection);
    if (m_server->listen(QHostAddress::Any, port)) {
        m_port = port;
        emit serverStarted(port);
        return true;
    }
    delete m_server;
    m_server = nullptr;
    return false;
}

void WebServer::stop()
{
    if (m_server) {
        m_server->close();
        delete m_server;
        m_server = nullptr;
        m_port = 0;
        emit serverStopped();
    }
}

bool WebServer::isRunning() const
{
    return m_server && m_server->isListening();
}

quint16 WebServer::port() const
{
    return m_port;
}

void WebServer::onNewConnection()
{
    while (m_server->hasPendingConnections()) {
        QTcpSocket* socket = m_server->nextPendingConnection();
        connect(socket, &QTcpSocket::readyRead, this, &WebServer::onReadyRead);
        connect(socket, &QTcpSocket::disconnected, this, &WebServer::onDisconnected);
    }
}

void WebServer::onReadyRead()
{
    QTcpSocket* socket = qobject_cast<QTcpSocket*>(sender());
    if (!socket) return;
    QByteArray data = socket->readAll();
    HttpRequest request = HttpRequest::parse(data);
    emit requestReceived(request.method(), request.path());
    handleRequest(socket, request);
}

void WebServer::onDisconnected()
{
    QTcpSocket* socket = qobject_cast<QTcpSocket*>(sender());
    if (socket) {
        socket->deleteLater();
    }
}

void WebServer::handleRequest(QTcpSocket* socket, const HttpRequest& request)
{
    HttpResponse response = routeRequest(request);
    response.setHeader("Access-Control-Allow-Origin", "*");
    response.setHeader("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");
    response.setHeader("Access-Control-Allow-Headers", "Content-Type, Authorization");
    socket->write(response.toByteArray());
    socket->flush();
    socket->disconnectFromHost();
}

HttpResponse WebServer::routeRequest(const HttpRequest& request)
{
    QString method = request.method();
    QString path = request.path();

    if (method == "OPTIONS") {
        return HttpResponse(200, "OK");
    }

    // ===== Students =====
    if (method == "GET" && path == "/api/students") {
        return handleGetStudents();
    }

    // Face registration: POST /api/students/{id}/face
    if (method == "POST" && path.startsWith("/api/students/") && path.endsWith("/face")) {
        QString studentId = path.mid(14);
        studentId = studentId.left(studentId.length() - 5); // remove "/face"
        QJsonDocument doc = QJsonDocument::fromJson(request.body());
        DatabaseManager::instance().saveFaceData(studentId, "registered");
        DatabaseManager::instance().updateFaceRegistered(studentId, true);
        return HttpResponse(200, QJsonDocument(QJsonObject{{"message", "Face registered"}, {"faceRegistered", true}}).toJson());
    }

    if (method == "GET" && path.startsWith("/api/students/")) {
        QString studentId = path.mid(14);
        return handleGetStudent(studentId);
    }
    if (method == "POST" && path == "/api/students") {
        QJsonDocument doc = QJsonDocument::fromJson(request.body());
        return handleAddStudent(doc.object());
    }
    if (method == "PUT" && path.startsWith("/api/students/")) {
        QString studentId = path.mid(14);
        if (studentId.endsWith("/face")) {
            studentId = studentId.left(studentId.length() - 5);
        }
        QJsonDocument doc = QJsonDocument::fromJson(request.body());
        QJsonObject data = doc.object();
        if (data.contains("hasFaceData") || data.contains("faceRegistered")) {
            bool reg = data["hasFaceData"].toBool() || data["faceRegistered"].toBool();
            DatabaseManager::instance().updateFaceRegistered(studentId, reg);
            if (reg) {
                DatabaseManager::instance().saveFaceData(studentId, "registered");
            }
            return HttpResponse(200, QJsonDocument(QJsonObject{{"message", "Face status updated"}}).toJson());
        }
        return handleUpdateStudent(studentId, data);
    }
    if (method == "DELETE" && path.startsWith("/api/students/")) {
        QString studentId = path.mid(14);
        return handleDeleteStudent(studentId);
    }

    // ===== Exams =====
    if (method == "GET" && path == "/api/exams") {
        return handleGetExams();
    }
    if (method == "GET" && path == "/api/exams/current") {
        return handleGetCurrentExam();
    }
    if (method == "GET" && path.startsWith("/api/exams/") && !path.contains("/warnings") && !path.contains("/seats") && !path.contains("/start") && !path.contains("/end") && !path.contains("/students")) {
        int examId = path.mid(11).toInt();
        if (examId > 0) return handleGetExam(examId);
    }
    if (method == "POST" && path == "/api/exams") {
        QJsonDocument doc = QJsonDocument::fromJson(request.body());
        return handleCreateExam(doc.object());
    }
    if (method == "DELETE" && path.startsWith("/api/exams/")) {
        int examId = path.mid(11).toInt();
        if (examId > 0) return handleDeleteExam(examId);
    }
    if (method == "POST" && path.contains("/start")) {
        QRegularExpression re("/api/exams/(\\d+)/start");
        QRegularExpressionMatch match = re.match(path);
        if (match.hasMatch()) {
            int examId = match.captured(1).toInt();
            return handleStartExam(examId);
        }
    }
    if (method == "POST" && path.contains("/end")) {
        QRegularExpression re("/api/exams/(\\d+)/end");
        QRegularExpressionMatch match = re.match(path);
        if (match.hasMatch()) {
            int examId = match.captured(1).toInt();
            return handleEndExam(examId);
        }
    }
    if (method == "GET" && path.contains("/warnings")) {
        QRegularExpression re("/api/exams/(\\d+)/warnings");
        QRegularExpressionMatch match = re.match(path);
        if (match.hasMatch()) {
            int examId = match.captured(1).toInt();
            return handleGetWarnings(examId);
        }
    }
    if (method == "GET" && path.contains("/seats")) {
        QRegularExpression re("/api/exams/(\\d+)/seats");
        QRegularExpressionMatch match = re.match(path);
        if (match.hasMatch()) {
            int examId = match.captured(1).toInt();
            return handleGetSeatStatus(examId);
        }
    }
    if (method == "POST" && path.contains("/seats")) {
        QRegularExpression re("/api/exams/(\\d+)/seats");
        QRegularExpressionMatch match = re.match(path);
        if (match.hasMatch()) {
            int examId = match.captured(1).toInt();
            QJsonDocument doc = QJsonDocument::fromJson(request.body());
            return handleBindSeat(examId, doc.object());
        }
    }
    if (method == "GET" && path.contains("/students")) {
        QRegularExpression re("/api/exams/(\\d+)/students");
        QRegularExpressionMatch match = re.match(path);
        if (match.hasMatch()) {
            int examId = match.captured(1).toInt();
            return handleGetExamStudents(examId);
        }
    }

    // ===== Warnings =====
    if (method == "POST" && path == "/api/warnings") {
        QJsonDocument doc = QJsonDocument::fromJson(request.body());
        return handleAddWarning(doc.object());
    }

    // ===== Auth =====
    if (method == "POST" && path == "/api/login") {
        QJsonDocument doc = QJsonDocument::fromJson(request.body());
        return handleLogin(doc.object());
    }

    // ===== Statistics =====
    if (method == "GET" && path == "/api/statistics") {
        return handleGetStatistics();
    }

    return HttpResponse(404, QJsonDocument(QJsonObject{{"error", "Not Found"}}).toJson());
}

HttpResponse WebServer::handleGetStudents()
{
    QVector<Student> students = DatabaseManager::instance().getAllStudents();
    QJsonArray arr;
    for (const Student& s : students) {
        QJsonObject obj;
        obj["studentId"] = s.studentId;
        obj["name"] = s.name;
        obj["gender"] = s.gender;
        obj["className"] = s.className;
        obj["hasFaceData"] = !s.faceData.isEmpty();
        obj["faceRegistered"] = !s.faceData.isEmpty();
        arr.append(obj);
    }
    return HttpResponse(200, QJsonDocument(arr).toJson());
}

HttpResponse WebServer::handleGetStudent(const QString& studentId)
{
    Student s = DatabaseManager::instance().getStudent(studentId);
    if (s.studentId.isEmpty()) {
        return HttpResponse(404, QJsonDocument(QJsonObject{{"error", "Student not found"}}).toJson());
    }
    QJsonObject obj;
    obj["studentId"] = s.studentId;
    obj["name"] = s.name;
    obj["gender"] = s.gender;
    obj["className"] = s.className;
    obj["hasFaceData"] = !s.faceData.isEmpty();
    obj["faceRegistered"] = !s.faceData.isEmpty();
    return HttpResponse(200, QJsonDocument(obj).toJson());
}

HttpResponse WebServer::handleAddStudent(const QJsonObject& data)
{
    Student s;
    s.studentId = data["studentId"].toString();
    s.name = data["name"].toString();
    s.gender = data["gender"].toString();
    s.className = data["className"].toString();
    if (s.studentId.isEmpty() || s.name.isEmpty()) {
        return HttpResponse(400, QJsonDocument(QJsonObject{{"error", "Missing required fields"}}).toJson());
    }
    if (DatabaseManager::instance().addStudent(s)) {
        return HttpResponse(201, QJsonDocument(QJsonObject{{"message", "Student added"}}).toJson());
    }
    return HttpResponse(500, QJsonDocument(QJsonObject{{"error", "Failed to add student"}}).toJson());
}

HttpResponse WebServer::handleUpdateStudent(const QString& studentId, const QJsonObject& data)
{
    Student s = DatabaseManager::instance().getStudent(studentId);
    if (s.studentId.isEmpty()) {
        return HttpResponse(404, QJsonDocument(QJsonObject{{"error", "Student not found"}}).toJson());
    }
    if (data.contains("name")) s.name = data["name"].toString();
    if (data.contains("gender")) s.gender = data["gender"].toString();
    if (data.contains("className")) s.className = data["className"].toString();
    if (DatabaseManager::instance().updateStudent(s)) {
        return HttpResponse(200, QJsonDocument(QJsonObject{{"message", "Student updated"}}).toJson());
    }
    return HttpResponse(500, QJsonDocument(QJsonObject{{"error", "Failed to update student"}}).toJson());
}

HttpResponse WebServer::handleDeleteStudent(const QString& studentId)
{
    if (DatabaseManager::instance().deleteStudent(studentId)) {
        return HttpResponse(200, QJsonDocument(QJsonObject{{"message", "Student deleted"}}).toJson());
    }
    return HttpResponse(404, QJsonDocument(QJsonObject{{"error", "Student not found"}}).toJson());
}

HttpResponse WebServer::handleGetExams()
{
    QVector<Exam> exams = DatabaseManager::instance().getAllExams();
    QJsonArray arr;
    for (const Exam& e : exams) {
        QJsonObject obj;
        obj["id"] = e.id;
        obj["name"] = e.name;
        obj["subject"] = e.subject;
        obj["duration"] = e.duration;
        obj["totalSeats"] = e.totalSeats;
        obj["seatRows"] = e.rows;
        obj["seatCols"] = e.cols;
        obj["startTime"] = e.startTime.toString("yyyy-MM-dd hh:mm:ss");
        obj["status"] = e.status;
        arr.append(obj);
    }
    return HttpResponse(200, QJsonDocument(arr).toJson());
}

HttpResponse WebServer::handleGetExam(int examId)
{
    Exam e = DatabaseManager::instance().getExam(examId);
    if (e.id <= 0) {
        return HttpResponse(404, QJsonDocument(QJsonObject{{"error", "Exam not found"}}).toJson());
    }
    QJsonObject obj;
    obj["id"] = e.id;
    obj["name"] = e.name;
    obj["subject"] = e.subject;
    obj["duration"] = e.duration;
    obj["totalSeats"] = e.totalSeats;
    obj["seatRows"] = e.rows;
    obj["seatCols"] = e.cols;
    obj["startTime"] = e.startTime.toString("yyyy-MM-dd hh:mm:ss");
    obj["status"] = e.status;
    return HttpResponse(200, QJsonDocument(obj).toJson());
}

HttpResponse WebServer::handleCreateExam(const QJsonObject& data)
{
    Exam e;
    e.name = data["name"].toString();
    e.subject = data["subject"].toString();
    e.duration = data["duration"].toInt(120);
    e.rows = data["seatRows"].toInt(5);
    e.cols = data["seatCols"].toInt(6);
    e.totalSeats = e.rows * e.cols;
    e.startTime = QDateTime::fromString(data["startTime"].toString(), "yyyy-MM-dd hh:mm:ss");
    if (!e.startTime.isValid()) e.startTime = QDateTime::currentDateTime();
    e.status = 0;
    if (e.name.isEmpty()) {
        return HttpResponse(400, QJsonDocument(QJsonObject{{"error", "Missing exam name"}}).toJson());
    }
    if (DatabaseManager::instance().addExam(e)) {
        return HttpResponse(201, QJsonDocument(QJsonObject{{"message", "Exam created"}}).toJson());
    }
    return HttpResponse(500, QJsonDocument(QJsonObject{{"error", "Failed to create exam"}}).toJson());
}

HttpResponse WebServer::handleStartExam(int examId)
{
    Exam exam = DatabaseManager::instance().getExam(examId);
    if (exam.id <= 0) {
        return HttpResponse(404, QJsonDocument(QJsonObject{{"error", "Exam not found"}}).toJson());
    }
    exam.status = 1;
    if (DatabaseManager::instance().updateExam(exam)) {
        return HttpResponse(200, QJsonDocument(QJsonObject{{"message", "Exam started"}}).toJson());
    }
    return HttpResponse(500, QJsonDocument(QJsonObject{{"error", "Failed to start exam"}}).toJson());
}

HttpResponse WebServer::handleEndExam(int examId)
{
    Exam exam = DatabaseManager::instance().getExam(examId);
    if (exam.id <= 0) {
        return HttpResponse(404, QJsonDocument(QJsonObject{{"error", "Exam not found"}}).toJson());
    }
    exam.status = 2;
    if (DatabaseManager::instance().updateExam(exam)) {
        return HttpResponse(200, QJsonDocument(QJsonObject{{"message", "Exam ended"}}).toJson());
    }
    return HttpResponse(500, QJsonDocument(QJsonObject{{"error", "Failed to end exam"}}).toJson());
}

HttpResponse WebServer::handleGetWarnings(int examId)
{
    QVector<QVariantMap> warnings = DatabaseManager::instance().getWarningRecords(examId);
    QJsonArray arr;
    for (const QVariantMap& w : warnings) {
        QJsonObject obj;
        obj["id"] = w["id"].toInt();
        obj["studentId"] = w["student_id"].toString();
        obj["studentName"] = w["student_name"].toString();
        obj["examId"] = examId;
        obj["warningType"] = w["warning_type"].toString();
        obj["description"] = w["description"].toString();
        obj["createdAt"] = w["created_at"].toDateTime().toString("yyyy-MM-dd hh:mm:ss");
        arr.append(obj);
    }
    return HttpResponse(200, QJsonDocument(arr).toJson());
}

HttpResponse WebServer::handleGetSeatStatus(int examId)
{
    QVector<int> seats = DatabaseManager::instance().getOccupiedSeats(examId);
    QJsonArray arr;
    for (int seatId : seats) {
        QJsonObject obj;
        obj["seatId"] = seatId;
        QString studentId = DatabaseManager::instance().getStudentBySeat(seatId, examId);
        obj["studentId"] = studentId;
        arr.append(obj);
    }
    return HttpResponse(200, QJsonDocument(arr).toJson());
}

HttpResponse WebServer::handleLogin(const QJsonObject& data)
{
    QString username = data["username"].toString();
    QString password = data["password"].toString();
    int userType = 0;
    bool valid = DatabaseManager::instance().validateUser(username, password, userType);
    if (!valid) {
        return HttpResponse(401, QJsonDocument(QJsonObject{{"error", "Invalid credentials"}}).toJson());
    }
    QJsonObject result;
    result["username"] = username;
    result["userType"] = userType;
    result["role"] = (userType == 2) ? "admin" : "monitor";
    result["token"] = QString(QCryptographicHash::hash(
        (username + QString::number(QDateTime::currentMSecsSinceEpoch())).toUtf8(),
        QCryptographicHash::Sha256).toHex());
    return HttpResponse(200, QJsonDocument(result).toJson());
}

HttpResponse WebServer::handleGetStatistics()
{
    QJsonObject stats;
    QVector<Student> students = DatabaseManager::instance().getAllStudents();
    QVector<Exam> exams = DatabaseManager::instance().getAllExams();
    stats["totalStudents"] = students.count();
    stats["totalExams"] = exams.count();
    int ongoingExams = 0;
    for (const Exam& e : exams) {
        if (e.status == 1) ongoingExams++;
    }
    int faceRegistered = DatabaseManager::instance().getFaceRegisteredCount();
    stats["ongoingExams"] = ongoingExams;
    stats["faceRegistered"] = faceRegistered;
    return HttpResponse(200, QJsonDocument(stats).toJson());
}

HttpResponse WebServer::handleDeleteExam(int examId)
{
    if (DatabaseManager::instance().deleteExam(examId)) {
        return HttpResponse(200, QJsonDocument(QJsonObject{{"message", "Exam deleted"}}).toJson());
    }
    return HttpResponse(404, QJsonDocument(QJsonObject{{"error", "Exam not found"}}).toJson());
}

HttpResponse WebServer::handleGetCurrentExam()
{
    Exam e = DatabaseManager::instance().getCurrentExam();
    if (e.id <= 0) {
        return HttpResponse(404, QJsonDocument(QJsonObject{{"error", "No current exam"}}).toJson());
    }
    QJsonObject obj;
    obj["id"] = e.id;
    obj["name"] = e.name;
    obj["subject"] = e.subject;
    obj["duration"] = e.duration;
    obj["totalSeats"] = e.totalSeats;
    obj["seatRows"] = e.rows;
    obj["seatCols"] = e.cols;
    obj["startTime"] = e.startTime.toString("yyyy-MM-dd hh:mm:ss");
    obj["status"] = e.status;
    return HttpResponse(200, QJsonDocument(obj).toJson());
}

HttpResponse WebServer::handleBindSeat(int examId, const QJsonObject& data)
{
    QString studentId = data["studentId"].toString();
    int seatId = data["seatId"].toInt();
    if (studentId.isEmpty() || seatId <= 0) {
        return HttpResponse(400, QJsonDocument(QJsonObject{{"error", "Missing studentId or seatId"}}).toJson());
    }
    if (DatabaseManager::instance().bindSeat(studentId, examId, seatId)) {
        return HttpResponse(200, QJsonDocument(QJsonObject{{"message", "Seat bound"}, {"seatId", seatId}}).toJson());
    }
    return HttpResponse(500, QJsonDocument(QJsonObject{{"error", "Failed to bind seat"}}).toJson());
}

HttpResponse WebServer::handleGetExamStudents(int examId)
{
    QVector<Student> students = DatabaseManager::instance().getStudentsByExam(examId);
    QJsonArray arr;
    for (const Student& s : students) {
        QJsonObject obj;
        obj["studentId"] = s.studentId;
        obj["name"] = s.name;
        obj["gender"] = s.gender;
        obj["className"] = s.className;
        int seatId = DatabaseManager::instance().getSeatByStudent(s.studentId, examId);
        obj["seatId"] = seatId;
        arr.append(obj);
    }
    return HttpResponse(200, QJsonDocument(arr).toJson());
}

HttpResponse WebServer::handleAddWarning(const QJsonObject& data)
{
    QString studentId = data["studentId"].toString();
    int examId = data["examId"].toInt();
    QString warningType = data["warningType"].toString();
    QString description = data["description"].toString();
    if (studentId.isEmpty() || examId <= 0 || warningType.isEmpty()) {
        return HttpResponse(400, QJsonDocument(QJsonObject{{"error", "Missing required fields"}}).toJson());
    }
    if (DatabaseManager::instance().addWarningRecord(studentId, examId, warningType, description)) {
        int count = DatabaseManager::instance().getWarningCount(studentId, examId);
        return HttpResponse(201, QJsonDocument(QJsonObject{{"message", "Warning added"}, {"warningCount", count}}).toJson());
    }
    return HttpResponse(500, QJsonDocument(QJsonObject{{"error", "Failed to add warning"}}).toJson());
}

QString WebServer::extractPathParam(const QString& path, const QString& pattern)
{
    QRegularExpression re(pattern);
    QRegularExpressionMatch match = re.match(path);
    if (match.hasMatch()) {
        return match.captured(1);
    }
    return QString();
}

QMap<QString, QString> WebServer::parseQueryParams(const QString& query)
{
    QMap<QString, QString> params;
    QStringList pairs = query.split('&');
    for (const QString& pair : pairs) {
        QStringList kv = pair.split('=');
        if (kv.size() == 2) {
            params[kv[0]] = kv[1];
        }
    }
    return params;
}
