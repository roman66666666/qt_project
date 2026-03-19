#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QMutex>
#include <QVector>
#include <QVariant>
#include "models/student.h"
#include "models/exam.h"

class DatabaseManager : public QObject
{
    Q_OBJECT

public:
    static DatabaseManager& instance();
    
    bool init(const QString &dbPath);
    void close();
    
    bool addStudent(const Student &student);
    bool updateStudent(const Student &student);
    bool deleteStudent(const QString &studentId);
    Student getStudent(const QString &studentId);
    QVector<Student> getAllStudents();
    QVector<Student> getStudentsByExam(int examId);
    
    bool addExam(const Exam &exam);
    bool updateExam(const Exam &exam);
    bool deleteExam(int examId);
    Exam getExam(int examId);
    QVector<Exam> getAllExams();
    Exam getCurrentExam();
    
    bool addWarningRecord(const QString &studentId, int examId, const QString &warningType, const QString &description);
    QVector<QVariantMap> getWarningRecords(int examId);
    int getWarningCount(const QString &studentId, int examId);
    
    bool bindSeat(const QString &studentId, int examId, int seatId);
    bool unbindSeat(const QString &studentId, int examId);
    int getSeatByStudent(const QString &studentId, int examId);
    QString getStudentBySeat(int seatId, int examId);
    QVector<int> getOccupiedSeats(int examId);
    
    bool saveFaceData(const QString &studentId, const QByteArray &faceData);
    QByteArray getFaceData(const QString &studentId);
    bool updateFaceRegistered(const QString &studentId, bool registered);
    int getFaceRegisteredCount();
    
    bool validateUser(const QString &username, const QString &password, int &userType);
    bool addUser(const QString &username, const QString &password, int userType);
    
    bool updateExamStatus(const QString &studentId, int examId, int status);
    bool recordExamTime(const QString &studentId, int examId, int duration);

private:
    DatabaseManager(QObject *parent = nullptr);
    ~DatabaseManager();
    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;
    
    bool createTables();
    bool executeQuery(const QString &sql);
    
    QSqlDatabase m_database;
    QMutex m_mutex;
    bool m_initialized;
};

#endif
