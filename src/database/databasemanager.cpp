#include "databasemanager.h"
#include <QDateTime>
#include <QCryptographicHash>

DatabaseManager& DatabaseManager::instance()
{
    static DatabaseManager instance;
    return instance;
}

DatabaseManager::DatabaseManager(QObject *parent)
    : QObject(parent)
    , m_initialized(false)
{
}

DatabaseManager::~DatabaseManager()
{
    close();
}

bool DatabaseManager::init(const QString &dbPath)
{
    QMutexLocker locker(&m_mutex);
    
    if (m_initialized) {
        return true;
    }
    
    m_database = QSqlDatabase::addDatabase("QSQLITE");
    m_database.setDatabaseName(dbPath);
    
    if (!m_database.open()) {
        return false;
    }
    
    m_initialized = createTables();
    return m_initialized;
}

void DatabaseManager::close()
{
    QMutexLocker locker(&m_mutex);
    
    if (m_database.isOpen()) {
        m_database.close();
    }
    m_initialized = false;
}

bool DatabaseManager::createTables()
{
    QStringList sqls;
    
    sqls << "CREATE TABLE IF NOT EXISTS users ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "username TEXT UNIQUE NOT NULL,"
            "password TEXT NOT NULL,"
            "user_type INTEGER DEFAULT 0,"
            "created_at DATETIME DEFAULT CURRENT_TIMESTAMP)";
    
    sqls << "CREATE TABLE IF NOT EXISTS students ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "student_id TEXT UNIQUE NOT NULL,"
            "name TEXT NOT NULL,"
            "gender TEXT,"
            "class_name TEXT,"
            "face_data BLOB,"
            "face_registered INTEGER DEFAULT 0,"
            "created_at DATETIME DEFAULT CURRENT_TIMESTAMP)";
    
    sqls << "CREATE TABLE IF NOT EXISTS exams ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "name TEXT NOT NULL,"
            "subject TEXT NOT NULL,"
            "duration INTEGER NOT NULL,"
            "total_seats INTEGER NOT NULL,"
            "rows INTEGER NOT NULL,"
            "cols INTEGER NOT NULL,"
            "start_time DATETIME,"
            "end_time DATETIME,"
            "status INTEGER DEFAULT 0,"
            "created_at DATETIME DEFAULT CURRENT_TIMESTAMP)";
    
    sqls << "CREATE TABLE IF NOT EXISTS exam_students ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "exam_id INTEGER NOT NULL,"
            "student_id TEXT NOT NULL,"
            "seat_id INTEGER,"
            "status INTEGER DEFAULT 0,"
            "duration INTEGER DEFAULT 0,"
            "check_in_time DATETIME,"
            "submit_time DATETIME,"
            "FOREIGN KEY (exam_id) REFERENCES exams(id),"
            "FOREIGN KEY (student_id) REFERENCES students(student_id))";
    
    sqls << "CREATE TABLE IF NOT EXISTS warning_records ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "student_id TEXT NOT NULL,"
            "exam_id INTEGER NOT NULL,"
            "warning_type TEXT NOT NULL,"
            "description TEXT,"
            "created_at DATETIME DEFAULT CURRENT_TIMESTAMP,"
            "FOREIGN KEY (exam_id) REFERENCES exams(id),"
            "FOREIGN KEY (student_id) REFERENCES students(student_id))";
    
    sqls << "INSERT OR IGNORE INTO users (username, password, user_type) VALUES "
            "('admin', '" + QCryptographicHash::hash("admin123", QCryptographicHash::Sha256).toHex() + "', 2)";
    
    sqls << "INSERT OR IGNORE INTO users (username, password, user_type) VALUES "
            "('monitor', '" + QCryptographicHash::hash("monitor123", QCryptographicHash::Sha256).toHex() + "', 1)";
    
    for (const QString &sql : sqls) {
        if (!executeQuery(sql)) {
            return false;
        }
    }

    {
        QSqlQuery checkQuery(m_database);
        checkQuery.exec("PRAGMA table_info(students)");
        bool hasFaceRegistered = false;
        while (checkQuery.next()) {
            if (checkQuery.value(1).toString() == "face_registered") {
                hasFaceRegistered = true;
                break;
            }
        }
        if (!hasFaceRegistered) {
            executeQuery("ALTER TABLE students ADD COLUMN face_registered INTEGER DEFAULT 0");
        }
    }
    
    return true;
}

bool DatabaseManager::executeQuery(const QString &sql)
{
    QSqlQuery query(m_database);
    return query.exec(sql);
}

bool DatabaseManager::addStudent(const Student &student)
{
    QMutexLocker locker(&m_mutex);
    
    QSqlQuery query(m_database);
    query.prepare("INSERT INTO students (student_id, name, gender, class_name) VALUES (?, ?, ?, ?)");
    query.addBindValue(student.studentId);
    query.addBindValue(student.name);
    query.addBindValue(student.gender);
    query.addBindValue(student.className);
    
    return query.exec();
}

bool DatabaseManager::updateStudent(const Student &student)
{
    QMutexLocker locker(&m_mutex);
    
    QSqlQuery query(m_database);
    query.prepare("UPDATE students SET name=?, gender=?, class_name=? WHERE student_id=?");
    query.addBindValue(student.name);
    query.addBindValue(student.gender);
    query.addBindValue(student.className);
    query.addBindValue(student.studentId);
    
    return query.exec();
}

bool DatabaseManager::deleteStudent(const QString &studentId)
{
    QMutexLocker locker(&m_mutex);
    
    QSqlQuery query(m_database);
    query.prepare("DELETE FROM students WHERE student_id=?");
    query.addBindValue(studentId);
    
    return query.exec();
}

Student DatabaseManager::getStudent(const QString &studentId)
{
    QMutexLocker locker(&m_mutex);
    
    Student student;
    QSqlQuery query(m_database);
    query.prepare("SELECT * FROM students WHERE student_id=?");
    query.addBindValue(studentId);
    
    if (query.exec() && query.next()) {
        student.id = query.value("id").toInt();
        student.studentId = query.value("student_id").toString();
        student.name = query.value("name").toString();
        student.gender = query.value("gender").toString();
        student.className = query.value("class_name").toString();
        student.faceData = query.value("face_data").toByteArray();
        if (student.faceData.isEmpty()) {
            int fr = query.value("face_registered").toInt();
            if (fr > 0) {
                student.faceData = "registered";
            }
        }
    }
    
    return student;
}

QVector<Student> DatabaseManager::getAllStudents()
{
    QMutexLocker locker(&m_mutex);
    
    QVector<Student> students;
    QSqlQuery query(m_database);
    query.exec("SELECT id, student_id, name, gender, class_name, face_data, face_registered FROM students ORDER BY student_id");
    
    while (query.next()) {
        Student student;
        student.id = query.value("id").toInt();
        student.studentId = query.value("student_id").toString();
        student.name = query.value("name").toString();
        student.gender = query.value("gender").toString();
        student.className = query.value("class_name").toString();
        student.faceData = query.value("face_data").toByteArray();
        if (student.faceData.isEmpty()) {
            int fr = query.value("face_registered").toInt();
            if (fr > 0) {
                student.faceData = "registered";
            }
        }
        students.append(student);
    }
    
    return students;
}

QVector<Student> DatabaseManager::getStudentsByExam(int examId)
{
    QMutexLocker locker(&m_mutex);
    
    QVector<Student> students;
    QSqlQuery query(m_database);
    query.prepare("SELECT s.* FROM students s "
                  "INNER JOIN exam_students es ON s.student_id = es.student_id "
                  "WHERE es.exam_id = ?");
    query.addBindValue(examId);
    
    if (query.exec()) {
        while (query.next()) {
            Student student;
            student.id = query.value("id").toInt();
            student.studentId = query.value("student_id").toString();
            student.name = query.value("name").toString();
            student.gender = query.value("gender").toString();
            student.className = query.value("class_name").toString();
            student.faceData = query.value("face_data").toByteArray();
            if (student.faceData.isEmpty()) {
                int fr = query.value("face_registered").toInt();
                if (fr > 0) {
                    student.faceData = "registered";
                }
            }
            students.append(student);
        }
    }
    
    return students;
}

bool DatabaseManager::addExam(const Exam &exam)
{
    QMutexLocker locker(&m_mutex);
    
    QSqlQuery query(m_database);
    query.prepare("INSERT INTO exams (name, subject, duration, total_seats, rows, cols, start_time, status) "
                  "VALUES (?, ?, ?, ?, ?, ?, ?, ?)");
    query.addBindValue(exam.name);
    query.addBindValue(exam.subject);
    query.addBindValue(exam.duration);
    query.addBindValue(exam.totalSeats);
    query.addBindValue(exam.rows);
    query.addBindValue(exam.cols);
    query.addBindValue(exam.startTime);
    query.addBindValue(exam.status);
    
    return query.exec();
}

bool DatabaseManager::updateExam(const Exam &exam)
{
    QMutexLocker locker(&m_mutex);
    
    QSqlQuery query(m_database);
    query.prepare("UPDATE exams SET name=?, subject=?, duration=?, total_seats=?, "
                  "rows=?, cols=?, start_time=?, status=? WHERE id=?");
    query.addBindValue(exam.name);
    query.addBindValue(exam.subject);
    query.addBindValue(exam.duration);
    query.addBindValue(exam.totalSeats);
    query.addBindValue(exam.rows);
    query.addBindValue(exam.cols);
    query.addBindValue(exam.startTime);
    query.addBindValue(exam.status);
    query.addBindValue(exam.id);
    
    return query.exec();
}

bool DatabaseManager::deleteExam(int examId)
{
    QMutexLocker locker(&m_mutex);
    
    QSqlQuery query(m_database);
    query.prepare("DELETE FROM exams WHERE id=?");
    query.addBindValue(examId);
    
    return query.exec();
}

Exam DatabaseManager::getExam(int examId)
{
    QMutexLocker locker(&m_mutex);
    
    Exam exam;
    QSqlQuery query(m_database);
    query.prepare("SELECT * FROM exams WHERE id=?");
    query.addBindValue(examId);
    
    if (query.exec() && query.next()) {
        exam.id = query.value("id").toInt();
        exam.name = query.value("name").toString();
        exam.subject = query.value("subject").toString();
        exam.duration = query.value("duration").toInt();
        exam.totalSeats = query.value("total_seats").toInt();
        exam.rows = query.value("rows").toInt();
        exam.cols = query.value("cols").toInt();
        exam.startTime = query.value("start_time").toDateTime();
        exam.status = query.value("status").toInt();
    }
    
    return exam;
}

QVector<Exam> DatabaseManager::getAllExams()
{
    QMutexLocker locker(&m_mutex);
    
    QVector<Exam> exams;
    QSqlQuery query(m_database);
    query.exec("SELECT * FROM exams ORDER BY created_at DESC");
    
    while (query.next()) {
        Exam exam;
        exam.id = query.value("id").toInt();
        exam.name = query.value("name").toString();
        exam.subject = query.value("subject").toString();
        exam.duration = query.value("duration").toInt();
        exam.totalSeats = query.value("total_seats").toInt();
        exam.rows = query.value("rows").toInt();
        exam.cols = query.value("cols").toInt();
        exam.startTime = query.value("start_time").toDateTime();
        exam.status = query.value("status").toInt();
        exams.append(exam);
    }
    
    return exams;
}

Exam DatabaseManager::getCurrentExam()
{
    QMutexLocker locker(&m_mutex);
    
    Exam exam;
    QSqlQuery query(m_database);
    query.exec("SELECT * FROM exams WHERE status = 1 ORDER BY start_time DESC LIMIT 1");
    
    if (query.next()) {
        exam.id = query.value("id").toInt();
        exam.name = query.value("name").toString();
        exam.subject = query.value("subject").toString();
        exam.duration = query.value("duration").toInt();
        exam.totalSeats = query.value("total_seats").toInt();
        exam.rows = query.value("rows").toInt();
        exam.cols = query.value("cols").toInt();
        exam.startTime = query.value("start_time").toDateTime();
        exam.status = query.value("status").toInt();
    }
    
    return exam;
}

bool DatabaseManager::addWarningRecord(const QString &studentId, int examId, 
                                        const QString &warningType, const QString &description)
{
    QMutexLocker locker(&m_mutex);
    
    QSqlQuery query(m_database);
    query.prepare("INSERT INTO warning_records (student_id, exam_id, warning_type, description) "
                  "VALUES (?, ?, ?, ?)");
    query.addBindValue(studentId);
    query.addBindValue(examId);
    query.addBindValue(warningType);
    query.addBindValue(description);
    
    return query.exec();
}

QVector<QVariantMap> DatabaseManager::getWarningRecords(int examId)
{
    QMutexLocker locker(&m_mutex);
    
    QVector<QVariantMap> records;
    QSqlQuery query(m_database);
    query.prepare("SELECT w.*, s.name as student_name FROM warning_records w "
                  "LEFT JOIN students s ON w.student_id = s.student_id "
                  "WHERE w.exam_id = ? ORDER BY w.created_at DESC");
    query.addBindValue(examId);
    
    if (query.exec()) {
        while (query.next()) {
            QVariantMap record;
            record["id"] = query.value("id");
            record["student_id"] = query.value("student_id");
            record["student_name"] = query.value("student_name");
            record["warning_type"] = query.value("warning_type");
            record["description"] = query.value("description");
            record["created_at"] = query.value("created_at");
            records.append(record);
        }
    }
    
    return records;
}

int DatabaseManager::getWarningCount(const QString &studentId, int examId)
{
    QMutexLocker locker(&m_mutex);
    
    QSqlQuery query(m_database);
    query.prepare("SELECT COUNT(*) FROM warning_records WHERE student_id=? AND exam_id=?");
    query.addBindValue(studentId);
    query.addBindValue(examId);
    
    if (query.exec() && query.next()) {
        return query.value(0).toInt();
    }
    
    return 0;
}

bool DatabaseManager::bindSeat(const QString &studentId, int examId, int seatId)
{
    QMutexLocker locker(&m_mutex);
    
    QSqlQuery query(m_database);
    query.prepare("INSERT OR REPLACE INTO exam_students (exam_id, student_id, seat_id, check_in_time) "
                  "VALUES (?, ?, ?, ?)");
    query.addBindValue(examId);
    query.addBindValue(studentId);
    query.addBindValue(seatId);
    query.addBindValue(QDateTime::currentDateTime());
    
    return query.exec();
}

bool DatabaseManager::unbindSeat(const QString &studentId, int examId)
{
    QMutexLocker locker(&m_mutex);
    
    QSqlQuery query(m_database);
    query.prepare("UPDATE exam_students SET seat_id = NULL WHERE student_id=? AND exam_id=?");
    query.addBindValue(studentId);
    query.addBindValue(examId);
    
    return query.exec();
}

int DatabaseManager::getSeatByStudent(const QString &studentId, int examId)
{
    QMutexLocker locker(&m_mutex);
    
    QSqlQuery query(m_database);
    query.prepare("SELECT seat_id FROM exam_students WHERE student_id=? AND exam_id=?");
    query.addBindValue(studentId);
    query.addBindValue(examId);
    
    if (query.exec() && query.next()) {
        return query.value(0).toInt();
    }
    
    return -1;
}

QString DatabaseManager::getStudentBySeat(int seatId, int examId)
{
    QMutexLocker locker(&m_mutex);
    
    QSqlQuery query(m_database);
    query.prepare("SELECT student_id FROM exam_students WHERE seat_id=? AND exam_id=?");
    query.addBindValue(seatId);
    query.addBindValue(examId);
    
    if (query.exec() && query.next()) {
        return query.value(0).toString();
    }
    
    return QString();
}

QVector<int> DatabaseManager::getOccupiedSeats(int examId)
{
    QMutexLocker locker(&m_mutex);
    
    QVector<int> seats;
    QSqlQuery query(m_database);
    query.prepare("SELECT seat_id FROM exam_students WHERE exam_id=? AND seat_id IS NOT NULL");
    query.addBindValue(examId);
    
    if (query.exec()) {
        while (query.next()) {
            seats.append(query.value(0).toInt());
        }
    }
    
    return seats;
}

bool DatabaseManager::saveFaceData(const QString &studentId, const QByteArray &faceData)
{
    QMutexLocker locker(&m_mutex);
    
    QSqlQuery query(m_database);
    query.prepare("UPDATE students SET face_data=?, face_registered=1 WHERE student_id=?");
    query.addBindValue(faceData);
    query.addBindValue(studentId);
    
    return query.exec();
}

QByteArray DatabaseManager::getFaceData(const QString &studentId)
{
    QMutexLocker locker(&m_mutex);
    
    QSqlQuery query(m_database);
    query.prepare("SELECT face_data FROM students WHERE student_id=?");
    query.addBindValue(studentId);
    
    if (query.exec() && query.next()) {
        return query.value(0).toByteArray();
    }
    
    return QByteArray();
}

bool DatabaseManager::updateFaceRegistered(const QString &studentId, bool registered)
{
    QMutexLocker locker(&m_mutex);
    
    QSqlQuery query(m_database);
    query.prepare("UPDATE students SET face_registered=? WHERE student_id=?");
    query.addBindValue(registered ? 1 : 0);
    query.addBindValue(studentId);
    
    return query.exec();
}

int DatabaseManager::getFaceRegisteredCount()
{
    QMutexLocker locker(&m_mutex);
    
    QSqlQuery query(m_database);
    query.exec("SELECT COUNT(*) FROM students WHERE face_registered=1 OR (face_data IS NOT NULL AND length(face_data)>0)");
    
    if (query.next()) {
        return query.value(0).toInt();
    }
    
    return 0;
}

bool DatabaseManager::validateUser(const QString &username, const QString &password, int &userType)
{
    QMutexLocker locker(&m_mutex);
    
    QString hashedPassword = QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Sha256).toHex();
    
    QSqlQuery query(m_database);
    query.prepare("SELECT user_type FROM users WHERE username=? AND password=?");
    query.addBindValue(username);
    query.addBindValue(hashedPassword);
    
    if (query.exec() && query.next()) {
        userType = query.value(0).toInt();
        return true;
    }
    
    return false;
}

bool DatabaseManager::addUser(const QString &username, const QString &password, int userType)
{
    QMutexLocker locker(&m_mutex);
    
    QString hashedPassword = QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Sha256).toHex();
    
    QSqlQuery query(m_database);
    query.prepare("INSERT INTO users (username, password, user_type) VALUES (?, ?, ?)");
    query.addBindValue(username);
    query.addBindValue(hashedPassword);
    query.addBindValue(userType);
    
    return query.exec();
}

bool DatabaseManager::updateExamStatus(const QString &studentId, int examId, int status)
{
    QMutexLocker locker(&m_mutex);
    
    QSqlQuery query(m_database);
    query.prepare("UPDATE exam_students SET status=? WHERE student_id=? AND exam_id=?");
    query.addBindValue(status);
    query.addBindValue(studentId);
    query.addBindValue(examId);
    
    return query.exec();
}

bool DatabaseManager::recordExamTime(const QString &studentId, int examId, int duration)
{
    QMutexLocker locker(&m_mutex);
    
    QSqlQuery query(m_database);
    query.prepare("UPDATE exam_students SET duration=?, submit_time=? WHERE student_id=? AND exam_id=?");
    query.addBindValue(duration);
    query.addBindValue(QDateTime::currentDateTime());
    query.addBindValue(studentId);
    query.addBindValue(examId);
    
    return query.exec();
}
